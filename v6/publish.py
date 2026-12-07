"""Submit the verified source once and save both the receipt and the active-source proof."""
import argparse
from datetime import datetime
from hashlib import sha256
import json
import sys
import time
from verify import verify
from pack import ROOT,DEFAULT,RELEASE_HEAD,RELEASE_ADAPTIVE
sys.path.insert(0,str(ROOT/"kit"))
import rank_cli as api

OUT=ROOT/"runs/v6"
BOT="b_9c496a24e61c"
PREVIOUS="v_ec45f966c4b6"
PROFILE=f"/api/rank/bots/{BOT}?game=soccer_2v2"

def save(path,data):
    temp=path.with_suffix(".tmp")
    temp.write_text(json.dumps(data,ensure_ascii=False,indent=1),encoding="utf8")
    temp.replace(path)

def publish(note):
    entry=ROOT/"player-v6.cpp"
    info=verify(entry,DEFAULT,RELEASE_HEAD,adaptive=RELEASE_ADAPTIVE)
    receipt=OUT/"submission.json"
    text=entry.read_bytes().decode("utf8")
    profile=api.request("GET",PROFILE)
    assert profile["is_mine"]
    if receipt.exists():
        submitted=json.loads(receipt.read_text(encoding="utf8"))
        assert submitted["sha256"]==info["sha256"]
        version=submitted["version_id"]
    elif profile.get("source")==text:
        version=profile["active_version_id"]
        save(receipt,dict(version_id=version,sha256=info["sha256"],recovered=True))
    else:
        assert profile["active_version_id"]==PREVIOUS,profile["active_version_id"]
        submitted=api.request("POST","/api/rank/submissions",
                              dict(game_id="soccer_2v2",lang="cpp17",source=text,note=note,force=False))
        version=submitted["version_id"]
        save(receipt,dict(**submitted,sha256=info["sha256"]))
    print("Official version",version,flush=True)
    while True:
        status=api.request("GET",f"/api/rank/submissions/{version}?wait=25")
        save(OUT/"submission-status.json",status)
        if status["state"] not in api.RUNNING:break
    assert status["state"]=="active",status["state"]
    assert status["source_sha256"]==info["sha256"] and status["source_bytes"]==info["bytes"]
    for _ in range(20):
        profile=api.request("GET",PROFILE)
        if profile["active_version_id"]==version:break
        time.sleep(3)
    source=profile.pop("source")
    assert profile["active_version_id"]==version and source==text
    info.update(version_id=version,version_no=status.get("version_no"),state=status["state"],
                observed_at=datetime.now().astimezone().isoformat(timespec="seconds"),
                active_source_sha256=sha256(source.encode()).hexdigest())
    save(OUT/"active-profile.json",profile)
    save(OUT/"published.json",info)
    print(json.dumps(info,ensure_ascii=False),flush=True)

if __name__=="__main__":
    p=argparse.ArgumentParser();p.add_argument("note")
    publish(p.parse_args().note)
