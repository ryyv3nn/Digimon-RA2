# Third-Party Notices

This repository's own source code (`src/`, `shaders/`, `tools/`, `config/`, `recomp/*.toml`, `docs/`) is licensed under the [MIT License](LICENSE).

Building and linking `dra2_pc` pulls in the following third-party projects. Compiled binaries that link against `PS2Recomp` are distributed under the terms of the **GNU General Public License v3.0** (GPLv3).

## Core Submodule

### PS2Recomp (`third_party/PS2Recomp`)
- **Upstream:** https://github.com/ran-j/PS2Recomp
- **License:** GNU General Public License v3.0 (`third_party/PS2Recomp/LICENSE`)
- **Role:** Static MIPS R5900 ELF analyzer (`ps2xAnalyzer`), C++ code lifter (`ps2xRecomp`), Emotion Engine / GS / SPU2 runtime (`ps2xRuntime`), and IOP/SIF emulation layer (`ps2xIOP`).

## Runtime & Build Dependencies (Fetched via `PS2Recomp` / CMake)

### raylib
- **Upstream:** https://github.com/raysan5/raylib
- **License:** zlib/libpng License
- **Role:** Window creation, OpenGL 3.3 context management, input handling, and framebuffer presentation.

### Dear ImGui
- **Upstream:** https://github.com/ocornut/imgui
- **License:** MIT License
- **Role:** In-game **F1** Graphics & FPS settings overlay and **F2** PS2 debug panel.

### rlImGui
- **Upstream:** https://github.com/raylib-extras/rlImGui
- **License:** zlib/libpng License
- **Role:** Integration bridge between `raylib` and `Dear ImGui`.

### toml++ / ELFIO / Capstone (Toolchain)
- **Role:** Used by `ps2xAnalyzer` and `ps2xRecomp` at build time for TOML configuration parsing, ELF inspection, and MIPS disassembly. See `third_party/PS2Recomp` for exact vendored versions and licenses.

### FFmpeg (Optional, `DRA2_ENABLE_FFMPEG=ON`)
- **Upstream:** https://ffmpeg.org
- **License:** LGPL v2.1+ or GPL v2+ depending on build configuration.
- **Role:** Optional MPEG video stream decoding inside `ps2xRuntime`.

## Trademarks & Game Rights

*Digimon Rumble Arena 2* and all associated characters, audio, models, textures, and original PlayStation 2 executable code are copyright of Bandai Namco Entertainment, Black Ship Games, Toei Animation, and their respective owners. PlayStation 2 is a registered trademark of Sony Interactive Entertainment. None of these copyrighted materials are included in this repository.
