# Contributing

Contributions to **Digimon Rumble Arena 2 Recompiled** are welcome — especially symbol maps, `IOPRP280` / VFS / controller hooks, GS upscaling improvements, widescreen projection fixes, and high-FPS interpolation patches.

## Legal Rules (Strict)

1. **Never commit copyrighted game data.** No `.iso`, `.bin`, `.cue`, `.chd`, `SLUS_210.67`, `.irx`, `.res`, textures, models, audio, or movies.
2. **Never commit generated lifted C++ output** (`recomp/out/`). Only commit metadata, TOML configs, patches, symbol CSVs with clean community names, and hand-written C++ overrides.
3. **Never upload dumps or extracted assets** in Issues or Pull Requests.

## Repository Layout

```text
.
├── .github/                  # Issue/PR templates and repo hygiene workflow
├── config/                   # Default PC configuration (dra2_pc.default.ini)
├── docs/                     # Playing, Building, and Technical documentation
├── recomp/                   # PS2Recomp TOML config & Ghidra symbol CSV (recomp/out/ gitignored)
├── shaders/                  # GLSL 330 post-processing shaders
├── src/
│   ├── config/               # INI parser, validation, live runtime display/FPS applier
│   ├── overrides/            # SLUS_210.67 exact-match runtime overrides
│   ├── ui/                   # Dear ImGui F1 Settings overlay & frametime HUD
│   └── main.cpp              # Host entry point
├── third_party/PS2Recomp/    # Upstream PS2Recomp submodule
└── tools/                    # ISO verifier/extractor, staged build runner, toolchain installer
```

## Coding Style

- **C++20** with formatting defined in [`.clang-format`](.clang-format) (4-space indent, 100-column limit, LLVM-derived style).
- Keep `src/` self-contained and clean of raw platform hacks where `raylib` / `PS2Recomp` abstractions exist.
- Document every reverse-engineered address in `src/overrides/dra2_game_override.cpp` and `docs/TECHNICAL.md` with its virtual address (`0x00XXXXXX`), ELF section, and observed behavior.
- Python helper scripts in `tools/` should target Python 3.11+ using standard library modules only (zero external pip installs required).

## Submitting a Pull Request

1. Fork the repository and create a focused branch (e.g., `feat/widescreen-frustum`, `fix/iop-filemap`).
2. Verify `git status` contains zero ignored/copyrighted files.
3. Verify your changes compile cleanly (`uv run python tools/build.py game`) and update relevant docs (`README.md`, `docs/TECHNICAL.md`, `docs/PLAYING.md`) when adding user-facing settings or hooks.
4. Open a Pull Request describing what changed, how you tested it on `SLUS_210.67`, and any known limitations.
