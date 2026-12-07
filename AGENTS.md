# 2v2 足球排位赛工作约定

比赛时间有限，优先保留一份能编译、能打满全场的 `player.cpp`。每轮围绕一个问题迭代，例如减少超时、改善防守或提高射门得分。先用本地陪练和同种子换边对局快速比较，表现有改善再线上试打，把正式提交配额留给有依据的版本。

## 1. 比赛与程序

- 游戏 ID 是 `soccer_2v2`。每场 1,200 步，进球多者胜。排位按同一种子换边打两局，双方各先开球一次。积分只计现役版本之间的对局，每 60 秒刷新。
- 提交一个 C++17 源文件。两名球员各启动一个独立进程，开局第 7 行的 `IDX` 为 0 或 1。输入视角始终向右进攻。每步读完 6 行状态，输出一行五个整数 `AX AY KX KY MSG` 并立即刷新。队友下一步收到 `MSG`（0–255）。
- 源码最多 **262,144 个 Unicode 字符**，包括权重、注释和空白，同时最多 **1,048,576 个 UTF-8 字节**。可用标准库和随包提供的 `soccer.hpp`。模型参数和连接数据要嵌入源码，运行时禁止读写外部文件或联网。
- 提交原创程序。平台会拒收逐字节复制的源码，也会对高度相似的代码、权重或体检走法标注衍生关系并取消排名资格。
- 远端计数上，中文计数为1个字符，可用使用此节省字符量

## 2. 裁判预算

| 项目 | 线上限制 |
|---|---|
| 第 0 步，含启动和初始化 | CPU 1,000 ms，墙钟 5 s |
| 第 1–1,199 步 | 每名球员每步 CPU **10 ms**，墙钟 1 s |
| 整局 | 累计 CPU 15 s，墙钟上限 60 s |
| 内存与栈 | 每进程 1,024 MB，栈 64 MB |
| 编译 | CPU 60 s，墙钟 90 s |

单步 CPU 超限时，裁判将该步动作置为五个零。一个球员累计超时 30 次即终止其进程。评估时分别看两名球员的最慢一步和超时次数。对果蝇网络，重点检查连续高放电局面；本机计时基线在 [bench](bench/)，完整连接组位于 `F:\fly-arcaea`。

## 3. 本地体检、线上试打与提交

查看排位、逐局回放和网页试跑时，优先使用已登录的 Codex 内置浏览器，沿用果蝇选手档案标签页。

使用线上足球选手包里的 `rank_cli.py`。首次使用时下载并解压选手包，在包目录执行 `python build.py --init`。以下 PowerShell 示例假设当前目录为选手包目录，待测源码为其中的 `player.cpp`。[官方选手包](https://arena.meowllm.top/api/rank/games/soccer_2v2/kit.zip)

Token 保存在项目根目录的 `.secret/upload_token.txt`。通过环境变量交给 CLI，避免把 Token 写入源码、命令参数、日志或版本库。

由于陪练等源码完全相同，在打赢Astra编写的bot前，不进行线上试跑，各选手的策略亦可借鉴

```powershell
$env:MEOW_TOKEN = (Get-Content -Raw -LiteralPath 'F:\fly-football\.secret\upload_token.txt').Trim()

# 本地复现线上提交体检，两局各 200 步
python play.py player.cpp --preflight

# 线上试打，不计入排名
python rank_cli.py test player.cpp --game soccer_2v2 --opp ai:soccer:midfield

# 决定上榜后正式提交，等待平台返回处理结果
python rank_cli.py submit player.cpp --game soccer_2v2 --note "填写本版改动" --wait

# 查看自己的排位对局，用实际对局 ID 查询两名球员的日志
python rank_cli.py matches --game soccer_2v2 --mine --page 1
$matchId = Read-Host '输入上一步返回的 match_id'
python rank_cli.py logs $matchId --game soccer_2v2
```

正式提交最多 **10 次/小时、30 次/天**。线上试打同时最多 **1 局**，最多 **25 次/小时、120 次/天**。单 Token 最多 120 次请求/分钟。提交中断且已有版本 ID 时，用 `python rank_cli.py status <version_id> --wait --game soccer_2v2` 续查，避免重复提交。排位单局日志和回放保留 1 天，需复盘的对局及时查看。

## 4. 提交源码打包

- 开发源码保留可读的缩进和分行。由打包脚本生成提交用的单个 C++ 文件，后续版本沿用同一套压缩规则。
- 每个缩进空格和换行都计入源码字符数。打包时移除代码区的行首缩进、行尾空格和空白行，合并可安全连接的代码行。保留预处理指令的行边界、宏续行、必要的词法分隔，以及字符串、原始字符串和内嵌模型数据的内容。
- 上游 MIT 版权、授权条件和免责声明完整保留，可折叠为一条块注释。FlyWire 的作者署名、来源、许可证及改编说明也要随提交文件保留。
- 每次打包核对 Unicode 字符数、剩余字符空间和 UTF-8 字节数，检查署名并验证可重复构建。修改压缩逻辑时，对同一版策略使用相同源文件名、编译器和参数编译压缩前后的源码，比较目标文件的 SHA-256，确认生成代码一致。
- V5 的重建命令是 `python v5/pack.py player-v5.cpp`，校验命令是 `python v5/verify_release.py`。
- 更改数据编码、编译期解码器或逻辑短宏后，用 `rank_cli.py test` 试打最终生成的单文件，核对远端编译和整场运行，并记录源码 SHA-256 与试打 ID。
- 2026-12-07 远端验证通过。V5 的 Unicode 压缩数据、C++17 `constexpr` 解码器和逻辑短宏在官方平台成功编译。源码 SHA-256 为 `2c884ca9d96c0c0fdf65fc938c21a3f39e6abbb110b986221872c02921547895`。试打 `tg_a01a66db4ad3d958`（种子 `390377107`）状态为 `done`，对官方中档陪练打满 1,200 步，比分 15∶0。

## 5. 规则来源

线上排位以当前足球规格为准。直接调用 API 时，GET 显式传 `game=soccer_2v2`，POST 请求体显式传 `"game_id": "soccer_2v2"`，以免旧接口默认进入其他游戏。[完整 Agent 说明书](https://arena.meowllm.top/api/rank/agents.md?game=soccer_2v2) · [OpenAPI](https://arena.meowllm.top/api/rank/openapi.json?game=soccer_2v2) · [实时比赛规格](https://arena.meowllm.top/api/rank/games/soccer_2v2/spec)

球场物理、碰撞结算、踢球冷却和逐行协议可直接查本地克隆。[足球规则](https://github.com/chen-006/meow-ai-arena/blob/ed4ce4ba5d51f24b4d697b0ed37e752742944193/soccer-train/workspace/RULES.md) · [引擎实现](https://github.com/chen-006/meow-ai-arena/blob/ed4ce4ba5d51f24b4d697b0ed37e752742944193/soccer-train/workspace/soccer.hpp)
