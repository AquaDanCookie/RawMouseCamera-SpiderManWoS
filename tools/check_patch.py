#!/usr/bin/env python3
"""Check that the 1.1 patch bytes inside the patchers come from camera_patch.s.

usage: python3 tools/check_patch.py      (run from the repository root)

Needs i686-w64-mingw32 binutils (as, ld, objcopy, nm). It checks that:
  - the code cave in source/RawMouseCameraPatcher.c is exactly the assembled
    source/camera_patch.s, followed by the four float constants it reads
  - every call that 1.1 writes or redirects in the game code lands on a
    symbol in camera_patch.s
  - raw_mouse_camera_patcher.py carries the same patch table as the C patcher
"""
import ast
import os
import re
import struct
import subprocess
import sys
import tempfile

IMAGE_DELTA = 0x400000      # file offset + this = virtual address in the game exe
CAVE_OFF = 0x778A70         # file offset of the code cave (VA 0xB78A70)
DATA_OFF = 0x778F10         # K_X, K_Y, ONE, NEG1 used by camera_patch.s
TOOL = "i686-w64-mingw32-"


def c_table(path):
    src = open(path).read()
    arrays = {m.group(1): bytes(int(x) for x in m.group(2).split(","))
              for m in re.finditer(r"static const unsigned char (\w+)\[\] = \{([\d,]+)\};", src)}
    rows = re.findall(r"\{0x([0-9A-F]+), (\d+), (\w+), (\w+), (\w+)\}", src)
    return [(int(off, 16), arrays[o], arrays[a], arrays[b]) for off, ln, o, a, b in rows]


def py_table(path):
    src = open(path).read()
    body = src[src.index("BLOCKS = [") + len("BLOCKS = "):]
    body = body[:body.index("\n]") + 2]
    body = body.replace("bytes.fromhex(", "(")
    return [(off, bytes.fromhex(o), bytes.fromhex(a), bytes.fromhex(b))
            for off, o, a, b in ast.literal_eval(body)]


def assemble(src, tmp):
    obj, exe, binf = (os.path.join(tmp, n) for n in ("c.o", "c.exe", "c.bin"))
    subprocess.run([TOOL + "as", "--32", "-o", obj, src], check=True)
    subprocess.run([TOOL + "ld", "-m", "i386pe", "--image-base", "0", "-Ttext", "0xB78A70",
                    "-e", "_start", "-o", exe, obj], check=True)
    subprocess.run([TOOL + "objcopy", "-O", "binary", "-j", ".text", exe, binf], check=True)
    syms = {}
    for line in subprocess.run([TOOL + "nm", exe], capture_output=True, text=True, check=True).stdout.splitlines():
        parts = line.split()
        # prefer camera_patch.s labels over linker aliases such as ___tls_start__
        if len(parts) == 3 and parts[1] in "tT" and parts[2][0] not in "_.":
            syms[int(parts[0], 16)] = parts[2]
    return open(binf, "rb").read(), syms


def main():
    ok = True
    table = c_table("source/RawMouseCameraPatcher.c")
    with tempfile.TemporaryDirectory() as tmp:
        code, syms = assemble("source/camera_patch.s", tmp)

    cave = next(b for b in table if b[0] == CAVE_OFF)
    new = cave[3]
    consts = struct.pack("<4f", 0.3, 0.3, 1.0, -1.0)
    d = DATA_OFF - CAVE_OFF
    expect = code + b"\0" * (d - len(code)) + consts + b"\0" * (len(new) - d - len(consts))
    if new == expect and not any(cave[1]):
        print(f"OK   code cave: {len(code)} bytes of camera_patch.s + constants 0.3, 0.3, 1.0, -1.0")
    else:
        ok = False
        print("FAIL code cave does not match camera_patch.s")

    for off, orig, _, new in table:
        if off == CAVE_OFF:
            continue
        # new calls written into the game code
        for i in range(len(new) - 4):
            if new[i] == 0xE8 and orig[i] != 0xE8:
                va = off + i + IMAGE_DELTA
                target = (va + 5 + struct.unpack_from("<i", new, i + 1)[0]) & 0xFFFFFFFF
                name = syms.get(target)
                ok &= name is not None
                print(f"{'OK  ' if name else 'FAIL'} call at {va:#x} -> {target:#x} {name or '(not a camera_patch.s symbol)'}")
        # existing calls whose 4-byte target was changed (the E8 opcode sits just before the block)
        if len(new) == 4:
            va = off - 1 + IMAGE_DELTA
            was = (va + 5 + struct.unpack("<i", orig)[0]) & 0xFFFFFFFF
            if 0x401000 <= was < 0xB78A70:
                target = (va + 5 + struct.unpack("<i", new)[0]) & 0xFFFFFFFF
                name = syms.get(target)
                ok &= name is not None
                print(f"{'OK  ' if name else 'FAIL'} call at {va:#x} redirected {was:#x} -> {target:#x} "
                      f"{name or '(not a camera_patch.s symbol)'}")

    if py_table("raw_mouse_camera_patcher.py") == table:
        print(f"OK   Python and C patchers carry the same {len(table)} patch blocks")
    else:
        ok = False
        print("FAIL Python and C patch tables differ")

    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
