@echo off
chcp 65001 > nul
echo ======================================
echo 辞典 - C++ 版本编译脚本
echo ======================================
echo.

:: 检查是否存在build目录
if exist build (
    echo 清理旧的build目录...
    rmdir /s /q build
)

:: 创建build目录
echo 创建build目录...
mkdir build
cd build

:: 配置CMake (使用vcpkg工具链)
echo.
echo 配置CMake...
cmake .. -G "Visual Studio 17 2022" -A x64

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo CMake配置失败!
    pause
    exit /b 1
)

:: 编译项目
echo.
echo 编译项目...
cmake --build . --config Release

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo 编译失败!
    pause
    exit /b 1
)

echo.
echo ======================================
echo 编译成功!
echo 可执行文件位于: build\bin\Release\Dictionary.exe
echo ======================================
pause

