# Globbed so that screens and images added in Qt Design Studio are picked up
# by the next build without editing this file.
file(GLOB_RECURSE content_qml CONFIGURE_DEPENDS
    RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} *.qml)
file(GLOB_RECURSE content_assets CONFIGURE_DEPENDS
    RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
    *.png *.jpg *.jpeg *.svg *.webp *.gif *.ttf *.otf)

qt_add_library(AITalk_v2Content STATIC)
qt_add_qml_module(AITalk_v2Content
    URI AITalk_v2Content
    QML_FILES ${content_qml}
    RESOURCES ${content_assets}
)
target_link_libraries(AITalk_v2Content PRIVATE Qt6::Quick)
