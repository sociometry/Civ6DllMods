#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""remap.py - 把一批 RVA 从旧版 PE 重定位到新版 PE

游戏更新后 exe 里的函数整体搬家，之前记下的 RVA 全部失效。本工具拿旧版里
"从该 RVA 所在指令起、向后若干条指令"当指纹，去新版里找同一条指令，
从而算出新的 RVA。

指纹用"松" mask（所有 disp / imm 全通配）：跨版本定位靠的是多条指令连起来
的序列，而不是单条指令怎么通配 —— 数据段地址会搬、结构体偏移不会，只凭
单条指令的字节没法区分这两者。

兄弟函数（函数体逐字节相同、只差一个全局指针）靠【序号】对应：同一指纹在
旧版命中 N 处、新版命中 M 处，两边都按 RVA 升序，若 N == M 且旧版的锚点在
其中第 K 个，则新版的第 K 个就是它。

用法：
    python tools/remap.py --exe-old OLD.exe --exe NEW.exe --rva 0x9404F2 0x940542
    python tools/remap.py --exe-old OLD.exe --exe NEW.exe --rva -
    （--rva - 从 stdin 读，每行一个 RVA，可写成 名字=0xRVA，# 起注释）

只打印，不写任何文件。

退出码：0 = 全部重定位成功；1 = 有失败；2 = 用法或输入错误。
"""

from __future__ import annotations

import argparse
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)

import aobgen as A

# 指纹窗口的候选长度（指令条数），由长到短试。
# 长的选择性好、更容易唯一；短的更能容忍代码被改过，所以两头都要有。
WINDOW_SIZES = (28, 20, 14, 10, 7, 5, 4, 3, 2, 1)
SEARCH_CAP = 512


def loose_mask(insn):
    """定位用的松 mask：所有 disp / imm 全通配，只留 opcode / modrm / 寄存器。

    它不追求唯一，只求"换一个版本还能命中"。唯一性由"多条指令连起来的窗口"提供。
    """
    mask = [0xFF] * insn.size
    enc = insn.encoding
    for off, size in ((enc.disp_offset, enc.disp_size),
                      (enc.imm_offset, enc.imm_size)):
        if off > 0 and size > 0:
            for k in range(size):
                if off + k < len(mask):
                    mask[off + k] = 0
    return mask


def build_windows(dec, pe, anchor):
    """从 anchor 起向后取完整指令 -> [(条数, body, mask, 字节数)]，由长到短。"""
    seq = dec.at(pe, anchor, WINDOW_SIZES[0])
    if not seq or seq[0].address != anchor:
        return []
    body, mask, per = bytearray(), [], []
    for it in seq:
        body += A.insn_bytes(pe, it)
        mask += loose_mask(it)
        per.append((bytes(body), list(mask), len(body)))
    out = []
    for n in WINDOW_SIZES:
        if n <= len(per):
            b, m, blen = per[n - 1]
            out.append((n, b, m, blen))
    return out


def read_rva_lines(lines):
    """每行 NAME=0xRVA 或 0xRVA，井号起注释。"""
    out = []
    for n, raw in enumerate(lines, 1):
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        name = None
        if "=" in line:
            name, line = line.split("=", 1)
            name, line = name.strip(), line.strip()
        try:
            val = int(line, 16) if line.lower().startswith("0x") else int(line, 0)
        except ValueError:
            raise A.Fatal("第 %d 行的 RVA 看不懂：%r" % (n, line))
        out.append((name or ("0x%X" % val), val))
    if not out:
        raise A.Fatal("没有可重定位的 RVA")
    return out


def finish(dec, pe_new, rec, insn, delta, new_anchor, index, note):
    new_insn = dec.one(pe_new, new_anchor)
    if new_insn is None:
        rec["note"] = "新版 0x%X 处反汇编失败" % new_anchor
        return rec
    if new_insn.size != insn.size:
        rec["note"] = "指令长度变了（旧 %d / 新 %d），delta 无法保持" % (
            insn.size, new_insn.size)
        return rec
    new_rva = new_anchor + delta
    if not (new_anchor <= new_rva < new_anchor + new_insn.size):
        rec["note"] = "delta %d 越出新指令（长度 %d）" % (delta, new_insn.size)
        return rec
    rec["anchor"] = new_anchor
    rec["new_rva"] = new_rva
    rec["index"] = index
    rec["note"] = note
    rec["insn"] = "%s %s" % (new_insn.mnemonic, new_insn.op_str)
    rec["ok"] = True
    return rec


def relocate_one(dec, pe_old, pe_new, name, rva):
    rec = {"name": name, "rva": rva, "new_rva": None, "anchor": None,
           "index": 1, "delta": 0, "insn": "", "note": "", "ok": False}

    anchor, insn = A.find_instruction_start(dec, pe_old, rva)
    if insn is None:
        rec["note"] = "旧版里定位不到覆盖 0x%X 的指令" % rva
        return rec
    delta = rva - anchor
    rec["delta"] = delta

    windows = build_windows(dec, pe_old, anchor)
    if not windows:
        rec["note"] = "0x%X 处反汇编失败" % anchor
        return rec

    best = None
    for n, body, mask, blen in windows:
        new_hits = A.find_all(pe_new.text, body, mask, pe_new.text_va, cap=SEARCH_CAP)
        if len(new_hits) == 1:
            return finish(dec, pe_new, rec, insn, delta, new_hits[0], 1,
                          "唯一（%d 条指令 / %d 字节）" % (n, blen))
        if not new_hits:
            continue            # 窗口太长，这段代码被改过；换短一点再试
        old_hits = A.find_all(pe_old.text, body, mask, pe_old.text_va, cap=SEARCH_CAP)
        if anchor not in old_hits:
            continue            # 指纹是从 anchor 建的却没命中自己，换窗口
        if best is None or len(new_hits) < len(best[0]):
            best = (new_hits, old_hits, n, blen)

    if best is None:
        rec["note"] = "新版里这段代码一处都命中不了：代码本身被改过"
        return rec

    new_hits, old_hits, n, blen = best
    if len(new_hits) != len(old_hits):
        rec["note"] = ("新版 %d 处 / 旧版 %d 处命中（%d 条指令 / %d 字节），"
                       "序号对不上，需人工" % (len(new_hits), len(old_hits), n, blen))
        return rec
    pos = old_hits.index(anchor)
    return finish(dec, pe_new, rec, insn, delta, new_hits[pos], pos + 1,
                  "按序号消歧：%d 处命中里取第 %d 个" % (len(new_hits), pos + 1))


def cmd_remap(args):
    for path, what in ((args.exe_old, "--exe-old"), (args.exe, "--exe")):
        if not os.path.isfile(path):
            raise A.Fatal("%s 找不到：%s" % (what, path))
    pe_old = A.PEImage(args.exe_old)
    pe_new = A.PEImage(args.exe)
    dec = A.Decoder()

    specs = read_rva_lines(args.rva)
    print("旧 %s（%s）" % (os.path.basename(pe_old.path), pe_old.version_note()))
    print("新 %s（%s）" % (os.path.basename(pe_new.path), pe_new.version_note()))
    print()

    recs = [relocate_one(dec, pe_old, pe_new, n, r) for n, r in specs]

    width = max(len(r["name"]) for r in recs)
    for r in recs:
        if r["ok"]:
            print("[OK ] %-*s  0x%-8X -> 0x%-8X  delta=%-3d index=%-3d %s" % (
                width, r["name"], r["rva"], r["new_rva"], r["delta"],
                r["index"], r["note"]))
        else:
            print("[!! ] %-*s  0x%-8X -> %-10s  %s" % (
                width, r["name"], r["rva"], "-", r["note"]))

    ok = [r for r in recs if r["ok"]]
    bad = len(recs) - len(ok)
    print("\n合计 %d 条，成功 %d 条，失败 %d 条" % (len(recs), len(ok), bad))

    # 位移分布：绝大多数站点应该共享同一个位移，离群的就是可疑的
    if ok:
        dist = {}
        for r in ok:
            d = r["new_rva"] - r["rva"]
            dist[d] = dist.get(d, 0) + 1
        top = sorted(dist.items(), key=lambda kv: -kv[1])
        print("位移分布：" + "，".join("%+#x x%d" % (d, c) for d, c in top[:6]))
    return 0 if bad == 0 else 1


def build_parser():
    p = argparse.ArgumentParser(
        prog="remap.py", description="把一批 RVA 从旧版 PE 重定位到新版 PE",
        formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    p.add_argument("--exe-old", required=True, metavar="PE", help="旧版 PE")
    p.add_argument("--exe", required=True, metavar="PE", help="新版 PE")
    p.add_argument("--rva", nargs="+", required=True, metavar="RVA",
                   help="要重定位的 RVA，可写成 NAME=0xRVA；给 - 从 stdin 读")
    return p


def main(argv=None):
    args = build_parser().parse_args(argv)
    if args.rva == ["-"]:
        args.rva = sys.stdin.readlines()
    try:
        return cmd_remap(args)
    except A.Fatal as exc:
        print("错误：%s" % exc, file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
