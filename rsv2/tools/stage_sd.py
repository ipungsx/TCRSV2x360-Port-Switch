#!/usr/bin/env python3
"""Extract Tom Clancy's Rainbow Six: Vegas 2 (Xbox 360) ISO into the folder the NRO reads.

    python3 rsv2/tools/stage_sd.py "Tom Clancy's Rainbow Six - Vegas 2.iso" -o game

Copy the output folder to sdmc:/switch/rsv2-nx/game/.
"""
import argparse
import hashlib
import os
import struct
import sys

XGD_OFFSETS = (0xFD90000, 0x2080000, 0x18300000, 0)  # XGD2, XGD3, XGD1, plain XISO
SECTOR = 2048
MAGIC = b"MICROSOFT*XBOX*MEDIA"
CHUNK = 8 << 20

# Retail default.xex (Title ID 55530807, MediaID 1982EE1E).
XEX_SHA256 = "fff626398eef54e1d535b728dd5ff35227d05804e7a5cf92df4c7ead651f1182"


def find_base(f):
    f.seek(0, os.SEEK_END)
    sz = f.tell()
    for base in XGD_OFFSETS:
        if base + 0x10000 + 28 > sz:
            continue
        f.seek(base + 0x10000)
        if f.read(20) == MAGIC:
            return base
    sys.exit("Not an Xbox 360 disc image (no XDVDFS volume found)")


def walk(f, base, sector, size, path, dirs, out):
    f.seek(base + sector * SECTOR)
    data = f.read(size)
    seen, stack = set(), [0]
    while stack:
        o = stack.pop()
        if o in seen or o * 4 + 14 > len(data):
            continue
        seen.add(o)
        p = o * 4
        if data[p:p + 2] == b"\xff\xff":
            continue
        left, right, start, length, attrib, nlen = struct.unpack_from("<HHIIBB", data, p)
        name = data[p + 14:p + 14 + nlen].decode("latin-1")
        if name in ("", ".", "..") or "/" in name or "\\" in name:
            if left:
                stack.append(left)
            if right:
                stack.append(right)
            continue
        full = f"{path}/{name}" if path else name
        if attrib & 0x10:
            dirs.append(full)
            if length:
                walk(f, base, start, length, full, dirs, out)
        else:
            out.append((full, start, length))
        if left:
            stack.append(left)
        if right:
            stack.append(right)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("iso")
    ap.add_argument("-o", "--out", default="game")
    ap.add_argument("--list", action="store_true", help="only list the files")
    a = ap.parse_args()
    if not os.path.isfile(a.iso):
        sys.exit(f"{a.iso}: not found")
    with open(a.iso, "rb") as f:
        base = find_base(f)
        f.seek(base + 0x10000 + 20)
        root, root_size = struct.unpack("<II", f.read(8))
        dirs, files = [], []
        if root_size:
            walk(f, base, root, root_size, "", dirs, files)
        if a.list:
            for n, _, z in sorted(files):
                print(f"{z:>12} {n}")
            return
        names = {n.lower() for n, _, _ in files}
        for need in ("default.xex", "kellergame/config/xenonkellerengine.ini"):
            if need not in names:
                sys.exit(f"{need} is not on this disc: is it Rainbow Six: Vegas 2?")
        os.makedirs(a.out, exist_ok=True)
        for d in sorted(dirs):
            os.makedirs(os.path.join(a.out, *d.split("/")), exist_ok=True)
        for n, start, length in sorted(files, key=lambda x: x[2]):
            dst = os.path.join(a.out, *n.split("/"))
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            have = os.path.getsize(dst) if os.path.exists(dst) else 0
            if have == length:
                continue
            if have > length:
                have = 0
                os.remove(dst)
            f.seek(base + start * SECTOR + have)
            with open(dst, "ab") as w:
                while have < length:
                    chunk = f.read(min(length - have, CHUNK))
                    if not chunk:
                        sys.exit(f"{n}: the image ends early (truncated ISO?)")
                    w.write(chunk)
                    have += len(chunk)
    xex = os.path.join(a.out, "default.xex")
    digest = hashlib.sha256(open(xex, "rb").read()).hexdigest()
    if digest != XEX_SHA256:
        print(f"warning: default.xex sha256 {digest[:16]}... is not the one this port was generated from "
              f"({XEX_SHA256[:16]}...). Regenerate the code from it (rsv2/tools/codegen.sh) or use the retail disc.")
    print(f"Ready: {a.out} ({len(files)} files). Copy it to sdmc:/switch/rsv2-nx/game/")


if __name__ == "__main__":
    main()
