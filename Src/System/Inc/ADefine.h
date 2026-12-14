#pragma once

#include <QLatin1StringView>

namespace AITalk
{

// 앱 이름. 데이터 폴더(%APPDATA%/AITalk)가 이 이름으로 정해지므로 v1 과 함께 쓰려면 바꾸지 않는다.
inline constexpr QLatin1StringView APP_NAME{ "AITalk" };
inline constexpr QLatin1StringView APP_VERSION{ AITALK_VERSION };
inline constexpr QLatin1StringView APP_ICON{ ":/qt/Res/Icons/app.svg" };
// 기본 글꼴. 파일은 Design/AITalk_v2/fonts 에 있다.
inline constexpr QLatin1StringView APP_FONT{ "Pretendard" };
inline constexpr QLatin1StringView APP_FONT_DIR{ ":/qt/qml/AITalk_v2/fonts" };
inline constexpr const char* ENV_AITALK_HOME = "AITALK_HOME";

}
