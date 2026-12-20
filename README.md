<p align="center">
  <img src="docs/images/icon.svg" alt="Digimon Rumble Arena 2 Recompiled icon" width="112" height="112">
</p>

<h1 align="center">Digimon Rumble Arena 2 Recompiled</h1>

<p align="center">
  <strong>A native PC port of the PlayStation 2 game Digimon Rumble Arena 2.</strong>
</p>

<p align="center">
  <a href="https://github.com/ryyv3nn/Digimon-RA2/releases"><img src="https://img.shields.io/github/v/release/ryyv3nn/Digimon-RA2?include_prereleases&label=release" alt="Latest release"></a>
  <a href="https://github.com/ryyv3nn/Digimon-RA2/stargazers"><img src="https://img.shields.io/github/stars/ryyv3nn/Digimon-RA2?style=flat" alt="Stars"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-blue" alt="License: MIT"></a>
  <a href="https://github.com/ryyv3nn/Digimon-RA2/commits/main"><img src="https://img.shields.io/github/last-commit/ryyv3nn/Digimon-RA2?label=last%20commit" alt="Last commit"></a>
  <a href="https://github.com/ryyv3nn/Digimon-RA2/issues"><img src="https://img.shields.io/github/issues/ryyv3nn/Digimon-RA2?label=issues" alt="Open issues"></a>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Windows-x64-0078D6" alt="Windows x64">
  <img src="https://img.shields.io/badge/Linux-x64%20(planned)-FCC624?logo=linux&logoColor=black" alt="Linux x64 planned">
  <img src="https://img.shields.io/badge/OpenGL-3.3%20Core-5586A4?logo=opengl&logoColor=white" alt="OpenGL 3.3 Core">
  <img src="https://img.shields.io/badge/Target-SLUS--21067%20(USA)-003087?logo=playstation&logoColor=white" alt="SLUS-21067 USA">
</p>

<p align="center">
  <a href="https://github.com/ryyv3nn/Digimon-RA2/releases"><strong>Releases</strong></a> ·
  <a href="#installing">Installing</a> ·
  <a href="docs/PLAYING.md">Playing guide</a>
  <br>
  <a href="https://github.com/ryyv3nn/Digimon-RA2/issues">Report an issue</a> ·
  <a href="docs/BUILDING.md">Build from source</a> ·
  <a href="docs/TECHNICAL.md">Technical notes</a> ·
  <a href="CONTRIBUTING.md">Contributing</a>
</p>

## Contents

- [About](#about)
- [Installing](#installing)
- [Building](#building)
- [Status](#status)
- [Graphics & FPS](#graphics--fps)
- [How it fits together](#how-it-fits-together)
- [Legal](#legal)
- [Credits](#credits)

## About

A native Windows PC port of **Digimon Rumble Arena 2** (PlayStation 2, USA v1.02, `SLUS-21067`), built by static recompilation of the retail ELF on top of [`PS2Recomp`](https://github.com/ran-j/PS2Recomp).

The game's MIPS R5900 (Emotion Engine) program code is lifted to C++ ahead of time and compiled into a standard native executable. No PlayStation 2 emulator and no console BIOS are needed to run it, and the game's code is not JIT-recompiled at runtime. The hardware around that code is replaced by the runtime and port layers:

- **The system.** PlayStation 2 syscalls, threads, IOP/SIF RPCs, memory cards, controllers, and file I/O are handled by `ps2xRuntime`, `ps2xIOP`, and game-specific overrides bound to `SLUS_210.67`.
- **The graphics.** Guest Graphics Synthesizer (GS) draw packets are consumed by the runtime renderer, with a PC configuration layer and GLSL 330 post-processing shader pipeline (`sharp_bilinear`, `fxaa`, `crt`, sharpness, and vibrance).
- **Graphics & FPS tuning.** The retail `SLUS_210.67` binary preserves modular named engine sections (`.text.renderCommon`, `.text.sortAndCullScene`, `.text.textureManager`, `.text.updateNodeGraph`, `.text.collision`), providing clean hook points for widescreen projection, internal resolution scaling, and high-FPS frame pacing.
- **In-game controls.** An integrated Dear ImGui settings overlay (**F1**) edits resolution, aspect ratio, upscaling, MSAA, shader preset, and FPS targets live, paired with the `PS2Recomp` debug panel (**F2**).

**None of the game's data is in this repository or in any release:** no ISO images, ELF binaries, IRX modules, models, textures, audio, or movies. You must supply your own legal copy of *Digimon Rumble Arena 2 (USA, Redump, `SLUS-21067`)*.

## Installing

This project is currently in active early development. Pre-built release binaries are not published yet; for now, build from source following [Building](#building) or [docs/BUILDING.md](docs/BUILDING.md).

| Platform | Target Binary | Status |
|---|---|---|
| Windows 10 / 11 (x64, OpenGL 3.3+ GPU) | `dra2_pc.exe` | In progress (build from source) |
| Linux (x86-64) | `dra2_pc` | Planned |

### Required Game Dump

You need your own legal dump of **Digimon Rumble Arena 2 (USA)** matching Redump metadata:

| Field | Expected Value |
|---|---|
| Serial / Region | `SLUS-21067` (USA, NTSC-U, v1.02) |
| Main ELF | `SLUS_210.67` (`4,453,128` bytes) |
| Entry Point | `0x00100008` |
| CRC32 | `0xA6702034` |
| SHA-256 | `590F453C7E39FAEEC8A2E46352B2655A18D1EB6E12FE693FE75583EFCD15DACD` |

See [docs/PLAYING.md](docs/PLAYING.md) for settings, hotkeys, INI options, and troubleshooting.

## Building

Full prerequisites, Ghidra symbol export steps, and troubleshooting are in [docs/BUILDING.md](docs/BUILDING.md).

1. **Clone with submodules:**
   ```shell
   git clone --recursive https://github.com/ryyv3nn/Digimon-RA2.git
   cd Digimon-RA2
   ```
2. **Install the Windows C++ toolchain** (Visual Studio 2022 Build Tools + CMake + Ninja, once in an Administrator PowerShell):
   ```powershell
   .\tools\install_toolchain.ps1
   ```
3. **Extract `SLUS_210.67` from your legal USA ISO** into the gitignored `game_data/` folder:
   ```powershell
   uv run python tools/extract_iso.py "Digimon Rumble Arena 2 (USA).iso"
   ```
4. **Build `PS2Recomp` tools, lift `SLUS_210.67`, and compile `dra2_pc.exe`:**
   ```powershell
   uv run python tools/build.py all
   ```
   Or run each stage individually (`tools`, `analyze`, `recomp`, `game`).
5. **Run:**
   ```powershell
   .\build\game\RelWithDebInfo\dra2_pc.exe
   ```

## Status

| Area | State | Notes |
|---|---|---|
| Repository & build pipeline | Ready | CMake, `PS2Recomp` submodule, ISO extractor, staged build script |
| ELF inspection & verification | Ready | `SLUS_210.67` verified; 11 named engine sections mapped |
| Graphics & FPS config + F1 overlay | Ready | Persistent `dra2_pc.user.ini`, live ImGui UI, frametime graph, GLSL 330 post shaders |
| Game override registration | Ready | `PS2_REGISTER_GAME_OVERRIDE` bound to `SLUS_210.67` (`0x00100008` / `0xA6702034`) |
| Ghidra export & full ELF lift | In progress | Requires `recomp/ghidra_slus_21067.csv` and first `ps2_recomp` pass |
| Boot to title screen (IOP / VFS / pad / audio) | Planned | Map `FILEMAP.TXT` VFS, CD/RPC calls, and controller input |
| Hardware upscaled GS renderer | Planned | Internal scale `1x`–`8x`, MSAA, anisotropy wired into GS backend |
| Widescreen & frustum patch | Planned | Hook `.text.renderCommon` (`0x00425640`) and `.text.sortAndCullScene` (`0x00415CF0`) |
| Unlocked high FPS (`120`/`144`/`240` / uncapped) | Planned | Decouple `.text.updateNodeGraph` (`0x00417EE8`) from fixed-step `.text.collision` (`0x0041AB20`) |

## Graphics & FPS

All visual and performance knobs live in `dra2_pc.user.ini` (defaults in [`config/dra2_pc.default.ini`](config/dra2_pc.default.ini)) and can be adjusted live in-game by pressing **F1**:

- **Display:** Windowed / Fullscreen / Borderless, resolution presets up to 4K, aspect ratio (`4:3`, `16:9`, `21:9`, `stretch`), widescreen projection hack toggle.
- **Graphics:** Internal resolution scale (`1x`–`8x`), texture filtering (`nearest`, `bilinear`, `trilinear`), anisotropic filtering (`1x`–`16x`), MSAA (`0x`–`8x`), GLSL 330 post-processing (`none`, `sharp_bilinear`, `fxaa`, `crt`), sharpness, and vibrance.
- **Performance / FPS:** Target FPS (`30`, `60`, `120`, `144`, `240`, or `0` uncapped), VSync, frame pacing mode, experimental EE clock scale, and a live FPS/frametime HUD.

## How it fits together

```text
Digimon Rumble Arena 2 (USA).iso
  |-- tools/extract_iso.py --------> game_data/SLUS_210.67 + SYSTEM.CNF + FILEMAP.TXT
  |
game_data/SLUS_210.67
  |-- ps2_analyzer / Ghidra -------> recomp/slus_21067.toml (+ ghidra_slus_21067.csv)
  |-- ps2_recomp ------------------> recomp/out/*.cpp        (lifted MIPS R5900 code)
  |
src/ ------------------------------> dra2_pc host runner, INI config, F1 overlay, SLUS_210.67 overrides
shaders/ --------------------------> GLSL 330 post-processing (sharp_bilinear, fxaa, crt)
third_party/PS2Recomp/ ------------> ps2xRuntime, ps2xIOP, GS/SPU2/pad HLE, raylib + Dear ImGui
```

See [docs/TECHNICAL.md](docs/TECHNICAL.md) for the full ELF section map and hook architecture.

## Legal

This project is not affiliated with or endorsed by Bandai Namco Entertainment, Black Ship Games, Toei Animation, or Sony Interactive Entertainment. *Digimon Rumble Arena 2*, its code, and all of its assets belong to their respective owners. No copyrighted game files are included in this repository, and the port requires a legal copy of the game that you own.

This repository's own source code (`src/`, `shaders/`, `tools/`, `config/`, `recomp/*.toml`) is licensed under the [MIT License](LICENSE).

Compiled binaries link against [`PS2Recomp`](https://github.com/ran-j/PS2Recomp) (`ps2xRuntime` and `ps2xIOP`), which is licensed under the **GNU General Public License v3.0**. Any distributed binary built with `PS2Recomp` is therefore subject to the GPLv3, with full third-party license details listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Credits

- [`PS2Recomp`](https://github.com/ran-j/PS2Recomp) by `ran-j` — PlayStation 2 static recompiler, analyzer, IOP layer, and runtime.
- [`raylib`](https://github.com/raysan5/raylib), [`Dear ImGui`](https://github.com/ocornut/imgui), and [`rlImGui`](https://github.com/raylib-extras/rlImGui) — windowing, rendering integration, and in-game settings UI.
- The console static recompilation community (including `N64Recomp`, `XenonRecomp`, `ps3recomp`, and `dod3-recomp`) for pioneering open documentation and workflows.
