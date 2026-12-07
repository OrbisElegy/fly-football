"""Check reproducibility, notices and both limits using the kit's source reader."""
import hashlib
import importlib.util
from pathlib import Path
import subprocess
import sys
import tempfile

from pack import CREDIT,LEX,ROOT


def main():
    src=ROOT/"player-v4.cpp"
    raw=src.read_bytes();s=raw.decode("utf8")
    comments=[m[0] for m in LEX.finditer(s) if m.group("comment") is not None]
    assert comments==[CREDIT]
    assert (ROOT/"meow-ai-arena/LICENSE").read_text(encoding="utf8").strip() in s
    kit=ROOT/"kit/build.py"
    spec=importlib.util.spec_from_file_location("kit_build",kit)
    mod=importlib.util.module_from_spec(spec);spec.loader.exec_module(mod)
    assert len(s)<=262144 and len(raw)<=1048576
    with tempfile.TemporaryDirectory() as td:
        copy=Path(td)/"release.cpp"
        subprocess.run([sys.executable,ROOT/"v4/pack.py",copy],check=True,stdout=subprocess.DEVNULL)
        assert copy.read_bytes()==raw
        # Put the last Chinese codepoint in a comment and test both sides of the actual limit.
        cfg={"limits":{"max_source_chars":262144,"max_source_bytes":1048576}}
        filler=b"//"+b" "*(262144-3)
        copy.write_bytes(filler+"蝇".encode())
        mod.check_source_limits(copy,cfg)
        copy.write_bytes(copy.read_bytes()+b" ")
        try:
            mod.check_source_limits(copy,cfg)
        except SystemExit:
            pass
        else:
            raise AssertionError("kit accepted an oversized comment")
    print("characters",len(s),"bytes",len(raw),"comments",len(comments),
          "sha256",hashlib.sha256(raw).hexdigest())


if __name__=="__main__":main()
