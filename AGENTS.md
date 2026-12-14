# AITalk

Qt Quick(QML) 화면 + C++20 로직으로 만드는 데스크톱 앱. 화면은 Qt Design Studio, 코드는 VSCode에서 작업한다.

## 구조

```
Src/main.cpp           시작점
Src/<주체>/Inc, Src    C++ 헤더와 소스. 주체는 Agent, App, Core, Engine, Manager, Storage, System, Ui, Util
Src/Ui/Qml             화면과 C++를 잇는 QML
Res/                   Avatars, Emoticons, Icons, Locale, Prompts (실행 파일에 포함)
Design/                Qt Design Studio 프로젝트. 안쪽 AITalk_v2, AITalk_v2Content는 QML 모듈 이름이므로 바꾸지 않는다
Licenses/              외부 코드와 그림의 라이선스 (배포 폴더에 복사)
Docs/                  README 번역본
```

- 새 파일은 `Src/<주체>/`, `Res/`, `Design/AITalk_v2Content/`에 두기만 하면 빌드에 포함된다. `Design/AITalk_v2/`만 그 폴더의 `CMakeLists.txt`와 `qmldir`에 직접 추가한다.
- 새 주체가 필요하면 `Src/<주체>/Inc`, `Src/<주체>/Src`를 만든다. include는 폴더 없이 `#include "AChatSession.h"`로 쓴다.
- 의존 방향은 `System` ← `Util` ← `Manager` ← `Core` ← `Storage` ← `Agent`, `Engine` ← `Ui` ← `App`이다. `Ui` 아래 계층은 화면을 모른다.
- `Manager`에는 앱 전체가 함께 쓰는 싱글턴(`ASingleton` 상속)과 그 짝이 되는 클래스를 둔다. `ASingleton` 자체는 `Util`에 있다.
- `System`에는 앱 이름, 버전, 환경 변수 이름처럼 앱 전체가 쓰는 상수(`ADefine.h`)를 둔다. 다른 주체를 include하지 않는다.

### 화면

- `Design/AITalk_v2Content/<폴더>/*.ui.qml`: 모양만 둔다. 로직, 이벤트 처리, C++ 타입 import 금지. 바깥에서 쓸 것은 `property`나 `property alias`로 공개한다.
- 폴더는 `Common`(공용 부품), `Chat`, `Session`, `Inspector`, `Settings`, `Doctor`로 나눈다. `MainScreen.ui.qml`과 `App.qml`은 바로 아래에 둔다. 다른 폴더의 부품을 쓰려면 `import "../Common"`처럼 가져온다.
- `Src/Ui/Qml/*Logic.qml`: `.ui.qml` 하나를 `form`으로 받아 동작을 붙인다. 조립은 `Main.qml`에서 한다.
- QML은 `AApplication`(`app`)을 통해서만 C++에 접근한다. 목록은 `Src/Ui`의 모델 클래스로 넘긴다.
- 색과 글자 크기는 `Design/AITalk_v2/Theme.qml`의 값을 쓴다. 버튼, 입력칸, 메뉴는 `Common/App*.ui.qml`을 쓴다.
- 그림은 폴더 안의 파일에서 `"../../../Res/Icons/plus.svg"`처럼 쓴다. Design Studio와 앱에서 같은 파일을 가리킨다.
- 화면 문구를 직접 쓰지 않는다. `Res/Locale/*.csv`에 키를 넣고 QML은 `qsTr("sessions.new")`, C++는 `Text("sessions.new")`로 부른다. 모든 언어 파일에 같은 키와 `%1` 자리표시자를 둔다.

### 지킬 것

- UI 스레드를 동기 대기나 긴 작업으로 막지 않는다. CLI 실행은 `Agent`의 `ACliProcess`를 쓴다.
- 저장 형식(`config.json`, `session.json`, `messages.jsonl`)은 v1과 같은 폴더(`%APPDATA%/AITalk`)를 함께 쓴다. 바꿀 때는 기존 데이터가 읽히는지 확인한다.
- 시험 실행은 환경 변수 `AITALK_HOME`으로 다른 데이터 폴더를 지정해서 한다.

## 빌드

```powershell
$env:PATH = "C:/Qt/Tools/mingw1510_64/bin;C:/Qt/Tools/Ninja;C:/Qt/6.12.1/mingw_64/bin;$env:PATH"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64
cmake --build build
```

VSCode에서는 키트 `Qt-6.12.1-mingw_64-x86_64`를 쓴다. CMake 프리셋은 쓰지 않는다. Qt 설치 위치가 PC마다 다를 수 있으니 `C:/Qt`가 없으면 경로를 바꾼다.

배포는 `-DCMAKE_BUILD_TYPE=Release`로 빌드한 뒤 `cmake --install build`를 실행한다. 결과는 `build/dist`에 생긴다.

컴파일러는 Qt와 맞는 `Tools/mingw1510_64`를 쓴다. PATH에 있는 msys64의 g++는 쓰지 않는다.

## C++ 스타일

C++20까지 사용한다. concepts(템플릿 제약), `std::format` 등을 활용한다.

### 이름

| 대상 | 규칙 | 예 |
|---|---|---|
| 네임스페이스 | 필요하면 `AITalk`으로 통합 | `namespace AITalk` |
| 클래스, 구조체 | `A` + PascalCase | `AChatMessage` |
| 클래스 파일 | 클래스 이름과 동일 | `AChatMessage.h`, `AChatMessage.cpp` |
| 함수 | PascalCase | `GetXPos()` |
| 이벤트 함수 | `On` + PascalCase | `OnSignalLost()` |
| 변수, 멤버 변수 | camelCase, 접두사 없음 | `xPos` |
| bool | `is`, `has`, `can`으로 시작 | `isRunning` |
| 상수 | 대문자 SNAKE_CASE | `MAX_RETRY_COUNT` |
| 열거형 | `enum class`, 타입은 `A` + PascalCase, 값은 대문자 SNAKE_CASE | `ARole::MESSAGE_ID` |

- Qt 시그널은 예외로 camelCase를 쓴다(`greetingChanged`). QML의 `on<Signal>` 핸들러가 이 형식을 기준으로 한다.
- QML 안에서 선언하는 함수도 camelCase를 쓴다. QML 문법이 대문자로 시작하는 함수를 허용하지 않는다.
- Qt가 정한 이름을 재정의하는 함수(`rowCount`, `data` 등)는 그대로 두고 `override`를 붙인다.
- `GetMessage`, `SendMessage`처럼 Windows API 매크로와 겹치는 함수 이름은 피한다.

### 하지 말 것

- `new`/`delete` 직접 사용. 스마트 포인터를 쓴다. 단, Qt 객체(QObject 계열)는 부모를 지정해 `new`로 만들고 해제는 Qt에 맡긴다(예: `new QTimer(this)`). 부모가 있는 Qt 객체를 스마트 포인터로 중복 관리하지 않는다.
- mutex의 `lock()`/`unlock()` 직접 호출. 중괄호로 범위를 정하고 그 안에 `std::scoped_lock`을 선언한다.
- `NULL`. `nullptr`을 쓴다.
- 매크로 함수. `inline` 함수를 쓴다.
- 의미를 알기 어려운 숫자를 코드에 그대로 쓰기. 이름 있는 상수로 뺀다. 인덱스처럼 바로 이해되는 숫자는 괜찮다.
- `auto` 남발. 타입을 누가 봐도 알 수 있을 때만 쓴다(예: `for (const auto& value : values)`).

### 할 것

- 변하지 않는 변수와 파라미터에는 `const`를 붙인다.
- 상수는 매크로보다 `const`, 가능하면 `constexpr`로 선언한다.
- 헤더에는 그 헤더에 필요한 것만 include하고, 나머지는 소스 파일에서 include한다(상호 참조 방지).
- C++ 표준 헤더(`<optional>` 등)는 파일에서 include하지 않는다. `Src/CMakeLists.txt`의 `target_precompile_headers` 목록에 넣는다.
- 부모 클래스에는 가상 소멸자를 둔다.
- 상속하지 않을 클래스에는 `final`을 붙인다.
- 필요 없는 복사 생성자와 복사 대입은 `= delete`로 막는다.
- `[[nodiscard]]`, `[[maybe_unused]]` 등 상황에 맞는 애트리뷰트를 붙인다.
- 고정 크기 배열은 `std::array`를 쓴다.
- 자원은 RAII로 관리한다.

### 형식

들여쓰기는 공백 4칸, 여는 중괄호는 다음 줄에 둔다. `if(isReady)`처럼 제어문과 괄호 사이를 띄우지 않고, 본문이 한 줄이어도 중괄호를 쓴다. 형식은 `.clang-format`에 있다. 주석은 한국어로 쓴다.

```cpp
void AChatHistory::AddMessage(const AChatMessage& message)
{
    {
        const std::scoped_lock lock(historyMutex);
        messages.push_back(message);
    }

    OnMessageAdded();
}
```
