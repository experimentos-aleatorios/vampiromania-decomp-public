#!/usr/bin/env python3
"""Verify 100% bit-exact BlitzBasic recompilation of Vampiromania - O Game.

Compiles src/bb_src/vog.bb with blitzcc_2002 --v2002 and verifies:
  1. Exact 442,073-byte x86 executable code section SHA-256 against retail vog.exe
     RT_RCDATA/1111 (0x000000..0x06bed9).
  2. Exact counts for all 639 functions, 87 Types, 85 Globals, 3 Arrays,
     7,828 symbols, 13,889 relative relocations, 6,956 absolute relocations,
     and 21,860-byte __DATA section.
  3. Optional direct byte-by-byte comparison against an extracted bb1111_code.bin
     (auto-detected at work/bb1111_code.bin if present, or passed via --bb1111).
"""
import argparse
import hashlib
import os
import struct
import subprocess
import sys

EXPECTED_CODE_SIZE = 442073  # 0x6bed9 (all 639 functions: __MAIN + 638 _f*)
EXPECTED_CODE_SHA256 = "f3956044675ebbe50f026c601368327d7602589c70525ffb125f9ff54d4e06ca"
EXPECTED_FUNCS = 639
EXPECTED_TYPES = 87
EXPECTED_GLOBALS = 85
EXPECTED_ARRAYS = 3
EXPECTED_SYMS = 7828
EXPECTED_REL = 13889
EXPECTED_ABS = 6956
EXPECTED_DATA_SIZE = 21860


def parse_1111(path: str):
    raw = open(path, "rb").read()
    pos = 0
    (code_sz,) = struct.unpack_from("<I", raw, pos)
    pos += 4
    code = raw[pos : pos + code_sz]
    pos += code_sz

    def read_map(is_sym: bool):
        nonlocal pos
        (n,) = struct.unpack_from("<I", raw, pos)
        pos += 4
        m = {}
        for _ in range(n):
            z = raw.index(b"\x00", pos)
            s = raw[pos:z].decode("latin1")
            pos = z + 1
            (v,) = struct.unpack_from("<I", raw, pos)
            pos += 4
            if is_sym:
                m[s] = v
            else:
                m[v] = s
        return m

    return code, read_map(True), read_map(False), read_map(False)


def main():
    repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    ap = argparse.ArgumentParser(description="Compile src/bb_src/vog.bb and verify bit-exact x86 match.")
    ap.add_argument("--blitzcc", default=os.path.join(repo, "blitzcc_2002", "blitzcc_2002"))
    ap.add_argument("--syms", default=os.path.join(repo, "blitzcc_2002", "vog_2002_syms.txt"))
    ap.add_argument("--input", default=os.path.join(repo, "src", "bb_src", "vog.bb"))
    ap.add_argument("--output", default=os.path.join(repo, "build", "vog.1111"))
    ap.add_argument("--bb1111", default=None, help="Optional extracted retail work/bb1111_code.bin for direct comparison")
    args = ap.parse_args()

    if not os.path.isfile(args.blitzcc):
        print(f"ERROR: compiler not found: {args.blitzcc} (run `make blitzcc` first)", file=sys.stderr)
        return 1

    os.makedirs(os.path.dirname(args.output), exist_ok=True)
    cmd = [args.blitzcc, "--v2002", "--syms", args.syms, "-q", "-o", args.output, args.input]
    p = subprocess.run(cmd, capture_output=True, text=True)
    if p.returncode != 0:
        sys.stderr.write(p.stdout)
        sys.stderr.write(p.stderr)
        return p.returncode

    code, syms, rel, ab = parse_1111(args.output)
    n_funcs = sum(1 for s in syms if s == "__MAIN" or s.startswith("_f"))
    n_types = sum(1 for s in syms if s.startswith("_t"))
    n_globals = sum(1 for s in syms if s.startswith("_v"))
    n_arrays = sum(1 for s in syms if s.startswith("_a"))
    data_sz = len(code) - syms["__DATA"]

    code_end = syms["_fupdatescreen"]
    ep = code.find(b"\x89\xec\x5d\x5f\x5e\x5b\xc3", code_end, code_end + 128)
    if ep == -1:
        print("ERROR: failed to locate _fupdatescreen epilogue", file=sys.stderr)
        return 1
    code_end = ep + 7
    code_sha = hashlib.sha256(code[:code_end]).hexdigest()

    ok = True
    checks = [
        ("Code size", code_end, EXPECTED_CODE_SIZE),
        ("Code SHA-256", code_sha, EXPECTED_CODE_SHA256),
        ("Functions", n_funcs, EXPECTED_FUNCS),
        ("Types", n_types, EXPECTED_TYPES),
        ("Globals", n_globals, EXPECTED_GLOBALS),
        ("Arrays", n_arrays, EXPECTED_ARRAYS),
        ("Symbols", len(syms), EXPECTED_SYMS),
        ("Rel relocs", len(rel), EXPECTED_REL),
        ("Abs relocs", len(ab), EXPECTED_ABS),
        ("__DATA size", data_sz, EXPECTED_DATA_SIZE),
    ]
    for label, got, exp in checks:
        mark = "OK" if got == exp else "FAIL"
        if got != exp:
            ok = False
        print(f"  [{mark:4s}] {label:14s}: {got}" + ("" if got == exp else f" (expected {exp})"))

    # Optional direct byte-by-byte comparison against extracted retail RT_RCDATA/1111
    bb1111_path = args.bb1111
    if bb1111_path is None:
        default_bin = os.path.join(repo, "work", "bb1111_code.bin")
        if os.path.isfile(default_bin):
            bb1111_path = default_bin
    if bb1111_path and os.path.isfile(bb1111_path):
        orig_code = open(bb1111_path, "rb").read()
        raw_match = (orig_code[:EXPECTED_CODE_SIZE] == code[:code_end])
        print(f"  [{'OK' if raw_match else 'FAIL':4s}] Direct raw cmp: {bb1111_path} (442,073 B == {code_end:,} B)")
        if not raw_match:
            ok = False

    if not ok:
        print("FAILED: compiled module does not match retail vog.exe!", file=sys.stderr)
        return 1
    print("PASS: 639/639 functions (442,073/442,073 bytes, 100.00%) match retail vog.exe bit-for-bit!")
    return 0


if __name__ == "__main__":
    sys.exit(main())
