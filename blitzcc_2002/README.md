# blitzcc_2002

Altered standalone Linux port and 2002-compatibility mode (`--v2002`) of Blitz Research Ltd's open-source **Blitz3D v1.108b** compiler (`compiler/`, `config/`, `linker/linker.h`, `stdutil/stdutil.h`), released under the zlib/libpng license (see `LICENSE.TXT`).

## Modifications from Upstream Blitz3D v1.108b

Per clause 2 of the zlib/libpng license, this directory contains an altered source version plainly marked as follows:

1. **POSIX / Linux portability:**
   - Replaced Win32 `<windows.h>` / `GetFullPathName` / MSVC `_control87`+`_asm` in `compiler/std.h`, `compiler/parser.cpp`, `compiler/exprnode.cpp`, and `stdutil/stdutil.cpp` with standard C++/POSIX equivalents (`lrintf`, `realpath`, `snprintf`, `ecvt`/`gcvt`).
   - Added standalone CLI driver (`blitzcc_main.cpp`) that emits Blitz3D's `RT_RCDATA/1111` module format (`code_sz`, `code`, `symbols`, `rel_relocs`, `abs_relocs`) directly without requiring Windows DLLs (`linker.dll` / `runtime.dll`).
   - Fixed two MSVC 6.0 `for`-loop scoping statements in `compiler/stmtnode.cpp` and backslash `#include` paths in `compiler/assem.h` and `compiler/assem_x86/asm_insts.cpp`.
   - Resolved `Include` paths relative to the including source file's directory in `compiler/parser.cpp`.

2. **2002 Blitz3D code-generation compatibility (`--v2002`):**
   - **Calling convention (`compiler/codegen_x86/tile.cpp`):** Restored Blitz3D's original 2002 `cdecl` caller stack cleanup (`codeFrags.push_back("+"+itoa(argFrame))`, originally left commented out upstream with `//***** Not needed for STDCALL *****`) and `ret` instead of `ret word N`.
   - **Entry point (`compiler/prognode.cpp`):** Omitted post-2002 UserLibs (`__bbLoadLibs` / `__LIBS`) and emitted `call __bbRestore(__DATA)` inside `_begin` after `createVars()`.
   - **String encoding (`compiler/exprnode.cpp`):** Decodes UTF-8 string literals in `.bb` source files into single-byte Latin-1 / Windows-1252 when emitting 2002 module data.
   - **2002 runtime signatures (`vog_2002_syms.txt`):** Uses the 2002 `EntityRadius%entity#radius` (2-argument) signature alongside the other 261 unchanged Blitz3D runtime APIs.

## Usage

```sh
make -j$(nproc)
./blitzcc_2002 --v2002 --syms vog_2002_syms.txt -o ../build/vog.1111 ../src/bb_src/vog.bb
```
