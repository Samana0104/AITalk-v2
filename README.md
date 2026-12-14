# AITalk

Claude, ChatGPT, Gemini가 함께 있는 데스크톱 AI 단톡방. v1의 Qt Widgets 화면을 Qt Quick으로 다시 만든 버전이다.

PC에 로그인된 각 회사의 CLI(`claude`, `codex`, `agy`)를 도구를 끈 채 실행해서 대화한다. API 키는 필요 없다. 설치되지 않은 CLI의 멤버는 "CLI를 찾지 못함"으로 표시된다.

## 빌드

Qt 6.12 (Quick, QuickControls2, Svg), CMake, Ninja가 필요하다. 경로는 `CMakePresets.json`에 있다.

```
cmake --preset debug
cmake --build --preset debug
```

결과는 `build/debug/AITalk.exe`다. 화면은 Qt Design Studio에서 `design/AITalk_v2.qmlproject`를 열어 고친다.

## 폴더

```
design/            Qt Design Studio 화면 (모양만)
Res/               프로필, 이모티콘, 아이콘, 언어별 문자열, 프롬프트
Src/               main.cpp (시작점)
  App/             서비스 조립 (AApplication)
  Ui/              화면에 넘기는 모델과, 화면에 동작을 붙이는 QML
  Engine/          대화 엔진: 순서 정하기, 프롬프트, 진심모드
  Agent/           CLI 탐지와 실행, 멤버별 백엔드
  Storage/         세션 저장, 검색, 마크다운 내보내기
  Core/            설정, 메시지, 멤버 정보
  Util/            데이터 경로, 문자열 표
```

각 폴더는 `Inc`(헤더)와 `Src`(소스)로 나뉜다. 자세한 작업 규칙은 [AGENTS.md](AGENTS.md)에 있다.

## 데이터

`%APPDATA%/AITalk`에 저장하며 v1과 같은 폴더와 형식을 쓴다. 환경 변수 `AITALK_HOME`으로 바꿀 수 있다.

- `config.json`: 설정
- `sessions/<id>/`: 대화(`messages.jsonl`), 멤버 메모(`notes/`), CLI 기록(`logs/`)
- `trash/`: 삭제한 세션

## 출처

- 대화 엔진은 [ai-chatroom](https://github.com/Moris-kr/ai-chatroom)(MIT, © 2026 Moris-kr)을 참고했다.
- 화면 구성은 [CodePet](https://github.com/nokryong/CodePet)(MIT, © 2026 CodePet contributors)을 참고했고, `Res/Avatars`와 `Res/Emoticons`의 그림도 CodePet에서 가져왔다.
