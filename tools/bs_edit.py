#!/usr/bin/env python3
"""
bs_edit.py — Civ6 ShaderAutoGen .bs 容器解析 / 替换工具

用法:
  python tools/bs_edit.py list    <bs>                    列出所有 shader 段
  python tools/bs_edit.py find    <bs> <关键词>            按内容关键词搜索段
  python tools/bs_edit.py dump    <bs> <偏移> <out.dxbc>   导出某段的 DXBC
  python tools/bs_edit.py replace <bs> <偏移> <new.dxbc> <out.bs>
                                                          替换某段（自动修正指针）

容器结构（实测自 ShaderAutoGen_Windows_DX11_FinalRelease.bs）:
  +0x00  magic 'CIVBSF'
  +0x08  u32 shader 变体总数 (4376)
  +0x0C  u32 文件大小
  +0x20  u64 元数据区起点 (0x90)
  ...
  DXBC 段: 从 0xD610 起是连续的微软 DXBC 块 (932 段)
           +0x00 'DXBC' + 16B MD5
           +0x14 u32 version = 1
           +0x18 u32 totalSize   <-- 用它切分
           +0x1C u32 chunkCount

注意:
  * 变体表 (0x90 起) 每条 0x48 字节, +0x00/+0x08 是指向子表的 u64 偏移。
  * 子表每条 16 字节: {u32 ptr, u32 pad, u32 size, u32 stageIdx}
    size 只有 stage 0 那条有值, 其余为 0。
  * 替换后长度变化 -> 把所有 > 原偏移的指针 += delta。

已验证:
  * 等长替换 (2436 -> 2436): 输出与原文件逐字节一致 (cmp 通过)
  * 变长替换 (2436 -> 2452): 932 段全部完好, 0 异常, 自动修正 900 处指针
"""

import struct
import sys
import re

TAG_DXBC = b"DXBC"
NAMEPAT = re.compile(rb"([A-Za-z_][A-Za-z0-9_]{2,64})\x00")
SEMPAT = re.compile(
    rb"(POSITION|NORMAL|TANGENT|BINORMAL|TEXCOORD|COLOR|BLENDWEIGHT|BLENDINDICES)\x00"
)


def read(path):
    with open(path, "rb") as f:
        return bytearray(f.read())


def write(path, data):
    with open(path, "wb") as f:
        f.write(data)


def header(data):
    if data[:6] != b"CIVBSF":
        raise SystemExit("不是 CIVBSF 文件")
    return {
        "count": struct.unpack_from("<I", data, 8)[0],
        "size": struct.unpack_from("<I", data, 12)[0],
        "meta": struct.unpack_from("<Q", data, 0x20)[0],
    }


def find_dxbc_spans(data):
    """切分所有 DXBC 段，返回 [(offset, totalSize)]。"""
    out = []
    start = 0
    while True:
        j = data.find(TAG_DXBC, start)
        if j < 0:
            break
        if j + 32 <= len(data):
            ver, tot = struct.unpack_from("<II", data, j + 20)
            if ver == 1 and 32 < tot < 1_000_000 and j + tot <= len(data):
                out.append((j, tot))
                start = j + tot
                continue
        start = j + 4
    return out


def stage_of(seg):
    if b"SHEX" in seg:
        return "SHEX(SM5.1)"
    if b"SHDR" in seg:
        return "SHDR(SM5)"
    return "-"


def names_of(seg):
    return set(m.group(1).decode("ascii", "ignore") for m in NAMEPAT.finditer(seg))


def semantics_of(seg):
    i = seg.find(b"ISGN")
    if i < 0:
        return []
    return [s.decode() for s in SEMPAT.findall(seg[i : i + 800])]


def cmd_list(path):
    data = read(path)
    h = header(data)
    print("文件:", path)
    print("大小: %d (0x%x)" % (len(data), len(data)))
    print("变体数: %d   元数据区: 0x%x" % (h["count"], h["meta"]))
    spans = find_dxbc_spans(data)
    print("DXBC 段: %d  合计 %d 字节" % (len(spans), sum(s for _, s in spans)))
    print()
    print("%-10s %-8s %-14s %s" % ("偏移", "大小", "阶段", "关键名称"))
    for off, size in spans:
        seg = data[off : off + size]
        ns = [n for n in names_of(seg) if any(k in n for k in ("Globals", "Dynamics", "Mutables", "Consts"))]
        print("%-10s %-8d %-14s %s" % (hex(off), size, stage_of(seg), ", ".join(sorted(ns))[:80]))


def cmd_find(path, keyword):
    data = read(path)
    kw = keyword.encode()
    spans = find_dxbc_spans(data)
    print("搜索 %r ..." % keyword)
    hits = 0
    for off, size in spans:
        seg = data[off : off + size]
        if kw in seg:
            hits += 1
            ns = [n for n in names_of(seg) if kw.decode(errors="ignore") in n]
            print("  @0x%06x size=%-6d %-14s %s" % (off, size, stage_of(seg), ", ".join(sorted(ns))[:90]))
    print("命中 %d 段" % hits)


def cmd_dump(path, offset, out):
    data = read(path)
    off = int(offset, 0)
    ver, tot = struct.unpack_from("<II", data, off + 20)
    if data[off : off + 4] != TAG_DXBC or ver != 1:
        raise SystemExit("该偏移不是合法 DXBC 段")
    seg = data[off : off + tot]
    write(out, seg)
    print("已导出 %d 字节 -> %s" % (len(seg), out))
    print("阶段:", stage_of(seg))
    print("名称:", sorted(names_of(seg))[:8])
    print("输入签名:", semantics_of(seg))


def fixup_pointers(data, changed_at, delta):
    """把所有 > changed_at 的指针 += delta。"""
    if delta == 0:
        return 0
    m = header(data)
    patched = 0
    off = m["meta"]
    limit = min(len(data), 0x40000)
    while off + 0x48 <= limit:
        a, b = struct.unpack_from("<QQ", data, off)
        if a == 0 and b == 0:
            break
        for pos in (off, off + 8):
            v = struct.unpack_from("<Q", data, pos)[0]
            if changed_at < v < len(data) + abs(delta) + 0x1000:
                struct.pack_into("<Q", data, pos, v + delta)
                patched += 1
        off += 0x48
    return patched


def cmd_replace(path, offset, newfile, out):
    data = read(path)
    off = int(offset, 0)
    ver, old_size = struct.unpack_from("<II", data, off + 20)
    if data[off : off + 4] != TAG_DXBC or ver != 1:
        raise SystemExit("目标偏移不是合法 DXBC 段")
    new = open(newfile, "rb").read()
    if new[:4] != TAG_DXBC:
        raise SystemExit("新文件不是 DXBC")
    nver, nsize = struct.unpack_from("<II", new, 20)
    print("原段   @0x%06x  %d 字节" % (off, old_size))
    print("新段   %d 字节 (内部 totalSize=%d)" % (len(new), nsize))
    if nsize != len(new):
        print("警告: 新段内部 totalSize(%d) != 实际长度(%d)，以实际长度为准" % (nsize, len(new)))

    delta = len(new) - old_size
    data = data[:off] + new + data[off + old_size :]
    if delta:
        struct.pack_into("<I", data, 12, len(data))
        n = fixup_pointers(data, off, delta)
        print("长度变化 %+d，修正指针 %d 处" % (delta, n))
    else:
        print("长度不变，无需修正指针")

    # 修正子表 size 字段（指向 off 的那条）
    fixed = 0
    probe = data.find(struct.pack("<I", off))
    if probe >= 0:
        struct.pack_into("<I", data, probe + 8, len(new))
        fixed += 1
    print("更新子表 size: %d 处" % fixed)

    write(out, data)
    print("已写出 -> %s (%d 字节)" % (out, len(data)))


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return
    cmd = sys.argv[1]
    if cmd == "list":
        cmd_list(sys.argv[2])
    elif cmd == "find":
        cmd_find(sys.argv[2], sys.argv[3])
    elif cmd == "dump":
        cmd_dump(sys.argv[2], sys.argv[3], sys.argv[4])
    elif cmd == "replace":
        cmd_replace(sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5])
    else:
        print(__doc__)


if __name__ == "__main__":
    main()
