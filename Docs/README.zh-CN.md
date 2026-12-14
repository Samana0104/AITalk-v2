# AITalk

[English](../README.md) | [한국어](README.ko.md) | [日本語](README.ja.md) | **简体中文**

一款桌面 AI 群聊应用，Claude、ChatGPT 和 Gemini 同在一个聊天室。本版本用 Qt Quick 重写了 v1 的 Qt Widgets 界面。

AITalk 通过运行电脑上已登录的各家官方 CLI（`claude`、`codex`、`agy`）进行对话，运行时会禁用其工具。无需 API 密钥。如果某个成员的 CLI 未安装，该成员会显示为“未找到 CLI”。

## 构建

需要 Qt 6.12（Quick、QuickControls2、Svg）、CMake 和 Ninja。

在 VSCode 中，通过 `CMake: Select a Kit` 选择 Qt 扩展检测到的工具包 `Qt-6.12.1-mingw_64-x86_64`，然后构建。在终端（PowerShell）中使用以下命令。如果 Qt 未安装在 `C:/Qt`，请修改路径。

```powershell
$env:PATH = "C:/Qt/Tools/mingw1510_64/bin;C:/Qt/Tools/Ninja;C:/Qt/6.12.1/mingw_64/bin;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64
cmake --build build
```

构建结果为 `build/AITalk.exe`。如需修改界面，请在 Qt Design Studio 中打开 `Design/AITalk_v2.qmlproject`。

### 发布

在与上面相同的终端中运行。在 VSCode 中，先通过 `CMake: Select Variant` 选择 `Release`，再运行 `CMake: Install`。

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64
cmake --build build
cmake --install build
```

将整个 `build/dist` 文件夹压缩后即可分发。其中包含 Qt DLL，因此在未安装 Qt 的电脑上也能运行。

## 目录

```
Design/            Qt Design Studio 界面（仅外观）
Licenses/          第三方代码和图片的许可证
Res/               头像、表情、图标、各语言文本、提示词
Src/
  main.cpp         程序入口
  App/             服务组装 (AApplication)
  Ui/              传递给界面的模型，以及为界面添加行为的 QML
  Engine/          对话引擎：发言顺序、提示词、增强模式
  Agent/           CLI 检测与运行、各成员的后端
  Storage/         会话存储、搜索、Markdown 导出
  Core/            设置、消息、成员信息
  Manager/         全应用共享的服务（字符串表）
  Util/            数据路径、通用工具
  System/          全应用常量（名称、版本）
```

`Src/` 下的每个目录都分为 `Inc`（头文件）和 `Src`（源文件）。详细的开发规则见 [AGENTS.md](../AGENTS.md)（韩语）。

## 数据

数据保存在 `%APPDATA%/AITalk`，与 v1 使用相同的目录和格式。可通过环境变量 `AITALK_HOME` 更改位置。

- `config.json`：设置
- `sessions/<id>/`：对话（`messages.jsonl`）、成员笔记（`notes/`）、CLI 日志（`logs/`）
- `trash/`：已删除的会话

## 致谢

- 对话引擎参考了 [ai-chatroom](https://github.com/Moris-kr/ai-chatroom)（MIT，© 2026 Moris-kr）。
- 界面布局参考了 [CodePet](https://github.com/nokryong/CodePet)（MIT，© 2026 CodePet contributors），`Res/Avatars` 和 `Res/Emoticons` 中的图片也来自 CodePet。
