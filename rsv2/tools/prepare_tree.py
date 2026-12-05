#!/usr/bin/env python3
"""Mirror RSV2's recompiled tree (generated/default/) for the Switch build (from ds2-nx).

Usage: prepare_tree.py <generated/default> <out_dir> [--local-regs on|off|check <source dir>...]
"""
import hashlib
import os
import re
import subprocess
import sys
from pathlib import Path

src = Path(sys.argv[1]).resolve()
out = Path(sys.argv[2]).resolve()
mode, sources = "off", []
if len(sys.argv) > 3:
    if sys.argv[3] != "--local-regs" or len(sys.argv) < 5 or sys.argv[4] not in ("on", "off", "check"):
        sys.exit(__doc__)
    mode, sources = sys.argv[4], sys.argv[5:]
here = Path(__file__).resolve().parent
PCH = "rsv2_pch.h"
STAMP = out / "patch_local_regs.stamp"
MANIFEST = out / "patch_local_regs.files"

patched = set()
if mode != "off" and STAMP.exists() and MANIFEST.exists():
    patched = {Path(l) for l in MANIFEST.read_text().split("\n") if l}

n = 0
for root, dirs, files in os.walk(src):
    rel = Path(root).relative_to(src)
    (out / rel).mkdir(parents=True, exist_ok=True)
    for f in files:
        if rel == Path(".") and f == PCH:
            continue
        if rel / f in patched:
            continue
        link = out / rel / f
        target = Path(root) / f
        if link.is_symlink() or link.exists():
            if link.is_symlink() and Path(os.readlink(link)) == target:
                continue
            link.unlink()
        link.symlink_to(target)
        n += 1
subprocess.check_call([sys.executable, str(here / "make_nx_pch.py"), str(src / PCH), str(out / PCH)])
print(f"{n} links in {out}")


def inputs():
    h = hashlib.sha256()
    h.update(mode.encode())
    h.update((here / "patch_local_regs.py").read_bytes())
    for root, dirs, files in os.walk(src):
        dirs.sort()
        for f in sorted(files):
            st = os.stat(os.path.join(root, f))
            h.update(f"{os.path.relpath(os.path.join(root, f), src)} {st.st_size} {st.st_mtime_ns}\n".encode())
    names = set()
    for d in sources:
        for root, _, files in os.walk(d):
            for f in files:
                if f.endswith((".cpp", ".h", ".hpp", ".cc", ".inc")):
                    text = open(os.path.join(root, f), encoding="utf-8", errors="replace").read()
                    names.update(re.findall(r"REX_EXTERN\([^)]*\)\s*[{;]|#define \w+\(.*REX_EXTERN.*", text))
                    names.update(re.findall(r"^\w+\(\w+, \d+\)$", text, re.M))
                    names.update(re.findall(r"\b\w*(?:__\w+|_[0-9A-F]{8})\b", text))
    h.update("\n".join(sorted(names)).encode())
    return h.hexdigest()


if mode == "off":
    for p in (STAMP, MANIFEST):
        if p.exists():
            p.unlink()
else:
    stamp = inputs()
    if not STAMP.exists() or STAMP.read_text().strip() != stamp or not patched:
        env = dict(os.environ, PLR_CHECK="1" if mode == "check" else "0")
        subprocess.check_call([sys.executable, str(here / "patch_local_regs.py"), str(src), str(out)] + sources,
                              env=env)
        STAMP.write_text(stamp + "\n")
    else:
        print("patch_local_regs: up to date")
