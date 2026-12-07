"""Extract the MIT-licensed hand-coded release planner for component experiments."""
from pathlib import Path

root=Path(__file__).resolve().parents[1]
repo=root/"meow-ai-arena"
source=(repo/"soccer-train/control/gpt-6.2-astra/player.cpp").read_text(encoding="utf-8")
text=source[source.index("namespace pitch {"):source.index("struct Contest {")]
text=text.replace("namespace pitch {","namespace pass_search {",1)
# The original opponent adaptation and off-ball movement are outside this component.
text=text[:text.index("constexpr int MODELS=")]+text[text.index("int preferredHome"):]
text=text[:text.index("struct Opening {")]+text[text.index("Kick vector_kick(V d,int power) {"):]
text+=source[source.index("Kick capped(int x,int y) {"):source.index("Contest contest(")]
license=(repo/"LICENSE").read_text(encoding="utf-8").strip()
out=root/"v2/pass_search.inc"
out.write_text("/* Hand-coded ball-release component from meow-ai-arena,\n"
               "soccer-train/control/gpt-6.2-astra/player.cpp.\n"+license+"\n*/\n"+
               text+"\n} // namespace pass_search\n",encoding="utf-8",newline="\n")
