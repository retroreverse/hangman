"""Listing of a range of a DLL, imports and strings named:  python3 -B tools/dis.py DLL [START STOP]   (hex addresses)

The constants of the registration check (the code around the use of bturno) are masked."""
import re, struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from pe import PE


def secret(pe):
    """Address range of the registration check: from the function start before the use of bturno to its end."""
    slot = next(a for a, n in pe.imp.items() if n.strip('_') == 'bturno')
    _, va, vs, rp, rs = pe.section('CODE')
    code = pe.d[rp:rp + rs]
    at = code.index(struct.pack('<I', slot))
    start = code.rindex(b'\x55\x8b\xec', 0, at)
    stop = code.index(b'\x5d\xc3', at) + 2            # pop ebp, ret
    return range(pe.base + va + start, pe.base + va + stop)


def mask(text):
    """Hide every plain constant; jump targets and small stack offsets stay."""
    if re.match(r'(j\w+|call) ', text): return text
    return re.sub(r'(?<![\w\[+-])0x[0-9a-f]+(?![\]\w])|(?<=[+-])0x[0-9a-f]{3,}', '<masked>', text)


def name(pe, stubs, text):
    def one(m):
        v = int(m[1], 16)
        if v in stubs: return stubs[v]
        if v in pe.imp: return '&' + pe.imp[v]
        _, va, vs, _, _ = pe.section('DATA')
        if pe.base + va <= v < pe.base + va + vs:
            s = pe.cstr(v - pe.base)[:40]
            if len(s) > 1 and all(c >= 32 or c in b'\x1b\r\n\t' for c in s): return f'{m[0]} {s.decode("cp437")!r}'
        return m[0]
    return re.sub(r'0x([0-9a-f]{6})\b', one, text)


if __name__ == '__main__':
    pe = PE(sys.argv[1]); stubs = pe.thunks(); hide = secret(pe)
    va, vs = pe.section('CODE')[1:3]
    lo, hi = (int(x, 16) for x in sys.argv[2:4]) if len(sys.argv) > 3 else (pe.base + va, pe.base + va + vs)
    for a, _, t in pe.disasm(lo, hi):
        t = name(pe, stubs, t)
        if a in hide and not re.search(r'&_|_\w+$', t): t = mask(t)
        print(f'{a:x} {t}')
