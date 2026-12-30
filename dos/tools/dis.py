"""Listing of the reference or built DLL's code segment. Constants of the activation check are masked.

    dis.py DLL [START END]     (hex offsets)"""
import re, sys
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import nedis
SECRET = range(0x0cea, 0x0d7a)


def rows(dll, start=0x1a8, end=None):
    for a, n, t, note in nedis.listing(dll, 1, start, end):
        if a in SECRET:
            t = re.sub(r'(?<![\w\[+-])0x[0-9a-f]+(?![\]\w])', lambda m: m[0] if t.startswith(('j', 'enter', 'add sp')) else '<masked>', t)
        yield a, n, t, note


if __name__ == '__main__':
    for a, n, t, note in rows(sys.argv[1], *(int(x, 16) for x in sys.argv[2:4])):
        print(f'{a:04x} {t}' + (f' ; {note}' if note else ''))
