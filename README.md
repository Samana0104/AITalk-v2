# AITalk

**English** | [한국어](Docs/README.ko.md) | [日本語](Docs/README.ja.md) | [简体中文](Docs/README.zh-CN.md)

A desktop group chat with Claude, ChatGPT, and Gemini in the same room. This version rebuilds the Qt Widgets UI of v1 in Qt Quick.

AITalk talks to each member by running the vendor's own CLI (`claude`, `codex`, `agy`) with its tools turned off, using the account you are already logged in to on your PC. No API key is needed. If a member's CLI is not installed, that member is shown as "CLI not found".

## Build

You need Qt 6.12 (Quick, QuickControls2, Svg), CMake, and Ninja.

In VSCode, run `CMake: Select a Kit`, choose `Qt-6.12.1-mingw_64-x86_64` (detected by the Qt extension), and build. In a terminal (PowerShell), use the commands below. If Qt is not installed in `C:/Qt`, change the paths.

```powershell
$env:PATH = "C:/Qt/Tools/mingw1510_64/bin;C:/Qt/Tools/Ninja;C:/Qt/6.12.1/mingw_64/bin;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64
cmake --build build
```

The result is `build/AITalk.exe`. To edit the UI, open `Design/AITalk_v2.qmlproject` in Qt Design Studio.

### Release

Run these in the same terminal as above. In VSCode, choose `Release` in `CMake: Select Variant`, then run `CMake: Install`.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64
cmake --build build
cmake --install build
```

Zip the whole `build/dist` folder to distribute it. It includes the Qt DLLs, so it runs on PCs without Qt.

## Folders

```
Design/            Qt Design Studio screens (appearance only)
Licenses/          Licenses of third-party code and artwork
Res/               Avatars, emoticons, icons, strings for each language, prompts
Src/
  main.cpp         Entry point
  App/             Service wiring (AApplication)
  Ui/              Models passed to the UI, and the QML that adds behavior to it
  Engine/          Chat engine: turn order, prompts, boost mode
  Agent/           CLI detection and execution, a backend for each member
  Storage/         Session storage, search, Markdown export
  Core/            Settings, messages, member information
  Manager/         App-wide shared services (string table)
  Util/            Data paths, common helpers
  System/          App-wide constants (name, version)
```

Each folder under `Src/` is split into `Inc` (headers) and `Src` (sources). See [AGENTS.md](AGENTS.md) (in Korean) for the detailed working rules.

## Data

Data is stored in `%APPDATA%/AITalk`, the same folder and format as v1. Set the `AITALK_HOME` environment variable to use a different folder.

- `config.json`: settings
- `sessions/<id>/`: messages (`messages.jsonl`), member notes (`notes/`), CLI logs (`logs/`)
- `trash/`: deleted sessions

## Credits

- The chat engine is based on ideas from [ai-chatroom](https://github.com/Moris-kr/ai-chatroom) (MIT, © 2026 Moris-kr).
- The UI layout is inspired by [CodePet](https://github.com/nokryong/CodePet) (MIT, © 2026 CodePet contributors). The images in `Res/Avatars` and `Res/Emoticons` also come from CodePet.
