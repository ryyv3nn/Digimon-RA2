# Playing Guide

This guide covers launching `dra2_pc`, configuring graphics and FPS, using the in-game overlay, and troubleshooting common issues.

## Supplying Your Game Files

`dra2_pc` does not ship any copyrighted PlayStation 2 files. Extract your legal **Digimon Rumble Arena 2 (USA, Redump)** disc image first:

```powershell
# Extract ELF + disc metadata only (for lifting and boot debugging)
uv run python tools/extract_iso.py "Digimon Rumble Arena 2 (USA).iso"

# Extract full disc contents into game_data/
uv run python tools/extract_iso.py "Digimon Rumble Arena 2 (USA).iso" --all
```

By default, `dra2_pc.exe` resolves `SLUS_210.67` in this order:
1. Command-line argument (`dra2_pc.exe path\to\SLUS_210.67`)
2. Compile-time `DRA2_DEFAULT_BOOT_ELF` path
3. `./game_data/SLUS_210.67` relative to the working directory

## In-Game Hotkeys

| Key | Action |
|---|---|
| `F1` | Toggle **Graphics & FPS Settings** overlay (Dear ImGui) |
| `F2` | Toggle **PS2 Debug Panel** (`PS2Recomp` runtime inspector) |

Hotkeys can be changed via Raylib key codes under `[Overlay]` in `dra2_pc.user.ini` (`290` = `F1`, `291` = `F2`).

## Graphics & FPS Configuration

Defaults are read from `dra2_pc.default.ini` (copied from `config/dra2_pc.default.ini` next to the executable) and overridden by `dra2_pc.user.ini` in the working directory. Clicking **Apply & Save INI** in the `F1` overlay writes `dra2_pc.user.ini` automatically.

### `[Display]`

| Key | Default | Options / Notes |
|---|---|---|
| `window_width` | `1280` | Window width in pixels (presets up to `3840x2160`) |
| `window_height` | `720` | Window height in pixels |
| `fullscreen` | `false` | Exclusive fullscreen toggle |
| `borderless` | `false` | Borderless fullscreen window toggle |
| `aspect_ratio` | `16:9` | `auto`, `4:3`, `16:9`, `21:9`, `stretch` |
| `widescreen_hack` | `true` | Enables `.text.renderCommon` projection patch once wired |

### `[Graphics]`

| Key | Default | Options / Notes |
|---|---|---|
| `internal_scale` | `2` | `1`–`8` (`1x` = 640×448, `2x` = 1280×896, `4x` = 2560×1792, up to `8x`) |
| `texture_filter` | `bilinear` | `nearest`, `bilinear`, `trilinear` |
| `anisotropy` | `8` | `1`, `4`, `8`, `16` |
| `msaa` | `4` | `0`, `2`, `4`, `8` |
| `post_shader` | `sharp_bilinear` | `none`, `sharp_bilinear`, `fxaa`, `crt` (GLSL 330 in `shaders/post_process.fs`) |
| `sharpness` | `0.35` | `0.00`–`1.00` (applies to `sharp_bilinear` and `fxaa`) |
| `vibrance` | `1.00` | `0.50`–`1.50` (`1.00` = untouched colors) |

### `[Performance]`

| Key | Default | Options / Notes |
|---|---|---|
| `target_fps` | `60` | `0` (uncapped), `30`, `60`, `120`, `144`, `240`, or custom `0`–`360` |
| `vsync` | `true` | Host vertical sync |
| `frame_pacing` | `host` | `host`, `guest_vsync`, `uncapped` |
| `ee_clock_scale` | `1.00` | `0.50`–`4.00` experimental EE timing multiplier |

### `[Overlay]`

| Key | Default | Options / Notes |
|---|---|---|
| `show_fps_hud` | `true` | Top-left FPS, frametime (ms), resolution, and scale banner |
| `open_settings_on_boot` | `false` | Open the `F1` settings window automatically on launch |
| `settings_hotkey` | `290` | Raylib key code (`290` = `F1`) |
| `debug_panel_hotkey` | `291` | Raylib key code (`291` = `F2`) |

## Troubleshooting

- **`SLUS_210.67 not found`**: Run `tools/extract_iso.py` on your USA Redump ISO, or pass the path to `SLUS_210.67` as the first command-line argument.
- **Checksum mismatch during extraction**: Only the **USA v1.02 Redump** dump (`SLUS_210.67`, CRC32 `0xA6702034`) is currently supported. Compressed `.chd` archives must be converted back to `.iso` with `chdman` first.
- **Settings reset on launch**: Verify `dra2_pc.user.ini` is writable in the working directory and click **Apply & Save INI** in the `F1` menu.
- **Reporting bugs**: Include your `dra2_pc.user.ini`, console log output, and GPU/OS info when opening an issue — never attach ISO, ELF, or extracted game files.
