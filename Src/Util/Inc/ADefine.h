#pragma once

#include <QLatin1StringView>

namespace AITalk
{

// 앱 이름. 데이터 폴더(%APPDATA%/AITalk)가 이 이름으로 정해지므로 v1 과 함께 쓰려면 바꾸지 않는다.
// QML 은 Qt.application.name 으로 읽는다.
inline constexpr QLatin1StringView APP_NAME{ "AITalk" };

// CMakeLists.txt 의 project(VERSION) 에서 온다.
inline constexpr QLatin1StringView APP_VERSION{ AITALK_VERSION };

// 창 아이콘. TrayIcon.qml 은 같은 파일을 qrc:/qt/Res/Icons/app.svg 로 직접 쓴다.
inline constexpr QLatin1StringView APP_ICON{ ":/qt/Res/Icons/app.svg" };

// 데이터 폴더를 바꾸는 환경 변수 (시험 실행용)
inline constexpr const char* ENV_AITALK_HOME = "AITALK_HOME";

}
