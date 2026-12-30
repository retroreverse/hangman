# games/hangman-dos: HANDOFF (2026-12-23)

Worldgroup Hangman 2.0 for DOS (`DANHANG.DLL`, The Labyrinth, 1995-12-22; Worldgroup 1.x-2.x).

**Status: byte-identical.** `DANHANG.DLL` is TLINK's own output, 10,389 bytes, `cmp -s` exit 0. No post-link step.
SHA-256, built and released: `adafcbdf9a9fbb9720012a6529f6e79e7fddf0a47c17f82ff94b26756d51f984`.

    python3 -I build.py       # deletes work/ and the DLL, rebuilds, compares; exit 0 = identical
    python3 -I compare.py     # whole file against fresh extractions from both archives, then segment by segment

Archives (only read), in `2 Modules/Games/Hangman/`: `Hangman 2.0 DOS [271f2f].zip` and `Hangman 2.0 DOS [aa5f9b].zip`.
Both hold the same `DANHANG.DLL` and `DANHANG.MSG` in `HANGINST.ZIP`; they differ in how the Windows client is packed.

| Seg | Object | Kind | Bytes | Data diff | Relocs | Reloc diff |
|---|---|---|---|---|---|---|
| 1 | C0PHDLL (424), DANHANG (4,947) | code | 5,371 | 0 | 355 | 0 |
| 2 | DANHANG | data | 511 | 0 | 6 | 0 |
| 3 | C0PHDLL | data | 149 | 0 | 0 | 0 |
| 4 | C0PHDLL | stack | 0 | 0 | 0 | 0 |

Header and NE tables: 0 of 512 bytes differ.

## Files

- `SRC/DANHANG.C`, `SRC/HANGMAN.H`, `SRC/DANHANG.DEF`: the module, in C, no inline assembly.
- `SRC/LICENSE.H`: constants of the registration check. **Do not publish or commit it**, nor `DANHANG.DLL`, `ref/`,
  `work/` (vendor files).
- `archive.py`, `build.py`, `compare.py`, `tools/ne.py` (NE reader). `tools/dis.py` and `tools/fdiff.py` list and compare
  the code, with the constants of the registration check masked. `tools/nedis.py` is the disassembler under them and
  masks nothing. `work/` holds the last build and the link map.

`DANHANG.H` (message numbers) is made from the release's `DANHANG.MSG` in each build.

## Toolchain (headless DOSBox Staging, tool folders mounted read-only; `build.py` checks the hashes)

| | |
|---|---|
| Compiler | Borland C++ 4.52 `BCC.EXE` (`d9ac724e30c1`), 16-bit huge model |
| Linker | TLINK 7.00 (`9e6a56c81c8f`), `/m /Twd /s /n` |
| Start-up | Phar Lap 286 `BC4\LIB\C0PHDLL.OBJ` (`dcfbc031cab0`), stock; not the reconstructed `C0WGDLL.OBJ` |
| Libraries | Phar Lap `BC3\LIB\PHAPI.LIB` (`9a3858381611`); Worldgroup 2.00 `GALIMP.LIB` (`ca6ef38bf659`), `GSBLIMP.LIB` (`dfaffac657aa`) |
| SDK | Worldgroup 2.00 headers and `MAKDLL.CFG`; `BBSMSX.EXE` (`dec916da1c16`) of the Major BBS 6.2 SDK |

Flags (`MAKDLL.CFG`): `-2 -P-c -d -mh! -h -Tt -DTSC_C -DPHARLAP -K -c -Ob -Oe -Os -k- -Ol -Op` and warning switches.
`build.py` drops the SDK's `-n` output folder and adds `-g0` (no limit on warnings). The three warnings (unused
parameters) are expected. Other compiler or SDK versions were not tried.

## What is certain and what is not

The match proves code and data, not names, comments or layout. One spelling follows the bytes: in `hangman_input`,
`case 0` prints the main menu itself. If it falls through to `HIGHEND`, the compiler keeps another copy of that block.

## Found in the original, and kept

- `pick_word`: number 0 takes the number of words (5,159) for a place in `DICT.DAT` and yields the end of another
  word; the last word is never chosen. The documentation speaks of over 15,000 words.
- The file name in the client's `saf:getman` request goes into `DANHANG\DATA\%s` unchecked, so `..` can leave the folder.
- The client reports its own wins and points (`sa:danhang_winner`); the server believes any number.
- A terminal guess is any character from `A` up, so `[` or a letter beyond `Z` counts as wrong.
- The two word requests answer with a NULL name, the other requests with the name asked for.
- `file_size` and `debug_line` are never called; `hangman_aborted` tests `iswrite()` and does nothing.

Not done: the DLL was not run on a BBS. Nothing outside this directory was changed, apart from scratch files. Nothing
committed.
