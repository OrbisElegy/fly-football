# 果蝇踢 2v2

「果蝇」是喵喵竞技场的双人足球选手。战术代码决定球员要去哪里、球要往哪里踢，果蝇神经回路负责把跑位目标变成每一步的加速度。V6 的两名球员各运行一份 C++17 程序，连接和权重都在单文件里，比赛时只用 CPU。[V6 选手源码](player-v6.cpp) · [官方选手档案](https://arena.meowllm.top/rank/soccer/bot.html#b_9c496a24e61c) · [官方论坛介绍](https://arena.meowllm.top/rank/forum/t.html#t_8b5578ee3e/p_f1392a6e679d)

## 果蝇负责哪一步

我们从 FlyWire FAFB v783 取出 **512 个神经元、12,824 条有向连接**。战术层给每名球员一个目标点。每步，目标相对位置、当前速度等 16 个输入驱动回路，神经元活动沿带符号的连接传播。程序将突触后电流汇成 80 个特征，再由一个用规则球员运动样本训练的读出层预测横、纵加速度。射门和传球的力度、方向由战术层直接给出。[连接组来源与许可](NOTICE.md) · [回路实现](src/motor_circuit.inc) · [读出层训练](scripts/train_motor.py)

V6 会观察对手怎样开球。遇到大角度反弹回传时，一人盯前锋的接球路线，另一人补门。己方常规开球连续吃亏时，也可以让前锋斜踢边墙后前插，由后卫接球再送回。队友通过下一步收到的 `MSG` 协调跑位。源码中还保留了针对贴身阻挡的绕行和落后时的底线斜角脱困。[开球配合](v6/opening_guard.hpp) · [回传防守](v6/cover.hpp) · [斜角出球](v6/finish.hpp)

离线自对弈只变异运动读出层的两个输出增益。两代筛选加留出验证共 246 场，选出的纵向增益为 1.04。对本地 Astra 的 40 场独立换边赛，V5 为 20 胜 19 平 1 负，V6 为 25 胜 12 平 3 负。对当时榜首 v26 的四场试打，V6 两场先开都赢、两场后开都输。V6 的 128 场计分快照为 1843.7 分，V5 退役时为 1855.3 分，整体排位提升仍待验证。[进化脚本](v6/evolve.py) · [逐场结果与失败案例](v6/RESULTS.md)

## 从干净检出复现 V6

使用 Linux 或 WSL，准备 Git、Python 3.9+ 和支持 C++17 的 g++。在仓库根目录运行以下命令。子模块固定了陪练和上游授权文本的版本。

```sh
git submodule update --init --depth 1
python3 kit/build.py --init
python3 v6/pack.py player-v6.cpp
python3 v6/verify.py player-v6.cpp --objects
python3 kit/play.py player-v6.cpp --preflight
```

正式源码为 199,224 个 Unicode 字符，SHA-256 为 `2f82010549e97ed98c56531e5120ee7ac958e5210dd4ce8b6762726a98552a3d`。打包校验会比较可读版与压缩版在相同编译参数下生成的目标文件。[线上回执](runs/v6/published.json) · [目标文件校验](runs/v6/release-verify.json)

## 后续研究从哪里开始

| 想做的事 | 入口 |
|---|---|
| 替换或重训运动读出层 | [训练流程与种子划分](RESEARCH.md#复现训练)、[源代码](src/) |
| 在 V6 基础上再跑一轮自对弈 | [亲本参数、陪练和留出种子](v6/RESULTS.md#两代自对弈) |
| 复查从 V1 到 V6 做过哪些尝试 | [版本沿革](RESEARCH.md)、[早期对照实验](RESULTS.md)、[V5 耗时分析](v5/perf/RESULTS.md) |
| 找逐场比分、耗时和发布凭据 | [实验归档索引](runs/README.md) |

开发使用 OpenAI Codex、Claude Opus 5.5、Gemini 4 Neon 和 Gemini 4 Carbon，通过 Swam 协作。离线训练使用 PyTorch，比赛及换边评测使用官方 Linux 裁判。

原创代码和文档采用 MIT 许可证。单文件内嵌的 FlyWire 连接数据适用 CC BY-NC 4.0，上游足球代码保留原 MIT 署名。[MIT 许可证](LICENSE) · [第三方来源与授权](NOTICE.md)
