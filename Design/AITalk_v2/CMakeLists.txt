# Globbed so that screens and images added in Qt Design Studio are picked up
# by the next build without editing this file.
file(GLOB_RECURSE content_qml CONFIGURE_DEPENDS
    RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} *.qml)
file(GLOB_RECURSE content_assets CONFIGURE_DEPENDS
    RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
    *.png *.jpg *.jpeg *.svg *.webp *.gif *.ttf *.otf)

# Theme 은 싱글턴이다. Common/qmldir 은 "../Common" 처럼 폴더로 가져오는 화면이
# Design Studio 와 앱 양쪽에서 Theme 을 찾게 해 준다.
set_source_files_properties(Common/Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_library(AITalk_v2 STATIC)
qt_add_qml_module(AITalk_v2
    URI AITalk_v2
    QML_FILES ${content_qml}
    RESOURCES ${content_assets} Common/qmldir
)
target_link_libraries(AITalk_v2 PRIVATE Qt6::Quick)
