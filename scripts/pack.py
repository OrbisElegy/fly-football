"""Combine the official-protocol entry point, policy, graph and readout."""
import argparse
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--readout", type=Path, default=SRC/"readout.inc")
    parser.add_argument("--output", type=Path, default=ROOT/"player.cpp")
    args = parser.parse_args()
    controller = (SRC/"controller.hpp").read_text(encoding="utf-8")
    controller = controller.replace('#ifdef SHUFFLED_READOUT\n#include "shuffled_readout.inc"\n#else\n#include "readout.inc"\n#endif', '#include "readout.inc"')
    # Collection is a desktop-only executable. Exclude all file I/O from the player.
    controller = re.sub(r"^#ifdef COLLECT_MOTORS\n.*?^#else\n(.*?)^#endif\n", r"\1", controller, flags=re.M|re.S)
    controller = controller.replace("#ifndef COLLECT_MOTORS\n    MotorCircuit circuit{};\n#endif", "    MotorCircuit circuit{};")
    controller = controller.replace("#pragma once\n", "")
    for name in ("field.inc", "fly.inc", "motor_circuit.inc", "readout.inc"):
        path = args.readout if name == "readout.inc" else SRC/name
        fragment = path.read_text(encoding="utf-8").replace("#pragma once\n", "")
        if name == "fly.inc":
            # Only the shared graph and electrode configuration are needed by MotorCircuit.
            start = fragment.index("#ifndef FLY_INC_")
            stop = fragment.index("// The reservoir. One instance")
            fragment = ("// FlyWire v783. Each signed edge stores the aggregated synapse count.\n"
                        + fragment[start:stop] + "\n}  // namespace fly\n#endif\n")
        controller = controller.replace(f'#include "{name}"', fragment)
    text = (SRC/"main.cpp").read_text(encoding="utf-8").replace('#include "controller.hpp"', controller)
    if "COLLECT_MOTORS" in text or '#include "' in text.replace('#include "soccer.hpp"', ''):
        raise ValueError("Unresolved training or local dependency")
    data = text.encode("utf-8")
    if len(text) > 262144 or len(data) > 1048576:
        raise ValueError("Submission exceeds official limits")
    args.output.write_bytes(data)
    print(f"{args.output}: {len(text)} characters, {len(data)} bytes")


if __name__ == "__main__":
    main()
