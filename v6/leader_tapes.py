"""Supplement the frozen V5 snapshot with the captured leader's current version."""
import gzip
import json
import time
from scout import OUT,ROOT,api,save

board=json.loads((OUT/"board.json").read_text(encoding="utf8"))
leader=board["entries"][0]
data=json.loads((OUT/"leader-games.json").read_text(encoding="utf8"))
selected={}
for row in data:
    if not any(s["version_id"]==leader["version_id"] for s in row["seats"]):continue
    seed=row["seed"]
    if seed not in selected and len(selected)>=4:continue
    selected.setdefault(seed,[]).append(row)
rows=[r for pair in selected.values() for r in pair]
save(OUT/"leader-current.json",rows)
for r in rows:
    path=OUT/"replays"/(r["match_id"]+".txt")
    if not path.exists():
        data=api.request("GET",r["replay_url"],raw=True,auth=False)
        path.write_bytes(gzip.decompress(data) if data.startswith(b"\x1f\x8b") else data)
        time.sleep(2.6)
