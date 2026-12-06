pragma Singleton
import QtQuick

// 색과 글자 크기. 앱에서는 설정(테마, 글자 크기)에 따라 isDark 와 fontBase 가 바뀐다.
QtObject {
    property bool isDark: false
    property int fontBase: 10

    readonly property int fontSmall: fontBase - 1
    readonly property int fontTiny: fontBase - 2
    readonly property int fontLarge: fontBase + 2

    readonly property color page: isDark ? "#0c0c0e" : "#fafafa"
    readonly property color sidebar: isDark ? "#131316" : "#f4f4f5"
    readonly property color surface: isDark ? "#1b1b1f" : "#ffffff"
    readonly property color ink: isDark ? "#fafafa" : "#09090b"
    readonly property color inkSoft: isDark ? "#e4e4e7" : "#27272a"
    readonly property color muted: isDark ? "#a1a1aa" : "#71717a"
    readonly property color line: isDark ? "#27272a" : "#e4e4e7"
    readonly property color lineStrong: isDark ? "#3f3f46" : "#d4d4d8"
    readonly property color hover: isDark ? "#232328" : "#ececee"
    readonly property color accent: isDark ? "#e4e4e7" : "#0f172a"
    readonly property color accentInk: isDark ? "#0c0c0e" : "#fafafa"
    readonly property color accentSoft: isDark ? "#232328" : "#f1f1f3"
    readonly property color danger: isDark ? "#f87171" : "#ef4444"
    readonly property color dangerSoft: isDark ? "#2a1215" : "#fef2f2"
    readonly property color dangerInk: isDark ? "#fecaca" : "#991b1b"
    readonly property color boost: isDark ? "#fb923c" : "#c2410c"
    readonly property color boostSoft: isDark ? "#2a1a0e" : "#fff7ed"
    readonly property color link: isDark ? "#60a5fa" : "#2563eb"
}
