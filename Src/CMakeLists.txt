# Src/<주체>/Inc, Src/<주체>/Src, Src/<주체>/Qml 을 통째로 수집한다.
# 새 파일을 추가하면 다음 빌드에 자동으로 포함된다.
file(GLOB app_sources CONFIGURE_DEPENDS main.cpp */Inc/*.h */Src/*.cpp)
file(GLOB app_qml CONFIGURE_DEPENDS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} */Qml/*.qml)
file(GLOB app_include_dirs CONFIGURE_DEPENDS */Inc)

# 폴더가 나뉘어 있어도 QML 모듈 안에서는 한곳에 있는 것처럼 둔다.
foreach(file IN LISTS app_qml)
    get_filename_component(name ${file} NAME)
    set_source_files_properties(${file} PROPERTIES QT_RESOURCE_ALIAS ${name})
endforeach()

qt_add_executable(AITalk ${app_sources})
if(WIN32)
    target_sources(AITalk PRIVATE AITalk.rc)
endif()
qt_add_qml_module(AITalk URI AITalk QML_FILES ${app_qml})
target_include_directories(AITalk PRIVATE ${app_include_dirs})
target_compile_definitions(AITalk PRIVATE AITALK_VERSION="${PROJECT_VERSION}")
target_compile_options(AITalk PRIVATE -Wall -Wextra)
# 표준 헤더는 여기서만 include 한다. 새로 쓰는 표준 헤더는 이 목록에 추가한다.
target_precompile_headers(AITalk PRIVATE
    <algorithm>
    <cmath>
    <cstdlib>
    <functional>
    <map>
    <memory>
    <mutex>
    <optional>
    <shared_mutex>
)

# :/qt/Res/... 로 넣으면 Design/AITalk_v2Content/<폴더> 의 "../../../Res/..." 가
# Qt Design Studio(디스크)와 앱(리소스) 양쪽에서 같은 파일을 가리킨다.
file(GLOB_RECURSE app_resources CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/Res/*)
qt_add_resources(AITalk app_res
    PREFIX /qt
    BASE ${PROJECT_SOURCE_DIR}
    FILES ${app_resources}
)
qt_add_resources(AITalk controls_conf
    PREFIX /
    BASE ${PROJECT_SOURCE_DIR}/Design
    FILES ${PROJECT_SOURCE_DIR}/Design/qtquickcontrols2.conf
)

set_target_properties(AITalk PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    WIN32_EXECUTABLE $<NOT:$<CONFIG:Debug>>   # Debug 에서는 qDebug 를 볼 콘솔을 남긴다
)
target_link_libraries(AITalk PRIVATE
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Svg
    AITalk_v2plugin
    AITalk_v2Contentplugin
)

# 배포: cmake --install <빌드 폴더>  (결과는 build/dist)
# 실행 파일 옆에 Qt DLL, 플러그인, QML 모듈을 모아 Qt가 없는 PC에서도 실행되게 한다.
install(TARGETS AITalk RUNTIME DESTINATION .)
install(DIRECTORY ${PROJECT_SOURCE_DIR}/Licenses DESTINATION .)
# 쓰지 않는 플러그인은 뺀다. 특히 가상 키보드와 Lottie는 GPL 전용이라 함께 배포하면 안 된다.
qt_generate_deploy_qml_app_script(
    TARGET AITalk
    OUTPUT_SCRIPT deploy_script
    NO_TRANSLATIONS
    DEPLOY_TOOL_OPTIONS
        --no-opengl-sw
        --skip-plugin-types qmltooling
        --exclude-plugins qtvirtualkeyboardplugin,qlottievectorimage,qpdf
)
install(CODE "set(QT_DEPLOY_BIN_DIR .)")   # DLL도 bin이 아니라 실행 파일 옆에 둔다
install(SCRIPT ${deploy_script})
