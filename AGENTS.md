# AITalk

Qt Quick(QML) 화면 + C++20 로직으로 만드는 데스크톱 앱. 화면은 Qt Design Studio, 코드는 VSCode에서 작업한다.

## 구조

- `design/`: Qt Design Studio 프로젝트. 안쪽 `AITalk_v2`, `AITalk_v2Content`는 QML 모듈 이름이므로 바꾸지 않는다.
- `design/AITalk_v2Content/*.ui.qml`: 모양만 둔다. 로직과 C++ 타입 import 금지. 바깥에서 바꿀 값은 `property alias`로 공개한다.
- `src/`: C++ 코드. `src/Main.qml`에서 화면과 C++를 연결한다.
- `src/studio_stub/`: Design Studio에만 있는 `QtQuick.Studio.Application`의 대체 모듈.

## 빌드

```
cmake --preset debug
cmake --build --preset debug
```

컴파일러는 Qt와 맞는 `D:/Qt/Tools/mingw1510_64`를 쓴다. PATH에 있는 msys64의 g++는 쓰지 않는다.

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
| 상수 | 대문자 SNAKE_CASE | `MAX_RETRY_COUNT` |

- Qt 시그널은 예외로 camelCase를 쓴다(`greetingChanged`). QML의 `on<Signal>` 핸들러가 이 형식을 기준으로 한다.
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
- 부모 클래스에는 가상 소멸자를 둔다.
- 상속하지 않을 클래스에는 `final`을 붙인다.
- 필요 없는 복사 생성자와 복사 대입은 `= delete`로 막는다.
- `[[nodiscard]]`, `[[maybe_unused]]` 등 상황에 맞는 애트리뷰트를 붙인다.
- 고정 크기 배열은 `std::array`를 쓴다.
- 자원은 RAII로 관리한다.

### 형식

들여쓰기는 공백 4칸, 여는 중괄호는 다음 줄에 둔다.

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
