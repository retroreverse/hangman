"""Build DANHANG.DLL (Worldgroup Hangman 2.0, DOS) from SRC/ and compare it with the released one.

    python3 -I build.py      # exit 0 only if the DLL is byte-identical

Deletes work/ and DANHANG.DLL first. Then, in headless DOSBox Staging: BBSMSX makes the message numbers
(DANHANG.H) of the release's DANHANG.MSG, Borland C++ 4.52 BCC compiles with the options of the Worldgroup 2
SDK's own MAKDLL.CFG, and TLINK 7.00 links after Phar Lap's stock C0PHDLL.OBJ. DANHANG.DLL is what TLINK
wrote; nothing is changed after the link.
"""
import os, shutil, subprocess, sys
from hashlib import sha256
from pathlib import Path

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from archive import ARCHIVES, member

SRC, WORK = HERE.parent / 'src', HERE / 'work'
RESEARCH = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'research'
KIT, KIT6 = RESEARCH / 'wg200-patches', RESEARCH / 'point-patches-fromtag/work/td/build/drive'
MOUNTS = {
    'b': KIT / 'toolchain/BC45',        # Borland C++ 4.52: BCC, TLINK 7.00
    'p': KIT / 'toolchain/PHAR312',     # Phar Lap 286|DOS-Extender SDK
    's': KIT / 'work/base200/src',      # Worldgroup 2.00 SDK headers, MAKDLL.CFG
    'l': KIT / 'toolchain/WG20DLIB',    # Worldgroup 2.00 SDK import libraries
    'k': KIT6 / 'BBSV6',                # BBSMSX.EXE
    'w': WORK,
}
TOOLS = {'b/BIN/BCC.EXE': 'd9ac724e30c19492', 'b/BIN/TLINK.EXE': '9e6a56c81c8fd8b2',
         'p/BC4/LIB/C0PHDLL.OBJ': 'dcfbc031cab0ca55', 'p/BC3/LIB/PHAPI.LIB': '9a3858381611d55b',
         'l/GALIMP.LIB': 'ca6ef38bf659f1de', 'l/GSBLIMP.LIB': 'dfaffac657aa3183',
         's/makdll.cfg': '327bb08fcbd62cc6', 's/majorbbs.h': 'cac7f2fd8e70387d', 's/gcomm.h': '0eb54df90a0e6ef0',
         'k/BBSMSX.EXE': 'dec916da1c16a9a5'}


def put(name, lines):
    (WORK / name).write_text('\r\n'.join(lines) + '\r\n', newline='')


def stage():
    shutil.rmtree(WORK, ignore_errors=True)
    (HERE / 'DANHANG.DLL').unlink(missing_ok=True)
    WORK.mkdir()
    for tool, sha in TOOLS.items():
        found = sha256((MOUNTS[tool[0]] / tool[2:]).read_bytes()).hexdigest()
        assert found.startswith(sha), f'{tool} is not the expected file'
    (WORK / 'DANHANG.MSG').write_bytes(member(next(iter(ARCHIVES)), 'DANHANG.MSG'))
    for f in SRC.iterdir(): (WORK / f.name).write_bytes(f.read_bytes().replace(b'\n', b'\r\n'))
    # The SDK's options, minus its -n output directory. -g0 lifts its limit on the number of warnings.
    cfg = (MOUNTS['s'] / 'makdll.cfg').read_text('latin1').replace('\x1a', ' ').split()
    put('COMPILE.CFG', [t for t in cfg if not t.startswith('-n')] + [r'-IW:\;S:\;B:\INCLUDE;P:\INC', '-g0'])
    put('TURBOC.CFG', []); put('TLINK.CFG', [])     # so that the ones beside BCC and TLINK are not used
    put('BUILD.LNK', [r'P:\BC4\LIB\C0PHDLL +', 'DANHANG', 'DANHANG', 'DANHANG /m',
                      r'P:\BC3\LIB\PHAPI L:\GALIMP L:\GSBLIMP /Twd /s /n', 'DANHANG'])
    put('RUN.BAT', ['@echo off', r'set PATH=B:\BIN', r'K:\BBSMSX DANHANG > MSX.LOG',
                    'BCC @COMPILE.CFG DANHANG.C > DANHANG.LOG', 'if errorlevel 1 goto end',
                    'TLINK @BUILD.LNK > LINK.LOG', 'if errorlevel 1 goto end', 'echo ok > LINK.OK', ':end'])


def main():
    stage()
    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
    args = ['timeout', '300', 'dosbox-staging', '--noprimaryconf', '--nolocalconf']
    for s in ('output=surface', 'nosound=true', 'cpu_cycles=max', 'memsize=32'): args += ['-set', s]
    for d, p in MOUNTS.items(): args += ['-c', f'mount {d} {p}' + (' -ro' if d != 'w' else '')]
    args += ['-c', 'w:', '-c', 'call RUN.BAT', '-c', 'exit']
    with (WORK / 'dosbox.log').open('w') as f:
        rc = subprocess.run(args, env=env, stdout=f, stderr=subprocess.STDOUT).returncode
    for n in ('DANHANG', 'LINK'):
        log = WORK / (n + '.LOG')
        lines = log.read_text('cp437').splitlines() if log.exists() else ['Error: not run']
        errors = [l for l in lines if l.startswith(('Error', 'Fatal', 'Undefined'))]
        warnings = [l for l in lines if l.startswith('Warning')]
        print(f'{n}: {len(errors)} errors, {len(warnings)} warnings', flush=True)
        for l in errors[:30] + warnings: print('    ' + l, flush=True)
    if rc or not (WORK / 'LINK.OK').exists(): print('build FAILED'); return 1
    shutil.copyfile(WORK / 'DANHANG.DLL', HERE / 'DANHANG.DLL')
    return subprocess.run([sys.executable, '-I', '-B', str(HERE / 'compare.py')]).returncode


if __name__ == '__main__':
    sys.exit(main())
