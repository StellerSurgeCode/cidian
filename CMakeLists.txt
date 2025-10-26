cmake_minimum_required(VERSION 3.16)
project(Dictionary VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 设置UTF-8编码
if(MSVC)
    add_compile_options(/utf-8)
    # 禁用两阶段名称查找以解决WinRT编译问题
    add_compile_options(/Zc:twoPhase-)
endif()

# 设置vcpkg工具链
if(DEFINED ENV{VCPKG_ROOT})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
endif()

# 查找Qt5
find_package(Qt5 REQUIRED COMPONENTS Core Widgets Gui Network)

# 查找nlohmann_json
find_package(nlohmann_json CONFIG REQUIRED)

# 查找OpenCV (用于图像处理)
find_package(OpenCV QUIET)

# 手动配置ONNX Runtime
set(ONNXRUNTIME_ROOT "${CMAKE_SOURCE_DIR}/../onnxruntime-win-x64-1.23.2")
if(EXISTS "${ONNXRUNTIME_ROOT}/include")
    set(ONNXRUNTIME_FOUND TRUE)
    set(ONNXRUNTIME_INCLUDE_DIRS "${ONNXRUNTIME_ROOT}/include")
    set(ONNXRUNTIME_LIBRARIES "${ONNXRUNTIME_ROOT}/lib/onnxruntime.lib")
    message(STATUS "找到 ONNX Runtime: ${ONNXRUNTIME_ROOT}")
else()
    set(ONNXRUNTIME_FOUND FALSE)
    message(STATUS "未找到 ONNX Runtime")
endif()

# 包含目录
include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${CMAKE_SOURCE_DIR}/src/core)
include_directories(${CMAKE_SOURCE_DIR}/src/ui)
include_directories(${CMAKE_SOURCE_DIR}/src/utils)

# 核心功能源文件
set(CORE_SOURCES
    src/core/Config.cpp
    src/core/OcrEngine.cpp
    src/core/TranslationEngine.cpp
    src/core/TtsEngine.cpp
    src/core/TextProcessor.cpp
)

set(CORE_HEADERS
    src/core/Config.h
    src/core/OcrEngine.h
    src/core/TranslationEngine.h
    src/core/TtsEngine.h
    src/core/TextProcessor.h
)

# UI组件源文件
set(UI_SOURCES
    src/ui/FloatingBall.cpp
    src/ui/FloatingMenu.cpp
    src/ui/SelectionOverlay.cpp
    src/ui/ResultWindow.cpp
    src/ui/SettingsDialog.cpp
    src/ui/Components.cpp
    src/ui/Styles.cpp
)

set(UI_HEADERS
    src/ui/FloatingBall.h
    src/ui/FloatingMenu.h
    src/ui/SelectionOverlay.h
    src/ui/ResultWindow.h
    src/ui/SettingsDialog.h
    src/ui/Components.h
    src/ui/Styles.h
)

# 工具类源文件
set(UTILS_SOURCES
    src/utils/ResourcePath.cpp
)

set(UTILS_HEADERS
    src/utils/ResourcePath.h
)

# 主应用程序
set(APP_SOURCES
    src/DictionaryApp.cpp
    src/main.cpp
)

set(APP_HEADERS
    src/DictionaryApp.h
)

# 创建可执行文件
add_executable(${PROJECT_NAME} WIN32
    ${CORE_SOURCES}
    ${CORE_HEADERS}
    ${UI_SOURCES}
    ${UI_HEADERS}
    ${UTILS_SOURCES}
    ${UTILS_HEADERS}
    ${APP_SOURCES}
    ${APP_HEADERS}
)

# 链接Qt库
target_link_libraries(${PROJECT_NAME}
    Qt5::Core
    Qt5::Widgets
    Qt5::Gui
    Qt5::Network
    nlohmann_json::nlohmann_json
)

# 链接OpenCV (如果找到)
if(OpenCV_FOUND)
    target_link_libraries(${PROJECT_NAME} ${OpenCV_LIBS})
    target_compile_definitions(${PROJECT_NAME} PRIVATE OPENCV_AVAILABLE)
endif()

# 链接ONNXRuntime (如果找到)
if(ONNXRUNTIME_FOUND)
    target_include_directories(${PROJECT_NAME} PRIVATE "${ONNXRUNTIME_INCLUDE_DIRS}")
    target_link_libraries(${PROJECT_NAME} "${ONNXRUNTIME_LIBRARIES}")
    target_compile_definitions(${PROJECT_NAME} PRIVATE ONNX_AVAILABLE)
    
    # 复制ONNX Runtime DLL到输出目录
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${ONNXRUNTIME_ROOT}/lib/onnxruntime.dll"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/onnxruntime.dll"
    )
endif()

# Windows特定设置
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE ON
    )
    # 链接Windows COM库 (用于TTS和WinRT)
    target_link_libraries(${PROJECT_NAME} ole32 oleaut32 windowsapp)
endif()

# 设置输出目录
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# 安装规则
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

# 复制models文件夹到输出目录
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/../models"
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>/models"
)

