"""Compare the built DANHANG.DLL with the original, segment by segment.

    python3 -I compare.py      # exit 0 only if identical to fresh extractions from both release archives
"""
import subprocess, sys, tempfile
from hashlib import sha256
from pathlib import Path

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE / 'tools')]
from archive import ARCHIVES, DLL_SHA, member
from ne import NE


def diff(x, y): return sum(p != q for p, q in zip(x, y)) + abs(len(x) - len(y))


def table(ne, s):
    """The segment's stored relocation table, count word included."""
    p = s['start'] + s['size']
    return ne.b[p:p + 2 + 8 * s['nrel']] if s['nrel'] else b''


def main():
    built, status = HERE / 'DANHANG.DLL', []
    with tempfile.TemporaryDirectory() as d:
        for archive in ARCHIVES:
            fresh = Path(d) / 'DANHANG.DLL'
            fresh.write_bytes(member(archive, 'DANHANG.DLL'))
            A = NE(fresh)
            assert sha256(A.b).hexdigest() == DLL_SHA, 'not the original DLL'
            status.append((archive, subprocess.run(['cmp', '-s', str(fresh), str(built)]).returncode))
    B = NE(built)
    for tag, n in (('original', A), ('built', B)): print(f'{tag:8} {len(n.b)} bytes  sha256 {sha256(n.b).hexdigest()}')
    first = min(s['start'] for s in A.segs if s['size'])
    print(f'header and NE tables: {diff(A.b[:first], B.b[:first])} of {first} bytes differ')
    print('seg kind    size(o/b)   data-diff  relocs(o/b)  reloc-diff')
    for a, b in zip(A.segs, B.segs):
        print(f'{a["n"]:3} {"code" if a["code"] else "data"} {a["size"]:6}/{b["size"]:<6} {diff(a["data"], b["data"]):9}  '
              f'{a["nrel"]:5}/{b["nrel"]:<5} {diff(table(A, a), table(B, b)):9}')
    print(f'segments {len(A.segs)}/{len(B.segs)}')
    for archive, rc in status: print(f'cmp -s exit {rc}  {archive}: ' + ('IDENTICAL' if rc == 0 else 'DIFFERENT'))
    return max(rc for _, rc in status)


if __name__ == '__main__':
    sys.exit(main())
