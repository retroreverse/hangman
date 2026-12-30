"""Reads the released Hangman NT files straight from the vendor archives (never written to).

The module is in INST.Z (InstallShield 3) of both zip files; tools/iszextract.py unpacks that."""
import subprocess, sys, tempfile, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
FOLDER = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Hangman')
ARCHIVES = [FOLDER / f'Hangman unknown (1996-11-06) NT [{tag}].zip' for tag in ('41bee3', '985668')]


def unpack(archive):
    """{file name: contents} of INST.Z in this archive"""
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        with zipfile.ZipFile(archive) as z: (tmp / 'INST.Z').write_bytes(z.read('INST.Z'))
        subprocess.run([sys.executable, '-I', str(HERE / 'tools/iszextract.py'), str(tmp / 'INST.Z'),
                        str(tmp / 'x')], check=True, stdout=subprocess.DEVNULL)
        return {p.name.upper(): p.read_bytes() for p in sorted((tmp / 'x').rglob('*')) if p.is_file()}


def read(*names, archive=ARCHIVES[0]):
    files = unpack(archive)
    return [files[n] for n in names]


if __name__ == '__main__':
    for archive in ARCHIVES:
        print(archive.name)
        for name, data in unpack(archive).items(): print(f'  {name:14} {len(data):8} {sha256(data).hexdigest()}')
