"""Differences between the original's code and the built one's, jumps made relative. Constants of the
activation check are masked (dis.py).      fdiff.py REFERENCE.DLL"""
import difflib, re, sys
from pathlib import Path
sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import dis


def lines(dll):
    out = []
    for a, n, t, note in dis.rows(dll):
        t = re.sub(r'^(j\w+|dw|call) 0x[0-9a-f]+$', r'\1', t)
        out.append((a, t + (' ; ' + re.sub(r'S1:.*', 'S1', note) if note else '')))
    return out


a, b = lines(sys.argv[1]), lines(HERE.parent / 'work/DANHANG.DLL')
print(len(a), len(b), 'instructions')
for op, i, j, k, l in difflib.SequenceMatcher(None, [x[1] for x in a], [x[1] for x in b], autojunk=False).get_opcodes():
    if op == 'equal': continue
    print(f'--- {op} {a[min(i, len(a) - 1)][0]:04x} / {b[min(k, len(b) - 1)][0]:04x}')
    for x in a[i:j]: print(f'  - {x[0]:04x} {x[1]}')
    for x in b[k:l]: print(f'  + {x[0]:04x} {x[1]}')
