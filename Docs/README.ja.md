# AITalk

[English](../README.md) | [한국어](README.ko.md) | **日本語** | [简体中文](README.zh-CN.md)

Claude、ChatGPT、Gemini が一緒に参加するデスクトップ AI グループチャットです。v1 の Qt Widgets 画面を Qt Quick で作り直したバージョンです。

PC でログイン済みの各社の CLI（`claude`、`codex`、`agy`）を、ツールを無効にした状態で実行して会話します。API キーは不要です。CLI がインストールされていないメンバーは「CLI が見つかりません」と表示されます。

## ビルド

Qt 6.12（Quick、QuickControls2、Svg）、CMake、Ninja が必要です。

VSCode では、`CMake: Select a Kit` で Qt 拡張機能が検出したキット `Qt-6.12.1-mingw_64-x86_64` を選んでビルドします。ターミナル（PowerShell）では次のコマンドを使います。Qt を `C:/Qt` 以外にインストールした場合は、パスを変更してください。

```powershell
$env:PATH = "C:/Qt/Tools/mingw1510_64/bin;C:/Qt/Tools/Ninja;C:/Qt/6.12.1/mingw_64/bin;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64
cmake --build build
```

ビルド結果は `build/AITalk.exe` です。画面を編集するには、Qt Design Studio で `Design/AITalk_v2.qmlproject` を開きます。

### 配布

上と同じターミナルで実行します。VSCode では、`CMake: Select Variant` で `Release` を選んでから `CMake: Install` を実行します。

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64
cmake --build build
cmake --install build
```

`build/dist` フォルダーをまるごと圧縮して配布します。Qt の DLL が含まれているため、Qt がない PC でも動作します。

## フォルダー

```
Design/            Qt Design Studio の画面（見た目のみ）
Licenses/          サードパーティのコードと画像のライセンス
Res/               プロフィール画像、スタンプ、アイコン、言語別の文字列、プロンプト
Src/
  main.cpp         エントリーポイント
  App/             サービスの組み立て (AApplication)
  Ui/              画面に渡すモデルと、画面に動作を付ける QML
  Engine/          会話エンジン: 発言順の決定、プロンプト、ブーストモード
  Agent/           CLI の検出と実行、メンバー別のバックエンド
  Storage/         セッションの保存、検索、Markdown エクスポート
  Core/            設定、メッセージ、メンバー情報
  Manager/         アプリ全体で共有するサービス（文字列テーブル）
  Util/            データのパス、共通ツール
  System/          アプリ全体の定数（名前、バージョン）
```

`Src/` 以下の各フォルダーは `Inc`（ヘッダー）と `Src`（ソース）に分かれています。詳しい作業ルールは [AGENTS.md](../AGENTS.md)（韓国語）にあります。

## データ

`%APPDATA%/AITalk` に保存され、フォルダーと形式は v1 と共通です。保存先は環境変数 `AITALK_HOME` で変更できます。

- `config.json`: 設定
- `sessions/<id>/`: 会話（`messages.jsonl`）、メンバーのメモ（`notes/`）、CLI のログ（`logs/`）
- `trash/`: 削除したセッション

## クレジット

- 会話エンジンは [ai-chatroom](https://github.com/Moris-kr/ai-chatroom)（MIT、© 2026 Moris-kr）を参考にしました。
- 画面構成は [CodePet](https://github.com/nokryong/CodePet)（MIT、© 2026 CodePet contributors）を参考にしました。`Res/Avatars` と `Res/Emoticons` の画像も CodePet のものです。
