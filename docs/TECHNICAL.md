# Technical Notes

## Target Binary (`SLUS_210.67`)

| Property | Value |
|---|---|
| Title | Digimon Rumble Arena 2 (USA, NTSC-U) |
| Serial / Version | `SLUS_210.67` (`VER = 1.02`, `VMODE = NTSC`) |
| CPU / Coprocessors | MIPS R5900 (Emotion Engine) + VU0/VU1 microcode |
| PS2 SDK Image | `IOPRP280` |
| Entry Point | `0x00100008` |
| File Size | `4,453,128` bytes |
| CRC32 | `0xA6702034` |
| SHA-256 | `590F453C7E39FAEEC8A2E46352B2655A18D1EB6E12FE693FE75583EFCD15DACD` |

## Named ELF Code Sections & PC Hook Map

Although symbol tables are stripped in retail `SLUS_210.67`, the ELF retains distinct section names for its core engine subsystems. These map directly to planned native PC overrides in `src/overrides/dra2_game_override.cpp`:

| Section | Virtual Address | Size | Role / Planned PC Hook |
|---|---|---|---|
| `.text` | `0x00100000` | `0x3103E0` | Core engine, Lua runtime, main loop, PS2 SDK calls |
| `.vutext` | `0x004103E0` | `0x003E40` | VU1 geometry transform & skinning microprograms |
| `.text.textureManager` | `0x00414220` | `0x001AD0` | Texture upload lifecycle; hook point for HD texture replacement & filtering |
| `.text.sortAndCullScene` | `0x00415CF0` | `0x0021F8` | Frustum culling; widen cull planes for 16:9 / 21:9 widescreen |
| `.text.updateNodeGraph` | `0x00417EE8` | `0x002C38` | Scene graph & animation update; delta-time / interpolation hook for 120–240 FPS |
| `.text.collision` | `0x0041AB20` | `0x003F84` | Fixed-step collision & combat physics (keep deterministic at 60 Hz while decoupling render) |
| `.text.syncSkeleton` | `0x0041EAA8` | `0x002FC8` | Character skeleton bone sync & skinning |
| `.text.aiNodegraph` | `0x00421A70` | `0x001CF8` | CPU fighter pathing & arena navigation |
| `.text.renderMeshInstances` | `0x00423780` | `0x001EA4` | High-level mesh draw submission; future native GPU draw path |
| `.text.renderCommon` | `0x00425640` | `0x0022B4` | Camera projection matrix, viewport, and aspect ratio hook |
| `.text.drawing` | `0x00427900` | `0x001A30` | Low-level GS GIF/DMA packet submission |

## Runtime Override Binding

`src/overrides/dra2_game_override.cpp` registers an exact binary match via `PS2_REGISTER_GAME_OVERRIDE`:

- Executable name: `SLUS_210.67`
- Entry point: `0x00100008`
- CRC32: `0xA6702034`

As reverse engineering identifies stripped PS2 SDK / `IOPRP280` functions and engine entry points, address bindings will be registered through `ps2_game_overrides::bindAddressHandler(...)` inside `applySlus21067Overrides` and mirrored in `recomp/slus_21067.toml` (`stubs` / `skip` / `[patches]`).

## Graphics, Post-Processing & Frame Pacing Architecture

1. **Configuration (`src/config/pc_config.{h,cpp}`):**
   Loads `dra2_pc.default.ini`, overlays `dra2_pc.user.ini`, clamps values to valid ranges, and applies windowing/VSync/FPS changes live via `applyRuntimeDisplayAndPerformance()`.
2. **In-Game Overlay (`src/ui/dra2_settings_overlay.{h,cpp}`):**
   Hooks into `PS2Runtime::setDebugUiCallbacks()` to share a single `rlImGui` context with `PS2DebugPanel`. Tracks a rolling frametime ring buffer for the live `ImGui::PlotLines` graph.
3. **Post-Processing (`shaders/post_process.fs`):**
   GLSL 330 fragment shader accepting `uResolution`, `uMode` (`0` = none, `1` = sharp bilinear, `2` = FXAA lite, `3` = CRT scanlines), `uSharpness`, and `uVibrance`.
4. **High-FPS Strategy:**
   PlayStation 2 fighters tightly couple combat hitboxes and gravity to 60 Hz ticks. The target architecture keeps `.text.collision` fixed-step while interpolating transforms in `.text.updateNodeGraph` and `.text.syncSkeleton` to support 120/144/240 Hz and uncapped presentation without speeding up gameplay.
