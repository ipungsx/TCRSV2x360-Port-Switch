#!/bin/bash
# Build rsv2.nro with devkitPro's toolchain.
#
#   rsv2/tools/build_linux.sh
# The NRO ends up in rsv2/out/sw/rsv2.nro (copy it as sdmc:/switch/rsv2-nx/rsv2-nx.nro).
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
GEN="${RSV2_GEN_DIR:-$ROOT/rsv2/recomp/generated/default}"
export DEVKITPRO="${DEVKITPRO:-/opt/devkitpro}"
export PATH="$DEVKITPRO/tools/bin:$PATH"
JOBS="${JOBS:-$(getconf _NPROCESSORS_ONLN)}"

[ -x "$DEVKITPRO/devkitA64/bin/aarch64-none-elf-g++" ] || { echo "devkitA64 not found in $DEVKITPRO"; exit 1; }
[ -f "$DEVKITPRO/libnx/lib/libdeko3d.a" ] || { echo "deko3d not installed in $DEVKITPRO/libnx"; exit 1; }
[ -f "$GEN/sources.cmake" ] || { echo "no recompiled code in $GEN: run rsv2/tools/codegen.sh"; exit 1; }

cd "$ROOT"
if [ ! -f sdk/CMakeLists.txt ]; then
  echo "== sdk submodule"
  git submodule update --init sdk
fi
if [ ! -f sdk/thirdparty/uam/uam_api.h ]; then
  echo "== Switch third-party sources"
  (cd sdk && python3 tools/switch_setup.py)
fi

PATCH_STAMP=rsv2/out/sdk-patches.stamp
PATCH_HASH="$(cat "$ROOT"/rsv2/sdk-patches/*.patch | sha256sum | cut -d' ' -f1)"
if [ -f "$PATCH_STAMP" ] && [ "$(cat "$PATCH_STAMP")" = "$PATCH_HASH" ]; then
  echo "== sdk patches already applied"
elif git -C sdk diff --quiet --ignore-submodules -- . ':!thirdparty'; then
  for p in "$ROOT"/rsv2/sdk-patches/*.patch; do
    echo "== sdk patch: $(basename "$p")"
    git -C sdk apply "$p"
  done
  mkdir -p rsv2/out && echo "$PATCH_HASH" > "$PATCH_STAMP"
else
  if [ -f "$ROOT/sdk/src/ui/deko3d/presentador.cpp" ] && grep -q "switch_escala_resolucion" "$ROOT/sdk/src/x360/deko/destinos.cpp" 2>/dev/null && grep -q "kRegBooleanos + 8" "$ROOT/sdk/src/x360/deko/dibujos.cpp" 2>/dev/null; then
    mkdir -p rsv2/out && echo "$PATCH_HASH" > "$PATCH_STAMP"
    echo "== sdk patches already present in sdk/"
  else
    echo "sdk/ has changes that are not this patch series: reset it (git -C sdk checkout -- .) and run again"
    exit 1
  fi
fi

BUILD=rsv2/out/sw
if [ ! -f "$BUILD/build.ninja" ] || [ "${RECONFIGURE:-0}" = 1 ]; then
  echo "== configure"
  cmake -S rsv2 -B "$BUILD" -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE="$ROOT/tools/switch/cmake/switch-devkitA64.cmake" \
    -DREXSDK_DIR="$ROOT/sdk" -DRSV2_GEN_DIR="$GEN" -DREXGLUE_SWITCH_DEKO3D=ON
fi

echo "== build ($JOBS jobs)"
cmake --build "$BUILD" -j "$JOBS"
ls -la "$BUILD/rsv2.nro"
