from pathlib import Path
from sys import argv
r=Path(__file__).resolve().parents[2]
raw=(r/argv[1]).read_text(encoding="utf8")
header=(r/"v5/scout/pin_release.hpp").read_text(encoding="utf8")
assert raw.count("struct MatchPlayer {")==raw.count("        radio.finish(f,p,")==1
raw=raw.replace("struct MatchPlayer {",header+"\nstruct MatchPlayer {\n    PinRelease release{};")
raw=raw.replace("        radio.finish(f,p,","        bool use_release=release.route(f,p);\n        radio.finish(f,p,use_release?15:")
(r/"runs/v5/scout/pin-candidate.cpp").write_text(raw,encoding="utf8")
