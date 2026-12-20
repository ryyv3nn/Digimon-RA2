#!/usr/bin/env python3
"""Extract Digimon Rumble Arena 2 (USA, SLUS-21067) from a legal Redump ISO."""

from __future__ import annotations

import argparse
import hashlib
import shutil
import subprocess
import sys
import zlib
from pathlib import Path

EXPECTED_ELF_NAME = "SLUS_210.67"
EXPECTED_ELF_SIZE = 4_453_128
EXPECTED_ELF_CRC32 = 0xA6702034
EXPECTED_ELF_SHA256 = "590F453C7E39FAEEC8A2E46352B2655A18D1EB6E12FE693FE75583EFCD15DACD"


def find_7z() -> str:
    exe = shutil.which("7z") or shutil.which("7za")
    if not exe:
        sys.exit("Error: 7z not found on PATH. Install 7-Zip or NanaZip.")
    return exe


def verify_elf(elf_path: Path) -> bool:
    data = elf_path.read_bytes()
    size = len(data)
    crc32 = zlib.crc32(data) & 0xFFFFFFFF
    sha256 = hashlib.sha256(data).hexdigest().upper()

    print(f"ELF:    {elf_path}")
    print(f"Size:   {size} bytes (expected {EXPECTED_ELF_SIZE})")
    print(f"CRC32:  0x{crc32:08X} (expected 0x{EXPECTED_ELF_CRC32:08X})")
    print(f"SHA256: {sha256}")

    ok = (
        size == EXPECTED_ELF_SIZE
        and crc32 == EXPECTED_ELF_CRC32
        and sha256 == EXPECTED_ELF_SHA256
    )
    if ok:
        print("Status: VERIFIED (Digimon Rumble Arena 2 USA v1.02 Redump)")
    else:
        print("Status: MISMATCH (not USA v1.02 Redump or corrupted dump)")
    return ok


def main() -> int:
    parser = argparse.ArgumentParser(description="Extract SLUS_210.67 & assets from USA ISO.")
    parser.add_argument("iso", type=Path, help="Path to Digimon Rumble Arena 2 (USA).iso")
    parser.add_argument(
        "--out",
        type=Path,
        default=Path(__file__).resolve().parent.parent / "game_data",
        help="Output directory (gitignored, default: game_data/)",
    )
    parser.add_argument(
        "--all",
        action="store_true",
        help="Extract all disc assets (~1.3 GB) instead of ELF + metadata only",
    )
    args = parser.parse_args()

    if not args.iso.is_file():
        print(f"Error: ISO not found: {args.iso}", file=sys.stderr)
        return 1

    args.out.mkdir(parents=True, exist_ok=True)
    seven_zip = find_7z()

    if args.all:
        cmd = [seven_zip, "x", str(args.iso), f"-o{args.out}", "-y"]
    else:
        cmd = [
            seven_zip,
            "e",
            str(args.iso),
            f"-o{args.out}",
            EXPECTED_ELF_NAME,
            "SYSTEM.CNF",
            "FILEMAP.TXT",
            "-y",
        ]

    print("Running:", " ".join(cmd))
    res = subprocess.run(cmd, check=False)
    if res.returncode != 0:
        return res.returncode

    elf_path = args.out / EXPECTED_ELF_NAME
    if not elf_path.is_file():
        print(f"Error: {EXPECTED_ELF_NAME} was not found inside ISO.", file=sys.stderr)
        return 1

    return 0 if verify_elf(elf_path) else 2


if __name__ == "__main__":
    raise SystemExit(main())
