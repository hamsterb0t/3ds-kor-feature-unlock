"""Put the files for the SD card together (after building with make):

  python -I tools/make_release.py --version 1.2

-> dist/sd/ (copy its contents to the root of the SD card) and dist/3ds-kor-feature-unlock-v<version>.zip
"""
from __future__ import annotations

import argparse
import shutil
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--version", required=True)
    a = ap.parse_args()
    sd = ROOT / "dist" / "sd"
    if sd.exists():
        shutil.rmtree(sd)
    out = sd / "3ds" / "kor-feature-unlock"
    out.mkdir(parents=True)
    for src, dst in (("kor-feature-unlock.3dsx", "kor-feature-unlock.3dsx"), ("LICENSE", "LICENSE.txt"), ("THIRD_PARTY.md", "THIRD_PARTY.md")):
        shutil.copy(ROOT / src, out / dst)
    (sd / "gm9" / "scripts").mkdir(parents=True)  # GodMode9 looks for scripts here
    shutil.copy(ROOT / "gm9" / "kor-feature-unlock.gm9", sd / "gm9" / "scripts" / "kor-feature-unlock.gm9")
    zp = ROOT / "dist" / f"3ds-kor-feature-unlock-v{a.version}.zip"
    with zipfile.ZipFile(zp, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for f in sorted(p for p in sd.rglob("*") if p.is_file()):
            i = zipfile.ZipInfo(f.relative_to(sd).as_posix(), (2026, 1, 1, 0, 0, 0))    # no clock or PC details in the file
            i.compress_type = zipfile.ZIP_DEFLATED
            z.writestr(i, f.read_bytes())
    print(zp, zp.stat().st_size)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
