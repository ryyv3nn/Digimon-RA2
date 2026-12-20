# Building from Source

## Prerequisites (Windows 10/11 x64)

- **Visual Studio 2022 Build Tools** (or Visual Studio 2022 Community) with the **Desktop development with C++** workload and Windows 10/11 SDK
- **CMake** `>= 3.21`
- **Ninja** (recommended)
- **Git** (with submodule support)
- **Python 3.11+** (or [`uv`](https://docs.astral.sh/uv/))
- **7-Zip / NanaZip** (`7z` on `PATH`) for ISO extraction
- **Ghidra + JDK 17** (recommended for exporting accurate function boundaries from the stripped retail ELF)
- A legal dump of **Digimon Rumble Arena 2 (USA, Redump)** (`SLUS-21067`)

## 1. Clone the Repository

```shell
git clone --recursive https://github.com/ryyv3nn/Digimon-RA2.git
cd Digimon-RA2
```

If you cloned without `--recursive`:

```shell
git submodule update --init --recursive
```

## 2. Install the Windows C++ Toolchain

If MSVC Build Tools, CMake, or Ninja are not installed yet, run the helper script once from an Administrator PowerShell:

```powershell
.\tools\install_toolchain.ps1
```

Verify the environment afterwards:

```powershell
uv run python tools/build.py check
```

## 3. Extract `SLUS_210.67`

```powershell
uv run python tools/extract_iso.py "Digimon Rumble Arena 2 (USA).iso"
```

This extracts `SLUS_210.67`, `SYSTEM.CNF`, and `FILEMAP.TXT` into the gitignored `game_data/` folder and verifies size (`4,453,128` bytes), CRC32 (`0xA6702034`), and SHA-256. Pass `--all` to extract all disc assets.

## 4. Build `PS2Recomp` Tools

```powershell
uv run python tools/build.py tools
```

This builds `ps2_analyzer.exe` and `ps2_recomp.exe` under `build/ps2recomp/`.

## 5. Generate Function Boundaries & Lift the ELF

Because the retail `SLUS_210.67` executable is stripped, function boundaries come from either Ghidra (recommended) or `ps2_analyzer`:

- **Recommended (Ghidra):**
  1. Import `game_data/SLUS_210.67` in Ghidra (MIPS R5900 / PS2 Emotion Engine) and run auto-analysis.
  2. Run `third_party/PS2Recomp/ps2xRecomp/tools/ghidra/ExportPS2Functions.java`.
  3. Save the exported CSV to `recomp/ghidra_slus_21067.csv` and uncomment `ghidra_output = "ghidra_slus_21067.csv"` in `recomp/slus_21067.toml`.
- **Fallback (`ps2_analyzer`):**
  ```powershell
  uv run python tools/build.py analyze
  ```
  Generates an initial `recomp/slus_21067.analyzed.toml` to inspect or merge into `recomp/slus_21067.toml`.

Lift `SLUS_210.67` to C++ sources under `recomp/out/`:

```powershell
uv run python tools/build.py recomp
```

## 6. Build `dra2_pc`

```powershell
uv run python tools/build.py game
```

Or run the entire pipeline (`tools` -> `recomp` -> `game`) in one command:

```powershell
uv run python tools/build.py all --config RelWithDebInfo
```

Valid `--config` values are `Debug`, `RelWithDebInfo` (default), and `Release`.

The post-build step copies `config/dra2_pc.default.ini`, `shaders/`, and any staged FFmpeg runtime DLLs next to `dra2_pc.exe` under `build/game/<config>/`.

## CMake Options

Pass extra flags manually with `cmake -S . -B build/game <flags>`:

| Option | Default | Description |
|---|---|---|
| `DRA2_ENABLE_DEBUG_UI` | `ON` | Build the `F1` ImGui settings overlay and `F2` PS2 debug panel |
| `DRA2_ENABLE_FFMPEG` | `ON` | Enable FFmpeg MPEG video decoding in `ps2_runtime` |
| `DRA2_RECOMP_DIR` | `recomp/out` | Directory containing `ps2_recomp` generated C++ files |
| `DRA2_DEFAULT_BOOT_ELF` | `game_data/SLUS_210.67` | Default ELF path embedded for local development runs |

If `recomp/out/` has no generated `.cpp` files yet, CMake falls back to the placeholder function table in `PS2Recomp` so you can still test the host runner, INI system, and `F1`/`F2` UI overlay.

## Common Build Issues

- **`cmake` or `MSVC` reported `MISSING`**: Open a fresh terminal after running `tools/install_toolchain.ps1` so updated `PATH` entries take effect.
- **Slow first configure**: `ps2xRuntime` fetches `raylib` (`5.5`), `Dear ImGui` (`v1.92.7-docking`), and `rlImGui` via CMake `FetchContent` on the first run; subsequent builds reuse the cache in `build/game/_deps/`.
- **Parallel MSVC PDB contention**: `CMakeLists.txt` already passes `/FS` and `/FORCE:MULTIPLE` on MSVC. If memory usage spikes while compiling lifted files, pass `--parallel 4` to `cmake --build`.
