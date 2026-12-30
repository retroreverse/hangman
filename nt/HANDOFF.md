# Hangman 2.0 for Worldgroup NT (DLL linked 1996-11-23): HANDOFF (2026-12-23)

**Status: byte-identical.** `out/danhang.DLL` is TLINK32's own output, 16,384 bytes, `cmp -s` exit 0.
SHA-256, built and released: `746b5e357b7f8da71fd909093cade0e3acb1739321c56e3af0c66caec30ed494`.

    python3 build.py             # deletes ref/, obj/, out/ and .wine/, rebuilds everything, compares; exit 0 = identical
    python3 compare.py -r        # whole file against a fresh extraction, then section by section

Archives (only read): `Hangman unknown (1996-11-06) NT [41bee3].zip` and `[985668].zip`. Both have the same `INST.Z`
(InstallShield 3), so the same `DANHANG.DLL`; `[41bee3]` only adds a `FILE_ID.DIZ`. The date in their names is that of
InstallShield's `SETUP.EXE`. `tools/iszextract.py` unpacks `INST.Z`.

## Files

- `src/DANHANG.C`, `src/HANGMAN.H`: the module, in C, no inline assembly.
- `src/LICENSE.H`: constants of the registration check, the same file as in `../hangman-dos/SRC`. **Do not publish or
  commit it**, nor `ref/`, `obj/`, `out/` and `vendor/` (vendor files).
- `tools/dis.py` and `tools/fdiff.py` list and compare the code, with the constants of the check masked.

The message numbers (`DANHANG.H`) are generated from the release's `DANHANG.MSG`.

## Toolchain

Borland C++ 5.0, first release (`research/nt-gsbl/toolchain/BC50`), under Wine. `build.py` checks the hashes.

- `BCC32 -c -w -w-pro -w-sig -w-par -3 -a4 -WM -D_RTLDLL -DGCWINNT -d -K -k-`: no `-O` switch, like `DANTXT.DLL`.
- `TLINK32 -Tpd -ap -c -m -V3.10`, no `.DEF` file: `c0d32.obj DANHANG.OBJ`, then `cw32mti import32 WGSERVER GALGSBL`.
  The output name must be `danhang.DLL`, in this spelling: it is in the export table.
- libfaketime holds 1996-11-23 14:02:56 (UTC). TimeDateStamp `705c2177` is Borland's: DOS date in the low word, DOS time
  in the high word.
- Wine: prefix `.wine/` here, `winemenubuilder.exe=d`; `wineserver -k` runs only with that prefix.

## The stack frame of check_registration(): do not move the headers or the source path

BCC32 5.0 has a defect: for the two-byte array `digit` it takes a gap in the stack frame from memory it freed before.
In the header order used here that memory holds comment text of the SDK's `USRACC.H`, and the sizes seen fit the code of
one character of it, rounded down to a multiple of 4. In the release the gap is 32, a space. Which character it is
depends on two things:

- the headers and their order: `gcomm gcsp gcspsrv majorbbs`. With `majorbbs` before `gcsp` there is no gap.
- the length of the source path. `build.py` therefore shows the compiler fixed `C:\WGSERV\...` paths (links in the
  Wine prefix), whatever the place of this folder. Source folders of 52 to 59 characters match; the one used has 55.

If another Wine version ever gives 3 or 4 wrong bytes in CODE, this is the first place to look.

## Differences from the DOS version (`../hangman-dos/SRC`)

The game, the client's requests and the registration check are the same. What differs:

- The start-up function is `init__danhang` (DOS: `init__daneleton`).
- **High scores:** both lists fetch the next record with "less than this score" (`dfaAcqLT`), so of players with equal
  points only one is listed. DOS steps to the previous record and lists them all.
- Structures are aligned and `int` has 32 bits: a record of `DANHANG.DAT` is 80 bytes (DOS 74).
- The Worldgroup 3 calls: `dfa...` for Btrieve, a fourth argument (NULL) for `rsp2read` and `rsp2write`.
- Same logic, other form, because BCC32 compiles the forms differently: explicit `rejectreq()` branches in
  `hangman_read` and `hangman_write`, order of the cases in `hangman_input`, nested `if` in `guess`.

Two forms only follow the bytes and may not be the vendor's: the `? :` for YES/NO in `hangman_read`, and `(VOID)name;`
in `hangman_write`, which makes no code but moves `name` into a register. The oddities listed in the DOS handoff are in
this DLL too.

The match proves code and data, not names, comments or layout. The DLL was not run on a BBS. Nothing outside this
directory was changed, apart from scratch files, and nothing was committed.
