#pragma once

#include <QLatin1StringView>

namespace AITalk
{

// 앱 이름. 데이터 폴더(%APPDATA%/AITalk)가 이 이름으로 정해지므로 v1 과 함께 쓰려면 바꾸지 않는다.
inline constexpr QLatin1StringView APP_NAME{ "AITalk" };
inline constexpr QLatin1StringView APP_VERSION{ AITALK_VERSION };
inline constexpr QLatin1StringView APP_ICON{ ":/qt/Res/Icons/app.svg" };
inline constexpr const char* ENV_AITALK_HOME = "AITALK_HOME";

}
