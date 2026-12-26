# Vampiromania - O Game (Semantic Decompilation)

Clean-room **semantic decompilation** (complete source lift, **not** a byte-matching recompile of `vog.exe`) of ***Vampiromania - O Game*** (PC, 2002, Green Land Studios / Brasoft Studios).

## Copyright Notice

This repository contains **only** recovered source code, type/runtime headers, and checksum metadata. It does **not** include any original game executables (`vog.exe`, `blitzsys.dll`, `vog_instalar.exe`), disc images (`vampiromania.iso`), models, textures, audio, or movies. You must supply your own legal retail copy of *Vampiromania - O Game* to run the game with [`vampiromania-port-public`](https://github.com/experimentos-aleatorios/vampiromania-port-public).

## Status

- **Game logic (`src/game/` & `src/bb_src/`):** All **639 functions** (`442,096` bytes of compiled Blitz3D `RT_RCDATA/1111` x86 code) recovered across all **21 source modules** (`00_main` through `20_vcr_controls_app`), provided as both portable 64-bit ISO C11 (`src/game/*.c`) and human-readable BlitzBasic (`src/bb_src/*.bb`).
- **Types, globals & `Data` tables (`src/bb/`):** All **87** Blitz3D Types (`bb_types.h`), **85** globals and **3** global arrays (`bb_globals.h`, `vog_globals.c`), **295** Blitz3D runtime API declarations (`bb_runtime.h`), and all **2,732** `Data` items (`bb_data.c`).
- **`blitzsys.dll` (`src/blitzsys/`):** Clean-room portable C11 implementation of all `blitzsys.dll` exports used by the game (INI reading/writing, directory/file helpers, system time/cursor wrappers).

## Methodology: Semantic Decompilation vs. Byte-Matching

This project is a **semantic decompilation**, not a byte-for-byte matching rebuild of the original 2002 Windows executable (`vog.exe`):

- **Why semantic lifting fits Blitz3D:** Unlike heavily optimizing C/C++ compilers targeting stripped console or Win32 binaries, the 2002 Blitz3D compiler emits straightforward, unoptimized stack-based x86 inside `RT_RCDATA/1111` while preserving all original function names, Type structures, global names, and `Data` tables. Every control-flow construct, expression, type, and runtime call can therefore be lifted 1-to-1 into strongly typed, portable 64-bit ISO C11 (`src/game/`) and BlitzBasic (`src/bb_src/`).
- **Diminishing returns of exact byte-matching:** Although Blitz3D was later open-sourced by Blitz Research in 2014 (the v1.106+ codebase, over a decade newer than the 2002 v1.7x release used for `vog.exe`), chasing a byte-identical rebuild of the original packed 32-bit Windows/DirectX 7 executable yields steep diminishing returns — pinning the exact 2002 minor build, runtime stub, and UPX/`GLP` packer adds zero extra readability, zero 64-bit portability, and zero practical value for modding or native preservation.
- **Verification:** Instead of original-compiler hash matching, fidelity is verified by 100% function/data coverage (`639/639` functions, `2,732` `Data` entries), clean standalone ISO C11 compilation (`make check`), **26 automated semantic and gameplay regression self-tests**, and a full start-to-finish playthrough across all 10 stages in [`vampiromania-port-public`](https://github.com/experimentos-aleatorios/vampiromania-port-public).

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
