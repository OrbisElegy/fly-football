"""Inspect concrete examples of KEEPER_SCREEN, CHASER_SCREEN, and CARRIER_BLOCKED across top bots."""
import json
from pathlib import Path
from block_analyze import SCOUT, ROOT
from block_inspect import print_window


def main():
    index = {r["id"]: r for r in json.loads((SCOUT / "index.json").read_text(encoding="utf8"))}

    # 1. Leader m_d975 t=82..103 (CHASER_SCREEN -> goal@102)
    r = index["m_d975dbf19573f830"]
    print_window(ROOT / r["path"], r["seat"], 82, 103, step=2, title="Leader m_d975 t=82..103 (goal@102)")

    # 2. 727 m_d361 t=185..215 & t=145..178 (CHASER_SCREEN -> goals!)
    r = index["m_d361644e5add8857"]
    print_window(ROOT / r["path"], r["seat"], 145, 178, step=3, title="727 m_d361 t=145..178 (goal@178)")
    print_window(ROOT / r["path"], r["seat"], 185, 220, step=3, title="727 m_d361 t=185..220 (goal@239)")

    # 3. Arietids m_df64 t=122..160 (CHASER_SCREEN -> goal@160)
    r = index["m_df64fc4e63654754"]
    print_window(ROOT / r["path"], r["seat"], 122, 160, step=3, title="Arietids m_df64 t=122..160 (goal@160)")

    # 4. Weak m_56ff t=514..541 (KEEPER_SCREEN -> goal@540) and t=1025..1052 (goal@1051)
    r = index["m_56ff90915f2ea5b0"]
    print_window(ROOT / r["path"], r["seat"], 514, 541, step=3, title="Weak m_56ff t=514..541 (goal@540)")
    print_window(ROOT / r["path"], r["seat"], 1025, 1052, step=3, title="Weak m_56ff t=1025..1052 (goal@1051)")

    # 5. laile m_e113 t=350..410 (CARRIER_BLOCKED 840 ticks!)
    r = index["m_e11335ff4575b11d"]
    print_window(ROOT / r["path"], r["seat"], 350, 410, step=6, title="laile m_e113 t=350..410 (CARRIER_BLOCKED)")

    # 6. 豆包 m_df73 t=385..445 (CARRIER_BLOCKED 793 ticks!)
    r = index["m_df73c8c44e429189"]
    print_window(ROOT / r["path"], r["seat"], 385, 445, step=6, title="Doubao m_df73 t=385..445 (CARRIER_BLOCKED)")


if __name__ == "__main__":
    main()
