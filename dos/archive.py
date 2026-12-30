"""The two release archives (only read). Both hold the same DANHANG.DLL, inside HANGINST.ZIP."""
import io, zipfile
from hashlib import sha256
from pathlib import Path

FOLDER = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Hangman')
ARCHIVES = {'Hangman 2.0 DOS [271f2f].zip': '271f2f93d776d201a8dd7c28d4d35769accf5a212113139713e2b8fa3220e2cf', 'Hangman 2.0 DOS [aa5f9b].zip': 'aa5f9bab2fd6b4e02a5bd315b4d9fadb70e69dcb50c4142fdc8951c56a727f29'}
DLL_SHA = 'adafcbdf9a9fbb9720012a6529f6e79e7fddf0a47c17f82ff94b26756d51f984'


def member(archive, name):
    """One file of the installer's inner ZIP, straight from the release archive."""
    raw = (FOLDER / archive).read_bytes()
    assert sha256(raw).hexdigest() == ARCHIVES[archive], f'{archive} is not the expected archive'
    with zipfile.ZipFile(io.BytesIO(raw)) as outer:
        with zipfile.ZipFile(io.BytesIO(outer.read('HANGINST.ZIP'))) as inner: return inner.read(name)
