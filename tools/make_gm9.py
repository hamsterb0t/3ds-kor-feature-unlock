"""Make the GodMode9 script that copies the original files the app needs from the console to the SD card:

  python -I tools/make_gm9.py            -> gm9/kor-feature-unlock.gm9
  python -I tools/make_gm9.py --check    fails if that file is not what this tool makes

Why: a real console does not let an app read the RomFS of another program, such as the HOME Menu
(FS refuses it with D9004676; emulators do not check this). GodMode9 can read it. The script only reads
the console's memory (1: SysNAND or 4: EmuNAND, see find_nand) and writes only to
0:/3ds/kor-feature-unlock/source/<TID>/<path>, where the app looks first. The app checks the SHA-256 of
every file, so a wrong or old copy is never used.

The list of files: every source of data/kit.bin, and the files source/console.c reads with console_file()
outside the kit (the fonts). It needs GodMode9 v2.1.1 or newer (for/next).
"""
from __future__ import annotations

import argparse
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "gm9" / "kor-feature-unlock.gm9"
APP = "0:/3ds/kor-feature-unlock"
DST = APP + "/source"
HOME = 0x000400300000A902   # the Korean HOME Menu
EMUNANDS = 4                # Luma3DS starts up to four
SAFE = re.compile(r"[A-Za-z0-9_./-]+")  # no spaces or quotes: one argument each, as GodMode9 splits them


def kit_sources(kit: bytes) -> list[tuple[int, str]]:
    if kit[:4] != b"KFU1":
        raise SystemExit("data/kit.bin: not a kit")
    nsrc = struct.unpack_from("<H", kit, 4)[0]
    p, out = 8, []
    for _ in range(nsrc):
        tid, npath = struct.unpack_from("<Q", kit, p)[0], kit[p + 9]
        out.append((tid, kit[p + 10:p + 10 + npath].decode("ascii")))
        p += 10 + npath + 4 + 32
    return out


def extra_sources(console_c: str) -> list[tuple[int, str]]:
    return [(int(t, 16), path) for t, path in re.findall(r'console_file\(0x([0-9A-Fa-f]{16})ULL,\s*"([^"]+)"', console_c)]


# Titles that the app only saves on the SD Card, as a CIA file (title -> its first content, as GodMode9 names it in the CIA)
SD_CIA = {0x0004001000021000: "0000.00000051"}   # the US System Settings: only their banner is used


# The original Korean font, which the app saves when the console's own is not usable (source/app.h, KR_FONT_*). Its copy has a
# place of its own and stays when the script runs again.
STOCK_FONT = ("0004009B00014202", "0000.00000001", "cbf_ko-Hang-KR.bcfnt.lz")


def in_image(path: str) -> str:
    """where a file is in a title that GodMode9 has mounted: exefs/... as it is, everything else in the RomFS"""
    return path if path.startswith("exefs/") else "romfs/" + path


def find_nand() -> list[str]:
    """Sets NAND to the drive with a Korean HOME Menu: first the NAND the app was last started on, then the others.
    The region in SecureInfo_A is not looked at: a console that was changed to the Korean region keeps its old one there
    (GodMode9 writes the new one to SecureInfo_C, and Luma3DS lets the system read that)."""
    def look(drive: str) -> list[str]:
        return [f"if exist {drive}/title/{HOME >> 32:08x}/{HOME & 0xFFFFFFFF:08x}/content", f'\tset NAND "{drive}"', "\tgoto Found", "end"]
    L = [
        "# The NAND to copy from: the one with a Korean HOME Menu. First the one the app was last started on: when Luma3DS started",
        "# the console from an EmuNAND, the app leaves a file with the number of that EmuNAND (1 to 4). Then the others.",
        'set NAND ""',
        'set EMU ""',
        f"if exist {APP}/emunand",
        f"\tfget -o -s {APP}/emunand@0:1 EMU",
        "else",
        *["\t" + x for x in look("1:")],
        "end",
    ]
    for n in range(2, EMUNANDS + 1):    # nextemu: 4: becomes the next EmuNAND, after the last one the first again
        L += [f'if chk "$[EMU]" "{ord(str(n)):02X}"', *["\tnextemu"] * (n - 1), "end"]
    for n in range(EMUNANDS):
        L += [*(["nextemu"] if n else []), *look("4:")]
    L += [
        *look("1:"),
        'echo "The Korean HOME Menu was not found\\nin the SysNAND or an EmuNAND.\\nThis script works on the Korean\\nfirmware only.\\n \\nNothing was changed."',
        "goto Stop",
        "@Found",
    ]
    return L


def script(files: list[tuple[int, str]]) -> str:
    by_tid: dict[int, list[str]] = {}
    for tid, path in files:
        if not SAFE.fullmatch(path) or len(f"{DST}/{tid:016X}/{path}") > 250:
            raise SystemExit(f"{tid:016X} {path}: name GodMode9 cannot take as it is")
        if path not in by_tid.setdefault(tid, []):
            by_tid[tid].append(path)
    if len(by_tid) > 10:
        raise SystemExit("more than 10 titles: the last message needs a third line")
    L = [
        "# 3DS KOR Feature Unlock: copies the original files of this console that the app needs to the SD card.",
        "# Run it in GodMode9 v2.1.1 or newer: HOME button > Scripts... > kor-feature-unlock",
        "# It only reads the console's memory. It writes only to " + DST,
        "# Made by tools/make_gm9.py from data/kit.bin. Do not change it by hand.",
        "",
        'set PREVIEW_MODE "3DS KOR Feature Unlock\\n \\nCopies original files of this\\nconsole to the SD card.\\n \\nNothing in the console is changed."',
        'set ERRORMSG "Copying failed.\\nNothing in the console was changed.\\n \\nTake a photo of this screen."',
        'set SUCCESSMSG ""',
        f'set OUT "{DST}"',
        "",
        *find_nand(),
        "",
        f"allow -a {DST.rsplit('/', 1)[0]}",
        "# old copies go, except what came from a file the app saved: that file is gone by now",
        *[f"rm -o -s $[OUT]/{tid:016X}" for tid in by_tid if tid not in SD_CIA],
        "rm -o -s $[OUT]/emunand",
        "",
    ]
    for tid, paths in by_tid.items():
        if tid in SD_CIA:
            continue
        hi, lo = tid >> 32, tid & 0xFFFFFFFF
        L += [
            f"# {tid:016X}: {len(paths)} file{'s' if len(paths) > 1 else ''}",
            f"if exist $[NAND]/title/{hi:08x}/{lo:08x}/content",
            f"\tfor $[NAND]/title/{hi:08x}/{lo:08x}/content *.app",
            "\t\timgmount -o -s $[FORPATH]",
            f"\t\tif exist G:/{in_image(paths[0])}",
        ]
        L += [f"\t\t\tcp -k -n G:/{in_image(p)} $[OUT]/{tid:016X}/{p}" for p in paths]
        L += ["\t\tend", "\t\timgumount", "\tnext", "end"]
    # After the titles of the console: once GodMode9 has opened a content of a CIA, it decrypts the next image like one, too
    for tid, paths in by_tid.items():
        if tid not in SD_CIA:
            continue
        cia, c = f"{APP}/{tid:016X}.cia", SD_CIA[tid]
        L += [
            f"# {tid:016X}: from the file the app saved (it is not installed)",
            f"if exist {cia}",
            f"\timgmount {cia}",
        ]
        for p in paths:
            L += [f"\tif exist G:/{c}/{p}", f"\t\tcp -k -n G:/{c}/{p} $[OUT]/{tid:016X}/{p}", "\tend"]
        # looking at the root of the CIA turns its content crypto off again (OpenVGameDir in GodMode9's vgame.c)
        L += ["\tif exist G:/header.bin", "\tend", "\timgumount", "end"]
    tid_, c, name = STOCK_FONT
    L += [
        f"# {tid_}: the original font from the file the app saved (only when the console's own is not usable)",
        f"if exist {APP}/{tid_}.cia",
        f"\timgmount {APP}/{tid_}.cia",
        f"\tif exist G:/{c}/romfs/{name}",
        f"\t\tcp -w -n G:/{c}/romfs/{name} $[OUT]/stock/{name}",
        "\tend",
        "\tif exist G:/header.bin",
        "\tend",
        "\timgumount",
        "end",
    ]
    L += [
        "",
        'if chk $[NAND] "4:"',
        "\tfdummy $[OUT]/emunand 1",
        "end",
        "",
        'set MISSING1 ""',
        'set MISSING2 ""',
    ]
    for i, (tid, paths) in enumerate(by_tid.items()):   # the low half of the title ID, five on a line: the screen is narrow
        m = f"MISSING{1 + i // 5}"
        L += [f"if not exist $[OUT]/{tid:016X}/{paths[-1]}", f'\tset {m} "$[{m}] {tid & 0xFFFFFFFF:08X}"', "end"]
    L += [
        'if chk -u "$[MISSING1]$[MISSING2]" ""',
        '\techo "Not found in this console:\\n$[MISSING1]\\n$[MISSING2]\\n \\nThemes and badges may not need them.\\nFor NNID and Miiverse, turn them on\\nin 3DS KOR Feature Unlock: it gets\\nwhat is missing. Then run this again."',
        "else",
        '\techo "Done.\\n \\nTurn the console off. Start\\n3DS KOR Feature Unlock again."',
        "end",
        "@Stop",
        "",
    ]
    return "\n".join(L)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    files = kit_sources((ROOT / "data" / "kit.bin").read_bytes()) + extra_sources((ROOT / "source" / "console.c").read_text("utf-8"))
    text = script(files)
    if a.check:
        if not OUT.exists() or OUT.read_bytes() != text.encode("ascii"):
            print(f"{OUT.relative_to(ROOT)} is out of date: run python -I tools/make_gm9.py", file=sys.stderr)
            return 1
        print(f"{OUT.relative_to(ROOT)}: up to date")
        return 0
    OUT.parent.mkdir(exist_ok=True)
    OUT.write_bytes(text.encode("ascii"))
    print(f"{OUT.relative_to(ROOT)}: {len(files)} files, {len(text)} bytes")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
