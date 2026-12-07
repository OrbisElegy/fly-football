# 版本沿革与训练复现

逐字节复盘 V5 时请选择相应文件。排位平台当时实际运行的 [V5 回读源码](runs/v6/scout/active-v5.cpp) 的 SHA-256 以 `5199198bc56b` 开头。此后采用新的压缩脚本，根目录 [player-v5.cpp](player-v5.cpp) 的哈希以 `2c884ca9d96c` 开头。开球分支实验使用的 [V5 开发快照](runs/v5/guarded.cpp) 以 `553cb9aee3d8` 开头。V6 的根目录单文件已经与线上出战源码逐字节对齐。

当前正式出战的是 [player-v6.cpp](player-v6.cpp)。V6 用两代自对弈校准果蝇运动输出，识别对方的开球方式，加入绕挡、回传盯人及斜角脱困。对当时榜首 v26 的四场官方换边试打为 **2 胜 2 负**，V5 在同条件下为 1 胜 3 负。运行 `python v6/pack.py player-v6.cpp` 重建压缩单文件，Linux 下运行 `python v6/verify.py player-v6.cpp --objects` 核验署名、字符数和编译结果。[V6 自对弈、逐场比分及提交回执](v6/RESULTS.md)

[player-v5.cpp](player-v5.cpp) 缩短了果蝇网络和出球规划的单步耗时，增加了沿边线破夹、移动夹球拦截、开球回传补位和终场扳平打法。本地 672 场对局为 **654 胜 15 平 3 负**，另与训练版 Astra 对打 64 场为 **32 胜 29 平 3 负**，均无故障。运行 `python v5/pack.py player-v5.cpp` 可重建源码，用 `python v5/verify_release.py` 核验字符数和署名。[V5 排位复盘和验证](v5/RESULTS.md)

上一版 [player-v4.cpp](player-v4.cpp) 针对沿墙夹球、慢速斜开及边线回传增加了拦截和开球选择。官方平台四名玩家、八场换边试打为 **5 胜 2 平 1 负**；V3 在相同条件下为 0 胜 1 平 7 负。运行 `python v4/pack.py player-v4.cpp` 可重建源码，再用 `python v4/verify_release.py` 核验字符数和署名。[V4 真实对手试打与本地验收](v4/RESULTS.md) · [线上逐对手战绩](runs/v4/opponents.md)

上一版为 [player-v3.cpp](player-v3.cpp)。三版在官方 Linux 裁判下对全部 21 个本地对手取得正战绩，1,472 场合计 **1,380 胜、83 平、9 负**。它根据开球观察、比分与逼抢情况选择开放进攻、双人护球或两侧边线推进，四种打法都由同一套 FlyWire 回路驱动移动。[逐队战绩与对照](RESULTS.md#三版本地全名单验收)

用 `python v3/pack_final.py player-v3.cpp --model v3/final_values.inc` 可以重建三版单文件。源码有 206,401 个 Unicode 字符，官方选手包两项本地体检均通过。[体检记录](runs/v3/preflight.txt)

平台上的首版保存在 [player.cpp](player.cpp)，上一版本地候选为 [player-v2.cpp](player-v2.cpp)。二版在对手允许控球时沿边线和底线推进，最后 8 步短传或射门。对手持续逼抢或打断推进时，球员切回首版的开放进攻。

官方 Linux 裁判的两批封存验证共打 64 组换边。与公开训练终版 Astra 按两场赛点比较，二版取得 **62 组胜、1 组平、1 组负**。单场为 62 胜 65 平 1 负。后开 64 场全部战平。更多对手及逐场记录见 [实验结果](RESULTS.md#二版换边验证)。

复现二版单文件可运行 `python v2/pack_perimeter.py player-v2.cpp --pressure 1`。验收使用的 SHA-256 为 `fb73eb8b3a737c948b80a76de764f27ded1d13d06668677f7e0783fd86cd5de9`。

`player.cpp` 是可直接交给 `soccer_2v2` 裁判的 C++17 单文件。两名球员各运行一份程序。战术层选择拦截点、球门覆盖位置和出球方向。每一帧，目标的相对位置与球员速度进入果蝇连接组回路，训练得到的运动读出从回路活动预测横、纵加速度。比赛时使用 CPU，所有连接和权重已嵌入源码。

## 本地开赛

在项目根目录运行，确保 `g++` 在 PATH 中。下面的例子运行历史首版，V6 的完整重建入口见[仓库首页](README.md)。

```sh
python kit/build.py --init
python kit/build.py player.cpp
python kit/play.py player.cpp --preflight
python kit/play.py player.cpp --opp sparring --seed 27100 --games 2
```

赛果和对照见 [实验结果](RESULTS.md)。原始比赛规则、场地物理和回放查看器在 [官方选手包目录](kit/)。

## 复现训练

从项目根目录运行以下命令。采样和编码需要 C++17、Python 3。训练还需要 NumPy、PyTorch 和 CUDA。两个训练任务彼此独立，可分到两台机器上执行。以下 glob 使用 Bash 展开。

```sh
python scripts/experiment.py collect
python scripts/experiment.py encode-real
python scripts/experiment.py encode-shuffled
python scripts/train_motor.py --train runs/train-*-real.bin --validation runs/val-*-real.bin --output src/readout.inc --metrics runs/real.json
python scripts/train_motor.py --train runs/train-*-shuffled.bin --validation runs/val-*-shuffled.bin --output src/shuffled_readout.inc --metrics runs/shuffled.json
python scripts/pack.py
python scripts/experiment.py benchmark
python scripts/experiment.py official
```

两套拓扑使用相同的教师对局、运动标签、网络宽度和训练配置。按比赛种子划分数据，每种子对三档陪练分别换边。训练用 100–111，按运动误差挑选权重用 5100–5102，对局评测另用 27100–27111。评测也会运行规则教师和固定神经活动的选手。固定活动对照保留原有战术、出球和读出权重，将读出收到的每个通道设为该通道的训练均值。
