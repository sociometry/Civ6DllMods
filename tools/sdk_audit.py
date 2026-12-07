# -*- coding: utf-8 -*-
#!/usr/bin/env python3
"""SDK 绑定体检：符号在不在库、RVA 是否指向同名声明的函数、能否跨版本。

用法（在 Civ6DllMods 根目录）：
    python tools/sdk_audit.py
符号库目录默认指向同级 Civ6DllLoader 的 tools/rva_to_symbol/data，
也可用环境变量 CIV6_DATA_DIR 覆盖。

分类口径：
  ok_symbol   符号名在新库里 —— 解析走符号名，最稳
  ok_old_symbol 新库里没有、旧库里（容器素材）有 —— 运行时 CorrectByName 查容器，
              能解析到；ICF 折叠掉的名字属于这一类
  ok_rva_same 符号缺但该 RVA 正是同名函数（罕见）
  unnamed     该 RVA 是无名函数（ICF 合并体）—— **无法判定**，不算错
  not_start   RVA 不是任何函数起点 —— 无法判定，需人工看
  wrong_name  该 RVA 是有名字、但属于别的函数 —— **这才是真错**
"""
import glob, json, os, re, struct, sys, zlib
ROOT = os.environ.get('CIV6_DATA_DIR', 'E:/WorkSpace/Civ6/Civ6DllLoader/tools/rva_to_symbol/data/') + '/'
def mset(name):
    raw = zlib.decompress(open(ROOT + 'matched.%s.z' % name, 'rb').read())
    return set(struct.unpack_from('<%dI' % (len(raw) // 4), raw, 0))
SDK_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__))) + '/include/Civ6SDK'

# 两份库，用途不同：
#   rva_map.*.z  <- 新库（当前线上映像）。查"这条 RVA 是不是函数起点、叫什么"。
#   _old.symdb.json <- 旧库（容器素材）。运行时 CorrectByName 查的是容器，容器由旧库生成，
#                      所以"这个名字能不能解析出来"必须拿旧库判。
OLD_DIR = os.path.dirname(os.path.dirname(ROOT.rstrip('/'))) + '/materials_old/'
OLD_FILES = {'gamecore': 'GameCore_old.symdb.json',
             'dx11': 'CivilizationVI_old.symdb.json',
             'dx12': 'CivilizationVI_DX12_old.symdb.json'}
MAPS = {}
for img in ('gamecore', 'dx11', 'dx12'):
    rm = json.loads(zlib.decompress(open(ROOT + 'rva_map.%s.z' % img, 'rb').read()))
    old_names = set(); old_at = {}
    try:
        od = json.load(open(OLD_DIR + OLD_FILES[img], encoding='utf-8'))
        for s in od.get('symbols', []):
            for k2 in ('mangled', 'demangled'):
                v2 = s.get(k2) or ''
                if v2:
                    old_names.add(v2)
                    if k2 == 'mangled':
                        try:
                            old_at[int(s['rva'], 16)] = v2
                        except (KeyError, ValueError):
                            pass
    except (IOError, OSError, ValueError):
        pass
    MAPS[img] = ({int(k, 16): (v.get('mangled') or '') for k, v in rm.items()},
                 set((v.get('mangled') or '') for v in rm.values()) - {''},
                 mset(img), old_names, old_at)
SYM = re.compile(r'"(\?[^"\n]{5,}?@[Zz])"')
RVA = re.compile(r'0x([0-9A-Fa-f]{4,8})')
cat = {'ok_symbol': 0, 'ok_old_symbol': 0, 'ok_rva_same': 0, 'unnamed': 0, 'not_start': 0, 'wrong_name': 0}
not_matched = []   # 解析没问题，但该 RVA 不在「旧版->当前版」匹配表里（跨版本可能失效）
wrong = []; unnamed = []
for p in glob.glob(os.path.join(SDK_DIR, '**', '*.h'), recursive=True):
    rel = p.replace(chr(92), '/')
    img = 'gamecore' if '/GameCore/' in rel else ('dx12' if 'DX12' in rel else 'dx11')
    byrva, names, matched, old_names, old_at = MAPS[img]
    for ln, line in enumerate(open(p, encoding='utf-8', errors='ignore'), 1):
        st = line.strip()
        if st.startswith('//'):
            continue
        syms = SYM.findall(line); rvas = RVA.findall(line)
        if not syms or not rvas:
            continue
        sym = syms[0]; rva = int(rvas[-1], 16)
        if rva not in matched:
            not_matched.append((rel, ln, sym, hex(rva), sym in names))
        if sym in names:
            cat['ok_symbol'] += 1
            continue
        if sym in old_names:
            # 新库里没有，但旧库（容器素材）里有 —— 运行时按名字走容器能解析到，
            # 再由 container 的 old->new 映射矫正。ICF 折叠掉的新名字属于这一类。
            cat['ok_old_symbol'] += 1
            continue
        if rva not in byrva:
            cat['not_start'] += 1
            unnamed.append((rel, ln, sym, hex(rva), '不是函数起点'))
            continue
        got = byrva[rva]
        if got == sym:
            cat['ok_rva_same'] += 1
        elif got == '':
            cat['unnamed'] += 1
            unnamed.append((rel, ln, sym, hex(rva), '无名函数（ICF 合并体）'))
        else:
            cat['wrong_name'] += 1
            wrong.append((rel, ln, sym, hex(rva), got))
print('分类统计：')
for k, v in cat.items():
    print('  %-14s %d' % (k, v))
print()
print('RVA 指向「有名但不同」的函数（真错）:', len(wrong))
for w in wrong[:10]:
    print('  %s:%d' % (w[0].split('include/Civ6SDK/')[-1], w[1]))
    print('    声明 %s' % w[2][:70])
    print('    实际 %s @%s' % (w[4][:70], w[3]))
print()
print('RVA 不在匹配表（跨版本可能失效）:', len(not_matched))
for m in not_matched:
    print('  %s:%d  %s  sym_in_db=%s' % (m[0].split('include/Civ6SDK/')[-1], m[1], m[3], 'Y' if m[4] else 'N'))
print()
print('无法判定（无名 / 非起点）:', len(unnamed))
for u in unnamed[:5]:
    print('  %s:%d %s %s' % (u[0].split('include/Civ6SDK/')[-1], u[1], u[3], u[4]))