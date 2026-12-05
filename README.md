# rsv2-nx

Buy me a coffee, and support my next project,
Thanks

> https://ko-fi.com/ipungsx
> https://saweria.co/ipungsx

Tom Clancy's Rainbow Six: Vegas 2 (Xbox 360) on the Nintendo Switch as a homebrew NRO, built on
[rexglue-sdk-nx](https://github.com/nx-mod/rexglue-sdk-nx) and inspired by
[condemnedCOx360-Port-Switch](https://github.com/ipungsx/condemnedCOx360-Port-Switch). It is not an emulator: the
game's PowerPC code is statically recompiled to C++ with [ReXGlue](https://github.com/rexglue/rexglue-sdk) v0.10.0 and
built for the Switch with a deko3d renderer.

> [!NOTE]
> You need your own copy of the game (the retail Xbox 360 disc). This repository contains no game data and no
> game code: the recompiled C++ is generated on your computer from your `default.xex`.

**Status: 0.1.1, in progress.** Boots and runs on Switch / `switch2pc` with deko3d, loads 1,341 precompiled shaders
(10,588 DKSH variants) from `rsv2_shaders.dslib`, and generates `achievements/names.toml` (47 achievements, 6
languages) from `default.xex` at startup. A graphics options menu opens with ZL + ZR + Minus. Installation guide
(in Indonesian): [INSTALL.md](INSTALL.md).

## Layout

| Folder | Contents |
|---|---|
| `rsv2/` | The game project: CMake, Switch glue (`src/`), codegen manifest (`recomp/`), scripts (`tools/`), SDK patches |
| `shaders/` | Shader toolchain: Xenos microcode -> HLSL -> SPIR-V -> `rsv2_shaders.dslib` and DKSH cache |
| `sdk/` | **Submodule** -> `rexglue-sdk-nx` (`switch` branch, pinned at `f961303`) |
| `toolchain/` | `build_devkita64.sh`: devkitA64 from its GitHub sources, for machines that cannot reach devkitpro.org |
| `tools/switch/cmake/` | `switch-devkitA64.cmake`, the CMake toolchain file |

## Build

See [INSTALL.md](INSTALL.md). In short:

```
python3 rsv2/tools/stage_sd.py "Rainbow Six Vegas 2.iso" -o game   # extract your disc
rsv2/tools/codegen.sh game/default.xex                             # recompile it
rsv2/tools/build_linux.sh                                          # -> rsv2/out/sw/rsv2.nro
```

## Credits

Everything here stands on `rexglue-sdk-nx` (nx-mod), `condemnedCOx360-Port-Switch`, ReXGlue (Tom Clay and contributors,
built on Xenia), NFSMW-NX (StevensND), XenosRecomp (hedge-dev), SwitchWakerHD's uam (centollOS), devkitPro and
switchbrew, Atmosphère, and FFmpeg. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Legal

Unofficial fan port with no affiliation to Ubisoft Entertainment. "Tom Clancy's Rainbow Six: Vegas 2" is a trademark of
its owner. You provide your own legally obtained copy of the game. No prebuilt files are distributed: the NRO contains
code recompiled from the game, so it is made on your own computer from your copy. Running homebrew requires custom
firmware, which violates Nintendo's terms and can get a console banned.

Source code is under the GPL-3.0 license (see [LICENSE](LICENSE)). The SDK changes are under the SDK's BSD-3-Clause
license, and the shader translator changes under MIT.
