# Vampiromania - O Game (Decompilation)

**100% byte-matching BlitzBasic decompilation** and **portable 64-bit ISO C11 source lift** of ***Vampiromania - O Game*** (PC, 2002, Green Land Studios / Brasoft Studios).

## Copyright Notice

This repository contains **only** recovered source code, type/runtime headers, checksum metadata, and the open-source Blitz3D compiler backport (`blitzcc_2002/`, zlib/libpng license). It does **not** include any original game executables (`vog.exe`, `blitzsys.dll`, `vog_instalar.exe`), disc images (`vampiromania.iso`), models, textures, audio, or movies. You must supply your own legal retail copy of *Vampiromania - O Game* to run the game with [`vampiromania-port-public`](https://github.com/experimentos-aleatorios/vampiromania-port-public).

## Status

- **100% Byte-Matching BlitzBasic (`src/bb_src/`):** All **639 / 639 functions** (`__MAIN` + 638 `_f*` functions) across all **21 source modules** (`00_main.bb` through `20_vcr_controls_app.bb`, plus `vog_decls.bb`, `vog_data.bb`, and root entry `vog.bb`) compile natively on Linux via [`blitzcc_2002/`](blitzcc_2002/) to **442,073 / 442,073 bit-exact x86 machine-code bytes (`100.00%`)** matching `vog.exe`'s compiled `RT_RCDATA/1111` module — with **zero** relocation masking required, **zero** function offset differences, exact matching counts for all **13,889** relative relocations, **6,956** absolute relocations, **7,828** symbols, **3,764** Latin-1 string literals, and all **2,732** `Data` items (`21,860` bytes).
- **Portable 64-bit ISO C11 (`src/game/`, `src/bb/`):** Complete strictly typed 64-bit C11 translation of all 639 functions (`00_main.c` through `20_vcr_controls_app.c`), **87** Blitz3D Types (`bb_types.h`), **85** globals and **3** arrays (`bb_globals.h`, `vog_globals.c`), **262** Blitz3D runtime declarations (`bb_runtime.h`), and **2,732** `Data` items (`bb_data.c`), compiling cleanly under `-Wall -Wextra -Werror` and playtested start-to-finish across all 10 stages in [`vampiromania-port-public`](https://github.com/experimentos-aleatorios/vampiromania-port-public).
- **`blitzsys.dll` (`src/blitzsys/`):** Clean-room portable C11 implementation of all `blitzsys.dll` exports used by the game (INI reading/writing, directory/file helpers, system time/cursor wrappers).

## 2002 Blitz3D Compiler Backport (`blitzcc_2002/`)

Blitz Research Ltd open-sourced Blitz3D (`v1.108b`, 2014) under the zlib/libpng license (`blitzcc_2002/LICENSE.TXT`). Remarkably, Blitz3D's x86 code generator, Sethi-Ullman register allocator, and assembler remained unchanged between 2002 (`v1.7x`) and 2014 (`v1.108b`). Porting `compiler/` to Linux and stepping back just three post-2002 changes (`--v2002`) reproduces `vog.exe`'s compiled x86 code bit-for-bit:

1. **Calling convention (`tile.cpp`):** Restored 2002 `cdecl` caller stack cleanup (`+argFrame`, originally commented out upstream as `//***** Not needed for STDCALL *****`) and `ret` instead of `ret word N`.
2. **Entry point (`prognode.cpp`):** Omitted post-2002 UserLibs (`__bbLoadLibs` / `__LIBS`) and placed `call __bbRestore(__DATA)` inside `_begin` after `createVars()`.
3. **2002 runtime signature (`vog_2002_syms.txt`):** Uses the 2002 2-argument `EntityRadius%entity#radius` signature (all other 261/262 runtime APIs called by `vog.exe` match `v1.108b` identically).

*(Note: `src/bb_src/vog.bb` matches 100.00% of the compiled game code inside `RT_RCDATA/1111`; `vog.exe`'s outer 32-bit Windows DirectX 7 engine stub and UPX/`GLP` executable packer are replaced by the native portable runtime in [`vampiromania-port-public`](https://github.com/experimentos-aleatorios/vampiromania-port-public).)*

## Verified Retail Checksums

- **Disc image** (`vampiromania.iso`, `111,958,016` bytes, tracked in `vampiromania.iso.sha256`):
  ```
  305d43881e7d4cc8f9ac313aab4765512c8aac2a6ad38301a70b72030bbb72f8  vampiromania.iso
  ```
- **Retail executable** (`vog.exe`, `602,112` bytes):
  ```
  73a144982dab23f72aaa81d62cb662c7ce184bc40d334dfac9288ca1bf2acc73  vog.exe
  ```
- **Retail `RT_RCDATA/1111` executable x86 code section** (`0x000000..0x06bed9`, `442,073` bytes, all 639 functions):
  ```
  f3956044675ebbe50f026c601368327d7602589c70525ffb125f9ff54d4e06ca  bb1111_code.bin[0:442073]
  ```

## Layout

- `src/bb_src/` — Byte-matching BlitzBasic source (`vog.bb`, `vog_decls.bb`, `00_main.bb` .. `20_vcr_controls_app.bb`, `vog_data.bb`).
- `src/game/` — Portable 64-bit ISO C11 game modules (`00_main.c` .. `20_vcr_controls_app.c`, `vog_funcs.h`, `vog_globals.c`).
- `src/bb/` — Core Blitz3D C11 runtime headers and `Data` table (`bb_core.h`, `bb_types.h`, `bb_globals.h`, `bb_runtime.h`, `bb_data.c`).
- `src/blitzsys/` — Clean-room C11 `blitzsys` library (`blitzsys.c`, `blitzsys.h`).
- `blitzcc_2002/` — Standalone Linux Blitz3D compiler with `--v2002` mode (zlib/libpng license).
- `build/verify_match.py` — Builds and verifies the bit-exact SHA-256 match of `src/bb_src/vog.bb`.
- `Makefile` — Standalone verification targets (`make check`, `make verify-match`, `make clean`).

## Verification

Prerequisites: `gcc`, `g++`, `make`, and `python3` on Linux.

```sh
# 1. Verify all C11 translation units under -Wall -Wextra -Werror
make check

# 2. Build blitzcc_2002, compile src/bb_src/vog.bb, and verify 100.00% bit-exact x86 SHA-256 match
make verify-match

# Optional: also compare directly byte-for-byte against your own extracted retail RT_RCDATA/1111
make verify-match BB1111=/path/to/bb1111_code.bin
```

To build and play the native Linux binary, clone [`vampiromania-port-public`](https://github.com/experimentos-aleatorios/vampiromania-port-public) alongside this directory and follow its build instructions.
