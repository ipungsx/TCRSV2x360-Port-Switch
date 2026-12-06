# Building and Installing rsv2-nx

This guide explains how to build **Tom Clancy's Rainbow Six: Vegas 2** (Xbox 360) for Nintendo Switch as a homebrew `.nro` from your own retail Xbox 360 disc, and how to copy the resulting files to your microSD card.

This repository contains only source code, build scripts, and SDK patches. You must supply your own retail Xbox 360 copy of the game.

## Requirements

| Requirement | Details |
|---|---|
| Nintendo Switch | Atmosphère and Homebrew Menu (**title takeover** mode) |
| microSD card | ~8 GB free space, FAT32 or exFAT |
| Game disc image | Retail Xbox 360 *Tom Clancy's Rainbow Six: Vegas 2* (`.iso`) |
| Build host | Linux, ~25 GB free space, `clang` 19+, `cmake`, `ninja`, `python3`, `git` |
| Shader build tools | `dxc` (DirectX Shader Compiler) and `spirv-val` (Vulkan SDK) |

Clone the repository with its submodule:

```bash
git clone --recursive https://github.com/ipungsx/TCRSV2x360-Port-Switch.git rsv2-nx
cd rsv2-nx
```

## Step 1. Extract the Game Disc

```bash
python3 rsv2/tools/stage_sd.py "Rainbow Six Vegas 2.iso" -o game
```

This creates a `game/` folder containing `default.xex` along with the Unreal Engine 3 data folders (`Engine/`, `KellerGame/`).

## Step 2. Recompile `default.xex`

```bash
rsv2/tools/codegen.sh game/default.xex
```

On the first run, this script builds `rexglue` v0.10.0 and generates the recompiled C++ sources into `rsv2/recomp/generated/default/` (ignored by git).

### Optional: Extract Homebrew Icon from Disc

```bash
REX_DUMP_SECTIONS=dump rsv2/out/host-sdk/out/linux-amd64/rexglue -f codegen rsv2/recomp/rsv2_manifest.toml
python3 rsv2/tools/make_icon.py dump/image_82000000.bin
```

This writes the title icon to `rsv2/assets/icon.jpg` (ignored by git). Without this step, the build uses the default placeholder icon at `rsv2/res/icon.jpg`.

## Step 3. Build the Switch `.nro`

Install devkitPro (`switch-dev`, `deko3d`) or build devkitA64 with `toolchain/build_devkita64.sh`, then run:

```bash
rsv2/tools/build_linux.sh
```

The script applies `rsv2/sdk-patches/` in order and outputs `rsv2/out/sw/rsv2.nro`.

## Step 4. Build the Shader Library and DKSH Cache

Extract the shaders from your `game/` folder (or use a `shaders_dump/` folder from the console) and compile them:

```bash
python3 rsv2/tools/extract_disc_shaders.py game -o rsv2/shaders_dump
rsv2/tools/build_shaders.sh rsv2/shaders_dump
```

This produces `rsv2_shaders.dslib` and `shadercache_dksh.bin`.

## Step 5. Copy to microSD

1. Copy `rsv2/out/sw/rsv2.nro` to `sdmc:/switch/rsv2-nx/rsv2-nx.nro`.
2. Copy `rsv2_shaders.dslib` and `shadercache_dksh.bin` to `sdmc:/switch/rsv2-nx/`.
3. Copy your `game/` folder to `sdmc:/switch/rsv2-nx/game/`.
4. Open the Homebrew Menu via **title takeover** (hold `R` while launching any installed title) and start **Rainbow Six: Vegas 2**.
5. On first boot, the port generates `rsv2/achievements/names.toml` (47 achievements, 6 languages) from `default.xex`.
6. Press **ZL + ZR + Minus** in-game to open the graphics and controller settings menu.
