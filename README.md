# Vampiromania - O Game (Decompilation)

Clean-room decompilation of ***Vampiromania - O Game*** (PC, 2002, Green Land Studios / Brasoft Studios).

## Copyright Notice

This repository contains **only** recovered source code, type/runtime headers, and checksum metadata. It does **not** include any original game executables (`vog.exe`, `blitzsys.dll`, `vog_instalar.exe`), disc images (`vampiromania.iso`), models, textures, audio, or movies. You must supply your own legal retail copy of *Vampiromania - O Game* to run the game with [`vampiromania-port-public`](https://github.com/experimentos-aleatorios/vampiromania-port-public).

## Status

- **Game logic (`src/game/` & `src/bb_src/`):** All **639 functions** (`442,096` bytes of compiled Blitz3D `RT_RCDATA/1111` x86 code) recovered across all **21 source modules** (`00_main` through `20_vcr_controls_app`), provided as both portable 64-bit ISO C11 (`src/game/*.c`) and human-readable BlitzBasic (`src/bb_src/*.bb`).
- **Types, globals & `Data` tables (`src/bb/`):** All **87** Blitz3D Types (`bb_types.h`), **85** globals and **3** global arrays (`bb_globals.h`, `vog_globals.c`), **295** Blitz3D runtime API declarations (`bb_runtime.h`), and all **2,732** `Data` items (`bb_data.c`).
- **`blitzsys.dll` (`src/blitzsys/`):** Clean-room portable C11 implementation of all `blitzsys.dll` exports used by the game (INI reading/writing, directory/file helpers, system time/cursor wrappers).

## Verified Retail Checksums

- **Disc image** (`vampiromania.iso`, `111,958,016` bytes, tracked in `vampiromania.iso.sha256`):
  ```
  305d43881e7d4cc8f9ac313aab4765512c8aac2a6ad38301a70b72030bbb72f8  vampiromania.iso
  ```
- **Retail executable** (`vog.exe`, `602,112` bytes):
  ```
  73a144982dab23f72aaa81d62cb662c7ce184bc40d334dfac9288ca1bf2acc73  vog.exe
  ```

## Layout

- `src/game/` — Portable 64-bit ISO C11 game modules (`00_main.c` .. `20_vcr_controls_app.c`, `vog_funcs.h`, `vog_globals.c`).
- `src/bb_src/` — Corresponding BlitzBasic source modules (`00_main.bb` .. `20_vcr_controls_app.bb`).
- `src/bb/` — Core Blitz3D C11 runtime headers and `Data` table (`bb_core.h`, `bb_types.h`, `bb_globals.h`, `bb_runtime.h`, `bb_data.c`).
- `src/blitzsys/` — Clean-room C11 `blitzsys` library (`blitzsys.c`, `blitzsys.h`).
- `Makefile` — Standalone C11 syntax verification (`make check`).

## Verification

```sh
make check
```

To build and play the native Linux binary, clone [`vampiromania-port-public`](https://github.com/experimentos-aleatorios/vampiromania-port-public) alongside this directory and follow its build instructions.
