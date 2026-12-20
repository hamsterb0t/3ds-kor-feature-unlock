"""tools/make_kit.py makes a kit from made-up files; the app's own code (host_kit) must build the same files from it."""
import json
import random
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
EXE = str(Path(sys.argv[1]).resolve())
rnd = random.Random(3)
old = {"0004003000000001": {"a/text.bin": rnd.randbytes(5000), "a/same.bin": rnd.randbytes(700)}, "0004003000000002": {"b.bin": rnd.randbytes(3000)}}
a, b = old["0004003000000001"]["a/text.bin"], old["0004003000000002"]["b.bin"]
new = [("titles/X/changed.bin", a[:1200] + "한국어 문장".encode("utf-16-le") + a[1300:4000] + b[500:2900] + b"end", "0004003000000001 0004003000000002", ["a/text.bin", "b.bin"]),
       ("titles/X/same.bin", old["0004003000000001"]["a/same.bin"], "0004003000000001", None),
       ("titles/X/ours.txt", "우리 글".encode(), "", None)]


def run(kit, files, out):
    out.mkdir()
    return subprocess.run([EXE, str(kit), str(files), str(out)], capture_output=True).returncode


with tempfile.TemporaryDirectory() as t:
    t = Path(t)
    for tid, fs in old.items():
        for p, d in fs.items():
            (t / "old" / tid / p).parent.mkdir(parents=True, exist_ok=True)
            (t / "old" / tid / p).write_bytes(d)
    outs = []
    for i, (p, d, tids, frm) in enumerate(new):
        (t / f"new{i}").write_bytes(d)
        outs.append({"group": 0, "path": p, "file": str(t / f"new{i}"), "tids": tids.split(), "pack": "none", **({"from": frm} if frm else {})})
    (t / "plan.json").write_text(json.dumps({"sources": [{"tid": x, "dir": str(t / "old" / x)} for x in old], "outputs": outs}), encoding="utf-8")
    subprocess.run([sys.executable, "-I", str(HERE.parent / "tools" / "make_kit.py"), str(t / "plan.json"), str(t / "kit.bin")], check=True, capture_output=True)
    kit = (t / "kit.bin").read_bytes()
    assert len(kit) < 1000, "the kit must hold only our own bytes"
    assert run(t / "kit.bin", t / "old", t / "out") == 0
    assert [(t / "out" / f"{i:03}").read_bytes() for i in range(len(new))] == [n[1] for n in new]
    (t / "short.bin").write_bytes(kit[:-5])                       # a damaged download
    assert run(t / "short.bin", t / "old", t / "out2") != 0
    bad = t / "old" / "0004003000000001" / "a" / "text.bin"       # a changed original
    bad.write_bytes(bytes([a[0] ^ 1]) + a[1:])
    assert run(t / "kit.bin", t / "old", t / "out3") != 0
print("test_kit: ok")
