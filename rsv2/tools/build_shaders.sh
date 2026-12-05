#!/bin/bash
# Build RSV2's deko3d shader library from extracted containers or console shaders_dump/.
#
#   DXC=/path/to/dxc VAL=/path/to/spirv-val DKSH=1 rsv2/tools/build_shaders.sh <shaders_dump> <out>
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
IN="${1:?usage: build_shaders.sh <shaders_dump> <out>}"
OUT="${2:?usage: build_shaders.sh <shaders_dump> <out>}"
"$ROOT/shaders/build_library.sh" "$IN" "$OUT"
if [ -f "$OUT/cco_shaders.dslib" ] && [ ! -f "$OUT/rsv2_shaders.dslib" ]; then
  mv -f "$OUT/cco_shaders.dslib" "$OUT/rsv2_shaders.dslib"
fi
ls -la "$OUT/rsv2_shaders.dslib" "$OUT"/shadercache_dksh.bin 2>/dev/null || true
