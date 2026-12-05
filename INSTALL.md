# Panduan pemasangan rsv2-nx

Panduan ini menjelaskan cara membuat dan memasang **Tom Clancy's Rainbow Six: Vegas 2** (Xbox 360) di Nintendo Switch
sebagai homebrew `.nro`.

Repositori ini hanya berisi kode, skrip, dan patch. Tidak ada berkas game maupun berkas jadi yang dibagikan. Program,
kode hasil rekompilasi, dan pustaka shader dibuat di komputer Anda sendiri dari **salinan disc Anda sendiri**. NRO berisi
kode game yang sudah diterjemahkan, dan pustaka shader menyimpan shader asli game, sehingga keduanya tidak boleh
disebarkan.

Urutan pengerjaannya:

1. Ekstrak isi disc.
2. Rekompilasi `default.xex` menjadi kode C++.
3. Siapkan toolchain Switch, lalu bangun NRO.
4. Ekstrak dan bangun pustaka shader di komputer (atau ambil dump shader dari konsol).
5. Salin semuanya ke kartu SD.

## Kebutuhan

| Kebutuhan | Rincian |
|---|---|
| Nintendo Switch | Atmosphère dan Homebrew Menu (*title takeover*) |
| Kartu microSD | Ruang kosong sekitar 8 GB, exFAT atau FAT32 |
| Image disc | Tom Clancy's Rainbow Six: Vegas 2 Xbox 360 retail (`.iso`) |
| Komputer | Linux, ruang kosong sekitar 25 GB, `clang` 19+, `cmake`, `ninja`, `python3`, `git` |
| Untuk pustaka shader | `dxc` (DirectX Shader Compiler) dan `spirv-val` (Vulkan SDK) |

Ambil repositori beserta submodulnya:

```
git clone --recursive https://github.com/ipungsx/RSV2-Port-Switch.git rsv2-nx
cd rsv2-nx
```

## Langkah 1. Ekstrak isi disc

```
python3 rsv2/tools/stage_sd.py "Rainbow Six Vegas 2.iso" -o game
```

Hasilnya adalah folder `game/` yang berisi `default.xex` beserta berkas Unreal Engine 3 (`KellerGame/`, `Engine/`).

## Langkah 2. Rekompilasi XEX

```
rsv2/tools/codegen.sh game/default.xex
```

Pada pemakaian pertama, skrip ini membangun alat `rexglue` v0.10.0. Setelah itu skrip menghasilkan kode C++ hasil
rekompilasi ke `rsv2/recomp/generated/default/`. Folder tersebut tidak pernah masuk ke repositori.

### Opsional: ikon dari disc

```
REX_DUMP_SECTIONS=dump rsv2/out/host-sdk/out/linux-amd64/rexglue -f codegen rsv2/recomp/rsv2_manifest.toml
python3 rsv2/tools/make_icon.py dump/image_82000000.bin
```

Perintah ini membuat ikon Homebrew Menu dari gambar judul di `default.xex` dan menyimpannya ke `rsv2/assets/icon.jpg`
(tidak pernah masuk ke repositori). Tanpa langkah ini, NRO memakai ikon bawaan `rsv2/res/icon.jpg`.

## Langkah 3. Toolchain Switch dan NRO

Pasang devkitPro (`switch-dev`, `deko3d`) atau bangun dengan skrip di `toolchain/`, lalu jalankan:

```
rsv2/tools/build_linux.sh
```

Skrip ini menerapkan patch SDK di `rsv2/sdk-patches/` secara berurutan, lalu membangun `rsv2/out/sw/rsv2.nro`.

## Langkah 4. Pustaka shader

Ekstrak shader dari disc atau salin hasil dump `shaders_dump/` dari konsol, lalu bangun pustaka shader:

```
python3 rsv2/tools/extract_disc_shaders.py game -o rsv2/shaders_dump
rsv2/tools/build_shaders.sh rsv2/shaders_dump
```

Hasilnya adalah `rsv2_shaders.dslib` dan `shadercache_dksh.bin`.

## Langkah 5. Pemasangan ke kartu SD

1. Salin `rsv2/out/sw/rsv2.nro` ke `sdmc:/switch/rsv2-nx/rsv2-nx.nro`.
2. Salin `rsv2_shaders.dslib` dan `shadercache_dksh.bin` ke `sdmc:/switch/rsv2-nx/`.
3. Salin folder `game/` ke `sdmc:/switch/rsv2-nx/game/`.
4. Buka Homebrew Menu melalui **title takeover** (tahan R saat membuka game) dan jalankan **Rainbow Six: Vegas 2**.
5. Pada saat dijalankan pertama kali, program otomatis menulis `achievements/names.toml` (47 achievement, 6 bahasa) dari
   `default.xex`.
6. Tekan **ZL + ZR + Minus** di dalam game untuk membuka menu opsi grafis.
