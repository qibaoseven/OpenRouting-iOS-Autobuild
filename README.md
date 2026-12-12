# OpenRouting iOS Autobuild

把 [FreeRouting](https://freerouting.org)（C++/Qt 的 PCB 自动布线器，GPL-3.0）的源码放进仓库，
用 GitHub Actions 编译，并把编译产物、布线日志推到 `builds/*` 分支，方便直接取用。

上游源码：`freeRouting-2.0.2.tar.gz`（官网只发压缩包，没有公开 Git 仓库）。
本仓库的 `upstream/` 就是该压缩包的内容，只额外加了一处改动（见下）。

## 目录

| 路径 | 说明 |
| --- | --- |
| `upstream/` | FreeRouting 2.0.2 源码（qmake 工程） |
| `testdata/tutorial_board.dsn` | KiCad 教程板的 Specctra DSN，用来自动测试 autoroute |
| `.github/workflows/build.yml` | 编译流程，产物推到 `builds/linux`、`builds/macos`、`builds/qt6` |

## 相对上游的改动：headless 进度上报

原来的 `--autoroute` 只在 stderr 打 `autoroute start` / `autoroute done` / `incompletes N`，
每轮 pass 的进度只写进 GUI 状态栏，命令行拿不到。现在新增：

- `upstream/src/autoroute2/progress.{h,cpp}`：独立的 NDJSON 上报模块，默认关闭，开启后每行一个 JSON，写完立刻 flush。
- `upstream/src/autoroute2/engine.cpp`：在 fanout、每轮 pass、postroute 优化器、会话结束处埋点。
- `upstream/src/main.cpp`：新增 `--progress` 开关，并在写出 ses 后上报 `ses_written`。

用法：

```bash
QT_QPA_PLATFORM=offscreen ./bin/freeRouting --progress --autoroute board.dsn > progress.ndjson
```

输出示例（每行一个事件）：

```json
{"event":"start","stage":"session","pass":1,"total":null,"unrouted":0,"percent":null,"elapsed_seconds":0.001}
{"event":"stage_start","stage":"routing","pass":1,"total":42,"unrouted":42,"percent":0.0,"elapsed_seconds":0.412}
{"event":"net","stage":"routing","pass":1,"total":null,"unrouted":-1,"percent":null,"elapsed_seconds":1.203,"message":"nets_left 24 routed 18 ripped 0 failed 0"}
{"event":"pass_end","stage":"routing","pass":1,"total":42,"unrouted":9,"percent":78.6,"elapsed_seconds":3.884}
{"event":"ses_written","stage":"output","pass":0,"total":null,"unrouted":0,"percent":null,"elapsed_seconds":9.771,"message":"../testdata/tutorial_board.ses"}
{"event":"done","stage":"session","pass":2,"total":42,"unrouted":0,"percent":100.0,"elapsed_seconds":9.802,"message":"complete"}
```

字段约定：`percent` 在会话规模未知时为 `null`；`unrouted` 为 `-1` 表示该事件不携带未完成数（`net` 事件的具体计数在 `message` 里）。

## 编译说明（本地）

```bash
cd upstream
qmake freeRouting.pro     # Qt 5.15 或 Qt 6 Widgets 均可
make -j$(nproc)
./bin/freeRouting -h
```

只有一份 `freeRouting.pro`，`QT += widgets` 是硬依赖：整个工程用 Qt 重写了原 Java 版的 Swing 界面，
`QString` 出现在 357 个源文件里，没有「不依赖 Qt」的构建开关。

## 现状

- Linux / macOS 桌面的命令行编译与 headless 布线可用。
- iOS 目标尚未打通：Qt Widgets 在 iOS 上没有可用的官方工具链组合，需要额外方案（Qt for iOS + 改造界面，或把布线内核与界面解耦）。
