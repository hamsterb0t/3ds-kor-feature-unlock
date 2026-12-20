"""Make data/kit.bin: how the app builds every file it puts on the SD Card.

  python -I tools/make_kit.py <plan.json> data/kit.bin

The kit holds no files of Nintendo. For each file it has a list of steps: "copy these bytes of a file that is already in
the console" and "insert these bytes of ours" (the Korean text, code changes). The app reads the original files of the
console, checks their SHA-256, follows the steps and checks the SHA-256 of the result.

plan.json (made by the maintainer, from files of their own console):
  {"sources": [{"tid": "...", "dir": "<RomFS folder>"}, ...],            searched for bytes to copy
   (a title can have more folders; "prefix": "exefs/" for one with files of its ExeFS, such as the banner)
   "outputs": [{"group": 0, "path": "titles/<TID>/...", "file": "<finished file>", "tids": ["<where it comes from>"],
                "pack": "none|lz|store"}, ...]}
pack: the finished file is an LZ11 stream; the steps make the unpacked bytes, the app packs them again.
group: the features the file belongs to, 1 themes, 2 badges, 4 NNID and Miiverse. In the HOME Menu's folder a file is used when one
of its features is on; with 8 it is used only when exactly these features are on (the HOME Menu's code.ips). 16 = our part of the
Miiverse code.ips, which the app joins with the one of Nimbus.

Format (little endian): "KFU1", u16 sources, u16 outputs;
  source: u64 title, u8 unpack, u8 path length, path, u32 size, sha256 (both of the file as it is in the console)
  output: u8 group, u8 pack, u8 path length, path, u32 size, sha256 (finished file), u32 unpacked size, u32 step bytes, steps
  step:   varint n: n even = insert n/2 bytes that follow; n odd = copy n/2 bytes: varint source, varint offset
"""
import hashlib, json, struct, sys
from pathlib import Path

MIN = 8  # shorter matches are not worth a step


def lz11(d):
    n, p = int.from_bytes(d[1:4], "little"), 4
    if not n:
        n, p = int.from_bytes(d[4:8], "little"), 8
    o = bytearray()
    while len(o) < n:
        f = d[p]; p += 1
        for i in range(8):
            if len(o) >= n:
                break
            if not f & 0x80 >> i:
                o.append(d[p]); p += 1
                continue
            b, t = d[p], d[p] >> 4
            if t == 0:
                ln, disp, p = ((b & 15) << 4 | d[p + 1] >> 4) + 0x11, (d[p + 1] & 15) << 8 | d[p + 2], p + 3
            elif t == 1:
                ln, disp, p = ((b & 15) << 12 | d[p + 1] << 4 | d[p + 2] >> 4) + 0x111, (d[p + 2] & 15) << 8 | d[p + 3], p + 4
            else:
                ln, disp, p = t + 1, (b & 15) << 8 | d[p + 1], p + 2
            for _ in range(ln):
                o.append(o[-disp - 1])
    return bytes(o)


def varint(n):
    out = bytearray()
    while n > 127:
        out.append(n & 127 | 128); n >>= 7
    return bytes(out + bytes([n]))


def steps(new, srcs):
    """srcs: [(source number, bytes)] -> (steps, inserted bytes)"""
    for no, s in srcs:
        if s == new:
            return varint(len(new) << 1 | 1) + varint(no) + varint(0), b""
    index = {}
    for k, (_, s) in enumerate(srcs):
        for i in range(len(s) - MIN + 1):
            index.setdefault(s[i:i + MIN], []).append((k, i))
    out, lit, ours, p = bytearray(), bytearray(), bytearray(), 0

    def flush():
        if lit:
            out.extend(varint(len(lit) << 1) + lit)
            ours.extend(lit)
            lit.clear()
    prev = None
    while p < len(new):
        best = (0, 0, 0)
        cands = index.get(new[p:p + MIN], ())[:64]
        if prev:
            cands = [prev, *cands]
        for k, i in cands:
            s, n = srcs[k][1], 0
            while p + n < len(new) and i + n < len(s) and new[p + n] == s[i + n]:
                n += 1
            if n > best[0]:
                best = (n, k, i)
        n, k, i = best
        if n >= MIN:
            flush()
            out.extend(varint(n << 1 | 1) + varint(srcs[k][0]) + varint(i))
            p += n
            prev = (k, i + n)
        else:
            lit.append(new[p]); p += 1
            prev = (prev[0], prev[1] + 1) if prev else None
    flush()
    return bytes(out), bytes(ours)


def apply(st, srcs, size):
    out, p = bytearray(), 0

    def vi():
        nonlocal p
        v = s = 0
        while True:
            b = st[p]; p += 1
            v |= (b & 127) << s; s += 7
            if b < 128:
                return v
    while p < len(st):
        n = vi()
        if n & 1:
            no, at = vi(), vi()
            assert at + (n >> 1) <= len(srcs[no])
            out += srcs[no][at:at + (n >> 1)]
        else:
            out += st[p:p + (n >> 1)]; p += n >> 1
    assert len(out) == size
    return bytes(out)


def main():
    plan = json.loads(Path(sys.argv[1]).read_text(encoding="utf-8"))
    files = {}                                                  # tid -> [(path, raw)]
    for s in plan["sources"]:
        base = Path(s["dir"])
        files.setdefault(s["tid"], []).extend((s.get("prefix", "") + f.relative_to(base).as_posix(), f.read_bytes()) for f in sorted(base.rglob("*")) if f.is_file())
    used, raw_of, outs, report = {}, [], [], []
    for o in plan["outputs"]:
        fin = Path(o["file"]).read_bytes()
        new = lz11(fin) if o["pack"] != "none" else fin
        pool = []
        for tid in o["tids"]:
            for path, raw in files[tid]:
                if o.get("from") and path not in o["from"]:
                    continue
                lz = raw[:1] == b"\x11" and (path.endswith(".lz") or "_LZ" in path) and o["pack"] != "none"
                pool.append((tid, path, lz, raw, lz11(raw) if lz else raw))
        if not o.get("from"):                                   # whole-file copies first: no search needed
            same = [x for x in pool if x[4] == new]
            pool = same[:1]
            if new and not same and o["tids"]:
                raise SystemExit(f"{o['path']}: not a copy of a console file; give \"from\"")
        srcs = []
        for tid, path, lz, raw, data in pool:
            key = (tid, path, lz)
            if key not in used:
                used[key] = len(raw_of); raw_of.append((key, raw, data))
            srcs.append((used[key], data))
        st, ours = steps(new, srcs)
        assert apply(st, {n: d for n, d in srcs}, len(new)) == new
        outs.append((o, fin, new, st))
        report.append((len(ours), o["path"], ours))
    # sources that no step uses stay out
    blob = bytearray(b"KFU1" + struct.pack("<2H", len(raw_of), len(outs)))
    for (tid, path, lz), raw, _ in raw_of:
        p = path.encode()
        blob += struct.pack("<Q2B", int(tid, 16), lz, len(p)) + p + struct.pack("<I", len(raw)) + hashlib.sha256(raw).digest()
    for o, fin, new, st in outs:
        p = o["path"].encode()
        blob += struct.pack("<3B", o["group"], {"none": 0, "lz": 1, "store": 2}[o["pack"]], len(p)) + p
        blob += struct.pack("<I", len(fin)) + hashlib.sha256(fin).digest() + struct.pack("<2I", len(new), len(st)) + st
    Path(sys.argv[2]).write_bytes(blob)
    print(f"{len(raw_of)} sources, {len(outs)} files, {len(blob)} bytes")
    for n, path, ours in sorted(report, reverse=True)[:14]:
        if n:
            print(f"  {n:6} of ours  {path}")
    if len(sys.argv) > 3:                                       # everything the kit inserts, to look it through
        Path(sys.argv[3]).write_bytes(b"".join(b"\n== " + p.encode() + b"\n" + o for n, p, o in report if n))


if __name__ == "__main__":
    main()
