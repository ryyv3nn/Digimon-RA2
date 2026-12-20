#!/usr/bin/env python3
"""Build orchestrator for Digimon Rumble Arena 2 PC Port (PS2Recomp)."""

from __future__ import annotations

import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PS2RECOMP_DIR = ROOT / "third_party" / "PS2Recomp"
BUILD_TOOLS_DIR = ROOT / "build" / "ps2recomp"
BUILD_GAME_DIR = ROOT / "build" / "game"
ELF_PATH = ROOT / "game_data" / "SLUS_210.67"
TOML_PATH = ROOT / "recomp" / "slus_21067.toml"


def find_vswhere() -> Path | None:
    candidate = Path(r"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe")
    return candidate if candidate.is_file() else None


def find_cmake() -> str | None:
    found = shutil.which("cmake")
    if found:
        return found
    for candidate in (
        Path(r"C:\Program Files\CMake\bin\cmake.exe"),
        Path(r"C:\Program Files (x86)\CMake\bin\cmake.exe"),
        Path(r"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"),
        Path(r"C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"),
    ):
        if candidate.is_file():
            return str(candidate)
    return None


def find_ninja() -> str | None:
    found = shutil.which("ninja")
    if found:
        return found
    local_app = Path(os.environ.get("LOCALAPPDATA", ""))
    for candidate in (
        local_app / r"Microsoft\WinGet\Links\ninja.exe",
        Path(r"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe"),
        Path(r"C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe"),
    ):
        if candidate.is_file():
            return str(candidate)
    return None


def check_toolchain() -> bool:
    cmake = find_cmake()
    ninja = find_ninja()
    vswhere = find_vswhere()
    has_vs = False
    if vswhere:
        out = subprocess.check_output(
            [str(vswhere), "-latest", "-products", "*", "-requires",
             "Microsoft.VisualStudio.Component.VC.Tools.x86.x64", "-property", "installationPath"],
            text=True,
        ).strip()
        has_vs = bool(out)

    print(f"cmake  : {cmake or 'MISSING'}")
    print(f"ninja  : {ninja or 'MISSING'}")
    print(f"MSVC   : {'FOUND' if has_vs else 'MISSING'}")
    print(f"ELF    : {ELF_PATH if ELF_PATH.is_file() else 'MISSING (run tools/extract_iso.py)'}")

    if not cmake or not has_vs:
        print("\nMissing CMake or Visual Studio 2022 C++ Build Tools.")
        print(r"Run once in Administrator PowerShell: .\tools\install_toolchain.ps1")
        return False
    return True


def run(cmd: list[str], cwd: Path | None = None) -> None:
    print("+", " ".join(cmd))
    res = subprocess.run(cmd, cwd=str(cwd) if cwd else None, check=False)
    if res.returncode != 0:
        sys.exit(res.returncode)


def find_built_exe(base: Path, name: str, config: str) -> Path:
    candidates = [
        base / name / config / f"{name}.exe",
        base / config / f"{name}.exe",
        base / f"{name}.exe",
    ]
    for p in base.rglob(f"{name}.exe"):
        candidates.insert(0, p)
    for c in candidates:
        if c.is_file():
            return c
    sys.exit(f"Error: built executable not found: {name}.exe under {base}")


def build_tools(config: str) -> None:
    cmake = find_cmake() or "cmake"
    run([
        cmake, "-S", str(PS2RECOMP_DIR), "-B", str(BUILD_TOOLS_DIR),
        "-DPS2X_BUILD_RUNTIME=OFF",
        "-DPS2X_BUILD_TEST=OFF",
        "-DPS2X_BUILD_STUDIO=OFF",
    ])
    run([
        cmake, "--build", str(BUILD_TOOLS_DIR),
        "--config", config,
        "--target", "ps2_analyzer", "ps2_recomp",
        "--parallel",
    ])


def run_analyze(config: str) -> None:
    if not ELF_PATH.is_file():
        sys.exit(f"Error: {ELF_PATH} missing. Run tools/extract_iso.py first.")
    analyzer = find_built_exe(BUILD_TOOLS_DIR, "ps2_analyzer", config)
    out_toml = ROOT / "recomp" / "slus_21067.analyzed.toml"
    run([str(analyzer), str(ELF_PATH), str(out_toml)], cwd=ROOT)
    print(f"Generated: {out_toml}")


def run_recomp(config: str) -> None:
    if not ELF_PATH.is_file():
        sys.exit(f"Error: {ELF_PATH} missing. Run tools/extract_iso.py first.")
    recomp = find_built_exe(BUILD_TOOLS_DIR, "ps2_recomp", config)
    (ROOT / "recomp" / "out").mkdir(parents=True, exist_ok=True)
    run([str(recomp), str(TOML_PATH)], cwd=TOML_PATH.parent)


def build_game(config: str) -> None:
    cmake = find_cmake() or "cmake"
    run([cmake, "-S", str(ROOT), "-B", str(BUILD_GAME_DIR)])
    run([
        cmake, "--build", str(BUILD_GAME_DIR),
        "--config", config,
        "--target", "dra2_pc",
        "--parallel",
    ])


def main() -> int:
    parser = argparse.ArgumentParser(description="Digimon Rumble Arena 2 PC Port build helper.")
    parser.add_argument(
        "stage",
        choices=["check", "tools", "analyze", "recomp", "game", "all"],
        help="Build pipeline stage",
    )
    parser.add_argument("--config", default="RelWithDebInfo", choices=["Debug", "RelWithDebInfo", "Release"])
    args = parser.parse_args()

    if args.stage == "check":
        return 0 if check_toolchain() else 1

    if not check_toolchain():
        return 1

    if args.stage in ("tools", "all"):
        build_tools(args.config)
    if args.stage in ("analyze",):
        run_analyze(args.config)
    if args.stage in ("recomp", "all"):
        run_recomp(args.config)
    if args.stage in ("game", "all"):
        build_game(args.config)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
