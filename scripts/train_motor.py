"""Fit the movement readout using GPU imitation of the tactical teacher."""
import argparse
import base64
import json
from pathlib import Path
import struct

import numpy as np
import torch
from torch import nn


def dataset(path, device):
    with path.open("rb") as fh:
        width, = struct.unpack("<i", fh.read(4))
        if not 1 <= width <= 512:
            raise ValueError(f"Invalid network width in {path}")
        rows = np.fromfile(fh, dtype="<f4").reshape(-1, width + 2)
    if not len(rows) or not np.isfinite(rows).all():
        raise ValueError(f"Invalid activity in {path}")
    all_rows = torch.from_numpy(rows).to(device)
    return all_rows[:, :-2], all_rows[:, -2:]


def export(model, mean, inv_sd, path):
    arrays = [mean, inv_sd, model[0].weight, model[0].bias, model[2].weight, model[2].bias]
    blob = np.concatenate([v.detach().cpu().numpy().ravel() for v in arrays]).astype("<f4")
    encoded = base64.b64encode(blob.tobytes()).decode()
    literal = "\n".join(f'"{encoded[i:i+100]}"' for i in range(0, len(encoded), 100))
    path.write_text(f"""// GPU-trained movement readout, packed IEEE 754 binary32.
#include <cmath>
#include <cstdint>
#include <cstring>
namespace motor_weights {{
constexpr int width = {mean.numel()}, hidden = {model[0].out_features};
static_assert(width == MotorCircuit::WIDTH && sizeof(float) == 4);
constexpr char encoded[] =
{literal};
inline const std::array<float,{blob.size}>& weights() {{
    static const auto values = [] {{
        std::array<float,{blob.size}> out{{}};
        unsigned buffer = 0, bits = 0, byte_index = 0;
        std::uint32_t word = 0;
        for (char c : encoded) {{
            if (c == '=' || !c) break;
            unsigned val = c >= 'a' && c <= 'z' ? c-'a'+26 : c >= 'A' && c <= 'Z' ? c-'A' :
                           c >= '0' && c <= '9' ? c-'0'+52 : c == '+' ? 62 : 63;
            buffer = (buffer << 6) | val;
            bits += 6;
            if (bits < 8) continue;
            bits -= 8;
            word |= std::uint32_t((buffer >> bits) & 255) << (8*(byte_index % 4));
            if ((++byte_index % 4) == 0) {{
                std::memcpy(&out[byte_index/4-1], &word, 4);
                word = 0;
            }}
        }}
        return out;
    }}();
    return values;
}}
}}

inline std::array<int,2> motor_readout(const std::array<float,MotorCircuit::WIDTH>& features, bool mean_activity) {{
    using namespace motor_weights;
    const float* w = weights().data();
    std::array<float,width> x{{}};
    if (!mean_activity)
        for (int i=0; i<width; ++i) x[i] = (features[i]-w[i]) * w[width+i];
    const float* matrix = w+2*width;
    const float* bias = matrix+hidden*width;
    const float* head = bias+hidden;
    std::array<float,2> prediction{{head[2*hidden], head[2*hidden+1]}};
    for (int j=0; j<hidden; ++j) {{
        float h = bias[j];
        for (int i=0; i<width; ++i) h += x[i]*matrix[j*width+i];
        h = std::max(0.0f,h);
        prediction[0] += h*head[j];
        prediction[1] += h*head[hidden+j];
    }}
    return {{int(std::lround(40.0f * std::clamp(prediction[0], -1.0f, 1.0f))),
            int(std::lround(40.0f * std::clamp(prediction[1], -1.0f, 1.0f)))}};
}}
""", encoding="ascii", newline="\n")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--train", type=Path, nargs="+", required=True)
    ap.add_argument("--validation", type=Path, nargs="+", required=True)
    ap.add_argument("--output", type=Path, required=True)
    ap.add_argument("--metrics", type=Path, required=True)
    ap.add_argument("--epochs", type=int, default=60)
    ap.add_argument("--hidden", type=int, default=96)
    args = ap.parse_args()
    torch.manual_seed(8903)
    device = torch.device("cuda")
    print("GPU", torch.cuda.get_device_name(device), flush=True)
    def combine(files):
        pieces = [dataset(p, device) for p in files]
        return (torch.cat([p[0] for p in pieces]), torch.cat([p[1] for p in pieces]))
    x, y = combine(args.train)
    val_x, val_y = combine(args.validation)
    mean = x.mean(0)
    inv = x.std(0).clamp_min(0.0001).reciprocal()
    x, val_x = (x-mean)*inv, (val_x-mean)*inv
    model = nn.Sequential(nn.Linear(x.shape[1], args.hidden), nn.ReLU(), nn.Linear(args.hidden, 2)).to(device)
    opt = torch.optim.AdamW(model.parameters(), lr=0.002, weight_decay=0.0001)
    sched = torch.optim.lr_scheduler.CosineAnnealingLR(opt, T_max=args.epochs, eta_min=0.00015)
    best = float("inf")
    for epoch in range(args.epochs):
        for idx in torch.randperm(len(x), device=device).split(2048):
            opt.zero_grad(set_to_none=True)
            loss = (model(x[idx]) - y[idx]).square().mean()
            loss.backward()
            opt.step()
        sched.step()
        with torch.no_grad():
            errors = (model(val_x) - val_y) * 40
            rmse = errors.square().mean().sqrt().item()
            if rmse < best:
                best = rmse
                best_state = {k: v.detach().clone() for k,v in model.state_dict().items()}
                best_epoch = epoch+1
                mae = errors.abs().mean().item()
        if epoch in (0, args.epochs-1) or (epoch+1) % 15 == 0:
            print(f"epoch {epoch+1} validation component RMSE {rmse:.4f}", flush=True)
    model.load_state_dict(best_state)
    export(model, mean, inv, args.output)
    info = dict(gpu=torch.cuda.get_device_name(device), torch=torch.__version__, train_rows=len(x),
                validation_rows=len(val_x), width=x.shape[1], hidden=args.hidden, epochs=args.epochs,
                best_epoch=best_epoch, validation_rmse=best, validation_mae=mae, seed=8903)
    args.metrics.write_text(json.dumps(info, indent=2)+"\n", encoding="utf-8")
    print(json.dumps(info), flush=True)


if __name__ == "__main__":
    main()
