# rsv2-nx

Buy me a coffee, and support my next project,
Thanks

> https://ko-fi.com/ipungsx
> https://saweria.co/ipungsx

Static recompilation port of **Tom Clancy's Rainbow Six: Vegas 2** (Xbox 360) for Nintendo Switch, built as a native homebrew `.nro` on top of [rexglue-sdk-nx](https://github.com/nx-mod/rexglue-sdk-nx) and inspired by [condemnedCOx360-Port-Switch](https://github.com/ipungsx/condemnedCOx360-Port-Switch).

The game executable (`default.xex`) is statically recompiled from PowerPC to C++ with [ReXGlue](https://github.com/rexglue/rexglue-sdk) v0.10.0 and rendered natively through a deko3d backend.

> [!NOTE]
> You need your own retail Xbox 360 copy of *Tom Clancy's Rainbow Six: Vegas 2*. This repository contains no copyrighted game assets or game code.

## Current Status (v0.1.15)

- Boots and runs on Nintendo Switch (Atmosphère, title takeover mode) using deko3d.
- Uses 1,341 precompiled shaders (10,588 DKSH variants) loaded from `rsv2_shaders.dslib` and `shadercache_dksh.bin`.
- Full 3D rendering fixes for Unreal Engine 3 on Xenos/deko3d: `kUnsignedBiased` texture decoding (`RGB565`/`BC1`/`RGBA8` to `RGBA8_Snorm`), horizontal EDRAM tile resolves, `LightTexture` clear handling, stencil pass preservation, and inverted-Z `EQUAL` depth tolerance.
- Stability fixes for audio streaming reads (`NtReadFile` stale-handle EOF handling), `ObReferenceObject` handle reference counting, `XamUserCreateStatsEnumerator` error return, manual vertex upload ring sizing, and 2 MB virtual memory commit granularity.
- Generates `rsv2/achievements/names.toml` (47 achievements, 6 languages) from `default.xex` on first boot.
- Includes an in-game graphics and controller settings overlay (`ZL + ZR + Minus`).

## Installation (From Release)

1. Download the latest `rsv2-nx-v*.zip` archive from the [Releases](https://github.com/ipungsx/RSV2-Port-Switch/releases) page and extract the `switch/` folder to the root of your microSD card.
2. Extract your own retail Xbox 360 disc (`Rainbow Six Vegas 2.iso`) into a `game/` folder (for example with `python3 rsv2/tools/stage_sd.py "Rainbow Six Vegas 2.iso" -o game`).
3. Copy your `game/` folder (containing `default.xex`, `Engine/`, and `KellerGame/`) into `sdmc:/switch/rsv2-nx/game/`.

Your microSD layout should look like this:

```text
sdmc:/
└── switch/
    └── rsv2-nx/
        ├── rsv2-nx.nro
        ├── rsv2_shaders.dslib
        ├── shadercache_dksh.bin
        ├── rsv2/
        │   └── achievements/
        │       └── names.toml
        └── game/
            ├── default.xex
            ├── Engine/
            └── KellerGame/
```

4. Launch the Homebrew Menu in **title takeover** mode (hold `R` while opening any installed title) and start **Rainbow Six: Vegas 2**. Applet mode does not provide enough memory.

## In-Game Settings Menu

Press **ZL + ZR + Minus** at any time to open the settings overlay. Navigate with the D-Pad or left stick, confirm with `A`, and close with `B`. Settings are saved to `sdmc:/switch/rsv2-nx/rsv2_opciones.toml`.

| Setting | Options | Restart Required |
|---|---|---|
| GPU (Handheld) | 307 MHz, 384 MHz, 460 MHz | Yes |
| Resolution | 540p, 600p, 720p | Yes |
| Texture Filtering | Trilinear, 2x, 4x, 8x, 16x | Yes |
| Anti-Aliasing | Off, FXAA | No |
| FSR 1 | Off, Soft, Medium, Sharp | No |
| Brightness | -5 to +5 | No |
| Gamma | 0.80 to 1.20 | No |
| Vibration | Off, 25%, 50%, 75%, 100% | No |
| FPS Counter | Off, On | No |

## Building from Source

### Requirements

- Linux host with ~25 GB free disk space
- `clang` 19+, `cmake`, `ninja`, `python3`, `git`
- devkitPro (`switch-dev`, `deko3d`) or the self-contained builder in `toolchain/build_devkita64.sh`
- `dxc` (DirectX Shader Compiler) and `spirv-val` (Vulkan SDK) for building the shader library
- Retail Xbox 360 disc image of *Tom Clancy's Rainbow Six: Vegas 2*

### Steps

```bash
git clone --recursive https://github.com/ipungsx/RSV2-Port-Switch.git rsv2-nx
cd rsv2-nx

# 1. Extract your Xbox 360 disc
python3 rsv2/tools/stage_sd.py "Rainbow Six Vegas 2.iso" -o game

# 2. Recompile default.xex to C++ (builds rexglue v0.10.0 on first run)
rsv2/tools/codegen.sh game/default.xex

# 3. Apply SDK patches and build rsv2/out/sw/rsv2.nro
rsv2/tools/build_linux.sh

# 4. Extract disc shaders and compile rsv2_shaders.dslib + shadercache_dksh.bin
python3 rsv2/tools/extract_disc_shaders.py game -o rsv2/shaders_dump
rsv2/tools/build_shaders.sh rsv2/shaders_dump
```

A step-by-step guide in Indonesian is also available in [INSTALL.md](INSTALL.md).

## Repository Layout

| Path | Description |
|---|---|
| `rsv2/` | Switch project: CMake config, Switch glue (`src/`), codegen manifest (`recomp/`), helper scripts (`tools/`), and SDK patches (`sdk-patches/0001..0033`) |
| `shaders/` | Shader pipeline: Xenos microcode -> HLSL -> SPIR-V -> `rsv2_shaders.dslib` and DKSH cache |
| `sdk/` | Git submodule pointing to `rexglue-sdk-nx` (`switch` branch, pinned at `f961303`) |
| `toolchain/` | `build_devkita64.sh` to build devkitA64 from source |
| `tools/switch/cmake/` | `switch-devkitA64.cmake` toolchain file |

## Logs & Troubleshooting

- Always launch via **title takeover** (hold `R` on a game). Running from the Album applet will fail to allocate the 2048 MiB Switch heap.
- Runtime logs and crash traces are written under `sdmc:/switch/rsv2-nx/logs/`. Include those logs when reporting a bug.

## Credits

Built on [rexglue-sdk-nx](https://github.com/nx-mod/rexglue-sdk-nx) (nx-mod), [condemnedCOx360-Port-Switch](https://github.com/ipungsx/condemnedCOx360-Port-Switch), ReXGlue (Tom Clay and contributors, based on Xenia), NFSMW-NX (StevensND), XenosRecomp (hedge-dev), SwitchWakerHD's uam (centollOS), devkitPro, switchbrew, Atmosphère, and FFmpeg. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Legal

Unofficial fan port with no affiliation to Ubisoft Entertainment. "Tom Clancy's Rainbow Six: Vegas 2" is a trademark of its respective owner. You must supply your own legally obtained copy of the game files. Running homebrew requires custom firmware, which carries console ban risk and violates Nintendo's terms of service.

Source code in this repository is licensed under GPL-3.0 (see [LICENSE](LICENSE)). SDK patches follow the SDK's BSD-3-Clause license, and shader translator changes follow MIT.
