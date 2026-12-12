#!/usr/bin/env python3
"""Compare a fresh build of RawMouseCameraPatcher.exe with the released one.

usage: python3 tools/verify_build.py <built.exe> <released.exe>

The linker writes the build time into the PE header, which also changes the
PE checksum, so those two fields are ignored. Every other byte must match.
"""
import struct
import sys


def normalized(path):
    data = bytearray(open(path, "rb").read())
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    data[pe + 8:pe + 12] = b"\0" * 4    # COFF TimeDateStamp
    data[pe + 88:pe + 92] = b"\0" * 4   # optional header CheckSum
    return bytes(data)


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    a, b = normalized(sys.argv[1]), normalized(sys.argv[2])
    if a == b:
        print(f"MATCH: {len(a)} bytes identical apart from the PE timestamp and checksum")
        return
    diffs = sum(x != y for x, y in zip(a, b)) + abs(len(a) - len(b))
    sys.exit(f"DIFFERENT: {diffs} bytes differ (sizes {len(a)} and {len(b)})")


if __name__ == "__main__":
    main()
