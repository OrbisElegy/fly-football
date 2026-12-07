"""Rebuild the V5 submission and check the official limits and embedded notices."""
import hashlib
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from kit.build import check_source_limits, load_config
from v4.pack import CREDIT, LEX
from v5.pack import build_release


if __name__ == "__main__":
    entry = ROOT / "player-v5.cpp"
    raw = entry.read_bytes()
    source = raw.decode("utf8")
    assert raw == build_release(), "Released file differs from the default build"
    check_source_limits(entry, load_config())
    comments = [m[0] for m in LEX.finditer(source) if m.group("comment") is not None]
    notice = (ROOT / "meow-ai-arena/LICENSE").read_text(encoding="utf8").strip()
    assert comments == [CREDIT, "/* " + " ".join(notice.split()) + " */"]
    print(f"{len(source):,} characters, {len(raw):,} UTF-8 bytes, {len(comments)} comments")
    print(f"SHA-256 {hashlib.sha256(raw).hexdigest()}")
