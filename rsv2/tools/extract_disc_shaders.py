#!/usr/bin/env python3
"""Extract Xenos shader containers (0x102A11xx) from Rainbow Six: Vegas 2 .shaders caches."""

import argparse
import hashlib
import os
import struct
import sys


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("game_dir", help="Path to extracted game folder (containing KellerGame/)")
    ap.add_argument("-o", "--out", required=True, help="Output directory for extracted {vs,ps}_*.bin containers")
    args = ap.parse_args()

    os.makedirs(args.out, exist_ok=True)
    shader_files = []
    for root, _, files in os.walk(args.game_dir):
        for fn in sorted(files):
            if fn.lower().endswith(".shaders"):
                shader_files.append(os.path.join(root, fn))
    shader_files.sort()

    seen = set()
    vs_count = 0
    ps_count = 0
    total_hits = 0
    for path in shader_files:
        data = open(path, "rb").read()
        pos = 0
        n = len(data)
        while pos + 36 <= n:
            hit = data.find(b"\x10\x2a\x11", pos)
            if hit < 0:
                break
            if hit + 36 > n:
                break
            flags, vsz, psz = struct.unpack_from(">III", data, hit)
            total = vsz + psz
            if (flags & 0xFFFFFF00) == 0x102A1100 and (flags & 0xFF) in (0, 1) and vsz >= 36 and psz > 0 and (psz % 4) == 0 and 36 <= total <= (4 << 20) and hit + total <= n:
                blob = data[hit : hit + total]
                digest = hashlib.sha256(blob).hexdigest()[:16]
                is_vs = (flags & 1) != 0
                if digest not in seen:
                    seen.add(digest)
                    stage = "vs" if is_vs else "ps"
                    if is_vs:
                        vs_count += 1
                    else:
                        ps_count += 1
                    out_path = os.path.join(args.out, f"{stage}_{digest}.bin")
                    with open(out_path, "wb") as wf:
                        wf.write(blob)
                total_hits += 1
                pos = hit + total
            else:
                pos = hit + 1

    print(f"Scanned {len(shader_files)} .shaders files: {total_hits} containers -> {len(seen)} unique ({vs_count} VS, {ps_count} PS) in {args.out}")


if __name__ == "__main__":
    main()
