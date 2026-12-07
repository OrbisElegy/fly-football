"""Measure per-decision integration on the existing FlyWire runtimes, outside the arena."""
import ctypes
import json
import subprocess
import sys
from pathlib import Path
from time import perf_counter

import numpy as np

root = Path(sys.argv[1]).resolve()
sys.path[:0] = [str(root), str(root / "output/realtime/flywire-perf")]
from flyarcaea.brain import load_brain
from flyarcaea.neural_runtime.runtime import NeuralRuntime
from benchmark import QuietNativeRuntime

brain = load_brain(root / "data/flywire")
kit = Path(__file__).resolve().parents[1] / "meow-ai-arena/soccer-train"
replay = next((kit / "replays").glob("astra_vs_neon_s17_*.txt"))
states = [list(map(int, line.split()[1:])) for line in replay.read_text().splitlines()
          if line.startswith("S ")]
states = [s for s in states if s[0] < 1200]
assert [s[0] for s in states] == list(range(1200))
cycles_per_ms = int(subprocess.check_output([str(kit / "workspace/arena.exe"), "calib"]))
query = ctypes.WinDLL("kernel32", use_last_error=True).QueryProcessCycleTime
query.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_ulonglong)]
query.restype = ctypes.c_int
counter = ctypes.c_ulonglong()

def cycles():
    if not query(-1, ctypes.byref(counter)):
        raise ctypes.WinError(ctypes.get_last_error())
    return counter.value

results = []
for runtime_type in (NeuralRuntime, QuietNativeRuntime):
    for steps in (50, 100, 200):
        runtime = runtime_type(brain)
        samples = []
        cpu = []
        for state in states:
            turn = state[0]
            start = perf_counter()
            begin = cycles()
            bx, by, vx, vy, x, y, _, _, cd, mate_x = state[3:13]
            channels = (bx > x, bx < x, by > y, by < y, vx >= 0, vy >= 0, cd == 0, mate_x > x)
            for channel, active in enumerate(channels):
                if active:
                    runtime.cue(turn * steps / 10, channel)
            runtime.advance_to(((turn + 1) * steps - 1) / 10)
            runtime.readout()
            elapsed = (cycles() - begin) / cycles_per_ms
            if turn > 0:
                cpu.append(elapsed)
                samples.append(1000 * (perf_counter() - start))
        results.append(dict(runtime=runtime_type.__name__, steps=steps, samples=len(samples),
                            cpu_mean_ms=float(np.mean(cpu)), cpu_p99_ms=float(np.percentile(cpu, 99)),
                            cpu_max_ms=max(cpu), cpu_over_10ms=sum(x > 10 for x in cpu),
                            wall_p50_ms=float(np.median(samples)),
                            wall_p99_ms=float(np.percentile(samples, 99)),
                            wall_max_ms=max(samples), total_spikes=runtime.total_spikes))
print(json.dumps(dict(neurons=brain.n_neurons, edges=brain.n_edges, replay=replay.name,
                      cycles_per_ms=cycles_per_ms, measurements=results), indent=2))
