<div align="center">

# 📚 辞典 - 智能OCR翻译助手

<img src="https://img.shields.io/badge/C++-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++20">
<img src="https://img.shields.io/badge/Qt-5-41CD52?style=for-the-badge&logo=qt&logoColor=white" alt="Qt5">
<img src="https://img.shields.io/badge/ONNX-Runtime-005CED?style=for-the-badge&logo=onnx&logoColor=white" alt="ONNX">
<img src="https://img.shields.io/badge/OpenCV-4.x-5C3EE8?style=for-the-badge&logo=opencv&logoColor=white" alt="OpenCV">

**一款现代化的桌面OCR翻译工具，融合AI技术与优雅UI设计**

[功能特性](#-功能特性) • [快速开始](#-快速开始) • [使用指南](#-使用指南) • [技术架构](#-技术架构) • [开发计划](#-开发计划)

---

</div>

## 🌟 项目简介

**辞典** 是一款基于 C++20 和 Qt5 开发的智能OCR翻译助手，专为提高学习和工作效率而设计。它集成了高精度OCR识别、智能翻译、文本朗读等功能，采用iOS风格的现代化UI设计，为用户提供流畅优雅的使用体验。

### ✨ 核心亮点

```
🎯 高精度OCR识别    →  支持Windows OCR API + ONNX Runtime双引擎
🌐 智能翻译系统      →  集成多种翻译API，自动语言检测
🔊 TTS语音朗读      →  支持Edge TTS、SAPI、ONNX多种引擎
🎨 iOS风格UI        →  现代化界面设计，流畅动画效果
⚡ 高性能架构        →  多线程处理，响应迅速
🔧 高度可配置        →  灵活的设置系统，满足个性化需求
```

---

## 🎯 功能特性

### 📸 OCR 识别引擎

<table>
<tr>
<td width="50%">

#### 🔍 多引擎支持
- **Windows OCR API**: 系统原生OCR，快速准确
- **ONNX Runtime**: 离线AI模型，隐私保护
- **自动降级**: 智能选择最佳引擎

</td>
<td width="50%">

#### 🖼️ 图像处理
- **智能预处理**: 自动优化图像质量
- **灰度转换**: 提升识别准确率
- **对比度增强**: 适应各种场景

</td>
</tr>
</table>

```cpp
// OCR引擎架构示例
class OcrEngine {
    ├── Windows OCR API (优先)
    ├── ONNX Runtime (备用)
    └── 图像预处理管道
        ├── 灰度化
        ├── 对比度调整
        └── 降噪处理
};
```

### 🌐 翻译系统

<div align="center">

| 功能 | 描述 | 状态 |
|:---:|:---|:---:|
| 🔄 **自动语言检测** | 智能识别中英文，自动选择翻译方向 | ✅ |
| 📝 **文本修正** | OCR结果智能纠错，提升准确度 | ✅ |
| 🌍 **多API支持** | 集成多个翻译服务，确保稳定性 | ✅ |
| ⚡ **异步处理** | 多线程架构，不阻塞UI | ✅ |

</div>

### 🔊 TTS 语音引擎

```mermaid
graph LR
    A[TTS引擎] --> B[Edge TTS]
    A --> C[SAPI]
    A --> D[ONNX TTS]
    B --> E[在线高质量语音]
    C --> F[系统原生语音]
    D --> G[离线AI语音]
```

- **Edge TTS**: 微软Edge浏览器的高质量在线语音
- **SAPI**: Windows系统自带语音合成
- **ONNX TTS**: 基于AI模型的离线语音合成

### 🎨 用户界面

<table>
<tr>
<td width="33%">

#### 🎈 悬浮球
- 可拖动定位
- 半透明设计
- 快速启动入口

</td>
<td width="33%">

#### 📋 选择覆盖层
- 屏幕区域选择
- 实时预览
- 快捷键支持

</td>
<td width="33%">

#### 📖 结果窗口
- iOS风格设计
- 分栏显示
- 支持复制/朗读

</td>
</tr>
</table>

**UI组件架构**:
```
FloatingBall (悬浮球)
    ↓
FloatingMenu (快捷菜单)
    ↓
SelectionOverlay (选择覆盖层)
    ↓
ResultWindow (结果窗口)
    ├── 原文显示
    ├── 翻译结果
    └── 操作按钮 (复制/朗读/设置)
```

---

## 🚀 快速开始

### 📋 环境要求

<div align="center">

| 组件 | 版本要求 | 说明 |
|:---:|:---:|:---|
| ![Windows](https://img.shields.io/badge/Windows-10/11-0078D6?logo=windows&logoColor=white) | Windows 10+ | 需要支持Windows OCR API |
| ![CMake](https://img.shields.io/badge/CMake-3.16+-064F8C?logo=cmake&logoColor=white) | 3.16+ | 构建系统 |
| ![MSVC](https://img.shields.io/badge/MSVC-2019+-5C2D91?logo=visualstudio&logoColor=white) | 2019+ | C++20支持 |
| ![Qt](https://img.shields.io/badge/Qt-5.x-41CD52?logo=qt&logoColor=white) | 5.12+ | GUI框架 |

</div>

### 🔧 依赖安装

#### 1️⃣ 安装 vcpkg (包管理器)

```powershell
# 克隆vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg

# 引导安装
.\bootstrap-vcpkg.bat

# 设置环境变量
setx VCPKG_ROOT "C:\path\to\vcpkg"
```

#### 2️⃣ 安装依赖包

```powershell
# 安装Qt5
vcpkg install qt5-base:x64-windows
vcpkg install qt5-widgets:x64-windows

# 安装JSON库
vcpkg install nlohmann-json:x64-windows

# 安装OpenCV (可选)
vcpkg install opencv:x64-windows

# 集成到系统
vcpkg integrate install
```

#### 3️⃣ 下载 ONNX Runtime

从 [ONNX Runtime Releases](https://github.com/microsoft/onnxruntime/releases) 下载 Windows x64 版本，解压到项目父目录。

```
AfanTools/
├── cidian-cpp/
└── onnxruntime-win-x64-1.23.2/
    ├── include/
    └── lib/
```

### 🏗️ 编译构建

#### 方法一: 使用构建脚本 (推荐)

```powershell
cd cidian-cpp
.\build.cmd
```

#### 方法二: 手动构建

```powershell
# 创建构建目录
mkdir build
cd build

# 配置项目
cmake .. -G "Visual Studio 16 2019" -A x64

# 编译
cmake --build . --config Release

# 运行
.\bin\Release\Dictionary.exe
```

### 📦 输出结构

```
build/bin/Release/
├── Dictionary.exe          # 主程序
├── onnxruntime.dll        # ONNX Runtime
├── Qt5Core.dll            # Qt依赖
├── Qt5Widgets.dll
├── Qt5Gui.dll
└── models/                # AI模型文件
    ├── inference.onnx     # OCR模型
    ├── kitten_tts_nano_v0_1.onnx  # TTS模型
    └── config.json
```

---

## 📖 使用指南

### 🎮 基本操作

1. **启动程序**: 运行 `Dictionary.exe`，悬浮球会出现在屏幕右侧
2. **截图识别**: 点击悬浮球 → 框选屏幕区域 → 自动OCR识别
3. **查看结果**: 结果窗口显示原文和翻译
4. **语音朗读**: 点击朗读按钮，听取标准发音
5. **复制文本**: 一键复制识别或翻译结果

### ⚙️ 配置说明

#### 🔑 API 密钥配置（重要！）

**首次使用前，你需要配置 DeepSeek API 密钥：**

1. 访问 [DeepSeek 开放平台](https://platform.deepseek.com/) 注册账号
2. 在控制台获取你的 API Key
3. 打开程序后，点击悬浮球 → 设置 → 填入你的 API Key

或者手动编辑配置文件 `user_config.json`:

```json
{
  "api_key": "sk-xxxxxxxxxxxxxxxx",  // ⚠️ 必填：你的 DeepSeek API Key
  "api_base_url": "https://api.deepseek.com/v1/chat/completions",
  "ocr_engine": "onnx",              // OCR引擎: auto/windows/onnx
  "tts_engine": "edge",              // TTS引擎: edge/sapi/onnx
  "auto_translate": true,            // 自动翻译
  "language": "auto"                 // 语言: auto/en/zh
}
```

> 💡 **提示**: DeepSeek API 用于智能翻译和文本纠错功能，价格实惠，新用户通常有免费额度。

#### 📝 完整配置项说明

| 配置项 | 说明 | 可选值 | 默认值 |
|:---|:---|:---|:---:|
| `api_key` | **DeepSeek API密钥** | 你的API Key | 必填 |
| `api_base_url` | API服务地址 | URL | DeepSeek官方 |
| `ocr_engine` | OCR识别引擎 | `auto`/`windows`/`onnx` | `onnx` |
| `tts_engine` | 语音合成引擎 | `edge`/`sapi`/`onnx` | `edge` |
| `tts_voice` | TTS语音选择 | 语音ID | `expr-voice-3-f` |
| `tts_speed` | 语音播放速度 | 0.5 - 2.0 | 0.85 |
| `tts_rate` | 语音速率调整 | -10 到 10 | -2 |
| `tts_volume` | 语音音量 | 0 - 100 | 100 |
| `window_opacity` | 窗口透明度 | 0.0 - 1.0 | 1.0 |
| `animation_duration` | 动画时长(ms) | 整数 | 300 |
| `ocr_min_size` | OCR最小尺寸 | 像素 | 200 |
| `ocr_debug_mode` | OCR调试模式 | `true`/`false` | `false` |

### ⌨️ 快捷键

| 快捷键 | 功能 |
|:---:|:---|
| `左键点击悬浮球` | 开始截图选择 |
| `右键点击悬浮球` | 打开设置菜单 |
| `ESC` | 取消选择 |
| `Ctrl+C` | 复制结果 |

---

## 🏗️ 技术架构

### 📐 项目结构

```
cidian-cpp/
├── src/
│   ├── main.cpp                    # 程序入口
│   ├── DictionaryApp.{h,cpp}      # 主应用逻辑
│   ├── core/                       # 核心功能
│   │   ├── OcrEngine.{h,cpp}      # OCR识别引擎
│   │   ├── TranslationEngine.{h,cpp}  # 翻译引擎
│   │   ├── TtsEngine.{h,cpp}      # TTS语音引擎
│   │   ├── TextProcessor.{h,cpp}  # 文本处理
│   │   └── Config.{h,cpp}         # 配置管理
│   ├── ui/                         # 用户界面
│   │   ├── FloatingBall.{h,cpp}   # 悬浮球
│   │   ├── FloatingMenu.{h,cpp}   # 快捷菜单
│   │   ├── SelectionOverlay.{h,cpp}  # 选择覆盖层
│   │   ├── ResultWindow.{h,cpp}   # 结果窗口
│   │   ├── SettingsDialog.{h,cpp} # 设置对话框
│   │   ├── Components.{h,cpp}     # UI组件库
│   │   └── Styles.{h,cpp}         # 样式定义
│   └── utils/                      # 工具类
│       ├── ResourcePath.{h,cpp}   # 资源路径
│       └── ...
├── build/                          # 构建输出
├── CMakeLists.txt                 # CMake配置
└── build.cmd                      # 构建脚本
```

### 🔧 核心技术栈

<div align="center">

| 技术 | 用途 | 版本 |
|:---|:---|:---:|
| **C++20** | 核心语言 | ISO/IEC 14882:2020 |
| **Qt5** | GUI框架 | 5.12+ |
| **ONNX Runtime** | AI推理引擎 | 1.23.2 |
| **OpenCV** | 图像处理 | 4.x |
| **nlohmann/json** | JSON解析 | 3.x |
| **WinRT** | Windows OCR API | Windows 10+ |

</div>

### 🧵 多线程架构

```cpp
// 异步处理架构
Main Thread (UI)
    ├── FloatingBall
    ├── ResultWindow
    └── SettingsDialog

Worker Threads
    ├── OcrWorker        // OCR识别线程
    ├── TranslationWorker // 翻译线程
    └── TtsWorker        // TTS合成线程

Signal/Slot 机制
    └── Qt 信号槽实现线程间通信
```

### 🎨 设计模式

- **单例模式**: 配置管理、资源管理
- **工厂模式**: 引擎创建（OCR、TTS）
- **观察者模式**: Qt信号槽机制
- **策略模式**: 多引擎切换
- **命令模式**: UI操作封装

---

## 🛠️ 开发计划

### ✅ 已完成

- [x] 基础OCR识别功能
- [x] Windows OCR API集成
- [x] ONNX Runtime OCR支持
- [x] 翻译引擎集成
- [x] TTS语音合成
- [x] iOS风格UI设计
- [x] 悬浮球交互
- [x] 配置系统
- [x] 多线程架构

### 🚧 进行中

- [ ] 性能优化
- [ ] 内存占用优化
- [ ] 更多翻译API支持
- [ ] 历史记录功能

### 📅 计划中

- [ ] 跨平台支持 (Linux, macOS)
- [ ] 插件系统
- [ ] 批量OCR处理
- [ ] 深色模式
- [ ] 多语言界面

---

## 🤝 贡献指南

欢迎各种形式的贡献！

### 如何贡献

1. **Fork** 本仓库
2. 创建特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 开启 **Pull Request**

### 代码规范

- 遵循 C++20 标准
- 使用 4 空格缩进
- 类名使用 PascalCase
- 函数名使用 camelCase
- 成员变量使用 m_ 前缀

---

## 📝 更新日志

### v1.0.0 (2025-01-XX)

- 🎉 首次发布
- ✨ 完整的OCR识别功能
- ✨ 智能翻译系统
- ✨ TTS语音朗读
- ✨ iOS风格UI

---

## 📄 许可证

本项目采用 **MIT License** 开源协议 - 查看 [LICENSE](LICENSE) 文件了解详情。

```
MIT License - 你可以自由地:
✓ 商业使用
✓ 修改源码
✓ 分发
✓ 私人使用
```

---

## 👨‍💻 作者的话

> 你好！我是 **占俊凡**，一名 **15岁的初三学生**，热爱编程和技术。
> 
> 这个项目是我在学习 C++ 和 Qt 过程中的实践作品。作为一名初中生，我感觉老师在课堂上讲英语的时候可能会有一些详细的英语单词或者句子需要展开叙述或翻译，我抓住了这个问题并且开发了这个软件。
> 
> 虽然我的编程经验还不够丰富，代码可能存在一些不足之处，但我会持续学习和改进。如果你发现任何问题或有好的建议，欢迎提 Issue 或 PR！
> 
> 感谢你使用这个工具，希望它能帮到你！💪
> 
> **学习永无止境，让我们一起进步！** 🚀

---

## 🙏 致谢

感谢以下开源项目和服务:

<div align="center">

[![Qt](https://img.shields.io/badge/Qt-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![ONNX](https://img.shields.io/badge/ONNX-005CED?style=for-the-badge&logo=onnx&logoColor=white)](https://onnx.ai/)
[![OpenCV](https://img.shields.io/badge/OpenCV-5C3EE8?style=for-the-badge&logo=opencv&logoColor=white)](https://opencv.org/)
[![Microsoft](https://img.shields.io/badge/Microsoft-5E5E5E?style=for-the-badge&logo=microsoft&logoColor=white)](https://www.microsoft.com/)

</div>

- **Qt Project** - 强大的跨平台GUI框架
- **ONNX Runtime** - 高性能AI推理引擎
- **OpenCV** - 计算机视觉库
- **Microsoft** - Windows OCR API 和 Edge TTS
- **nlohmann/json** - 现代C++ JSON库

---

## 📞 联系方式

<div align="center">

**有问题或建议？欢迎联系我！ -zjf20110511@qq.com**

[![GitHub Issues](https://img.shields.io/badge/GitHub-Issues-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/yourusername/cidian-cpp/issues)
[![Email](https://img.shields.io/badge/Email-Contact-EA4335?style=for-the-badge&logo=gmail&logoColor=white)](mailto:your.email@example.com)

</div>

---

<div align="center">

### ⭐ 如果这个项目对你有帮助，请给个 Star！⭐

**Made with ❤️ by a 15-year-old student**

![Visitor Count](https://visitor-badge.laobi.icu/badge?page_id=yourusername.cidian-cpp)

</div>

