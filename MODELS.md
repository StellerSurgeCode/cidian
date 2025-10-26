# 📦 模型文件下载指南

本项目使用 AI 模型提供离线 OCR 和 TTS 功能。由于模型文件较大（约 103MB），无法直接上传到 GitHub 仓库。

## 📥 下载方式

### 推荐：阿里巴巴达摩院 ModelScope ⭐

**所有模型文件均从达摩院官方获取，安全可靠！**

直接访问 [ModelScope 官网](https://modelscope.cn/) 搜索对应模型名称即可下载。

---

#### 1. OCR 模型 (80.59 MB)

**模型名称：** `cv_proxylessnas_ocr-detection-db-line-level_damo`

**下载步骤：**

1. 访问 [ModelScope 官网](https://modelscope.cn/)
2. 在搜索框输入：`cv_proxylessnas_ocr-detection-db-line-level_damo`
3. 或直接访问：[模型页面](https://modelscope.cn/models/damo/cv_proxylessnas_ocr-detection-db-line-level_damo)
4. 点击"模型文件"标签，下载 ONNX 格式文件
5. 将文件重命名为 `inference.onnx`

**使用 Python 自动下载（推荐）：**

```bash
# 安装 ModelScope
pip install modelscope

# 下载并导出 ONNX 模型
python -c "
from modelscope.models import Model
from modelscope.exporters import Exporter
import os

model_id = 'damo/cv_proxylessnas_ocr-detection-db-line-level_damo'
model = Model.from_pretrained(model_id)
output_dir = './models'
os.makedirs(output_dir, exist_ok=True)

# 导出为 ONNX
Exporter.from_model(model).export_onnx(
    input_shape=(1,3,800,800), 
    output_dir=output_dir
)
print('OCR 模型下载完成！')
"
```

#### 2. TTS 模型 (22.74 MB)

**模型名称：** `kitten_tts_nano_v0_1`

**下载步骤：**

1. 访问 [ModelScope 官网](https://modelscope.cn/)
2. 搜索 `kitten tts` 或相关 TTS 模型
3. 下载 ONNX 格式的 Nano 版本
4. 将文件命名为 `kitten_tts_nano_v0_1.onnx`

> 💡 **提示**：如果找不到该模型，可以使用其他轻量级 TTS 模型替代，或直接使用 Edge TTS / SAPI 引擎

#### 3. 配置文件

配置文件已包含在仓库中：
- `config.json` - OCR 模型配置
- `inference.yml` - OCR 推理配置  
- `voices.npz` - TTS 语音参数（较小，已包含）

---

## 📁 文件清单

下载完成后，`models` 文件夹应包含以下文件：

```
models/
├── inference.onnx              # 80.59 MB - OCR 检测模型
├── kitten_tts_nano_v0_1.onnx  # 22.74 MB - TTS 语音模型
├── config.json                 # 0.00 MB - OCR 配置
├── inference.yml               # 0.14 MB - 推理配置
└── voices.npz                  # 0.01 MB - 语音参数
```

**总大小：** 约 103.48 MB

---

## ✅ 验证安装

下载完成后，运行以下命令验证文件完整性：

### Windows PowerShell

```powershell
cd models
Get-ChildItem -File | Select-Object Name, @{Name='SizeMB';Expression={[math]::Round($_.Length/1MB, 2)}}
```

**预期输出：**
```
Name                      SizeMB
----                      ------
config.json                 0.00
inference.onnx             80.59
inference.yml               0.14
kitten_tts_nano_v0_1.onnx  22.74
voices.npz                  0.01
```

### Linux / macOS

```bash
cd models
ls -lh
```

---

## ⚙️ 配置模型路径

### 默认路径

模型文件应放置在以下位置：

```
项目根目录/
├── cidian-cpp/           # 源代码
└── models/               # 模型文件（与 cidian-cpp 同级）
    ├── inference.onnx
    └── kitten_tts_nano_v0_1.onnx
```

程序会自动从 `../models/` 相对路径加载模型。

### 自定义路径（避免打包错误）

如果你希望将模型文件放在其他位置，或者在打包时避免路径问题，需要修改 `CMakeLists.txt`：

**修改位置：** `cidian-cpp/CMakeLists.txt` 第 **166-171** 行

```cmake
# 原代码：
# 复制models文件夹到输出目录
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/../models"
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>/models"
)
```

**修改为你的模型路径：**

```cmake
# 修改为自定义路径
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "C:/your/custom/path/models"              # ← 改成你的路径
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>/models"
)
```

或者**注释掉这段代码**，手动复制模型文件到 `build/bin/Release/models/` 目录：

```cmake
# 注释掉自动复制（手动管理模型文件）
# add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_directory
#     "${CMAKE_SOURCE_DIR}/../models"
#     "$<TARGET_FILE_DIR:${PROJECT_NAME}>/models"
# )
```

### 运行时配置

你也可以在 `user_config.json` 中指定模型路径（如果程序支持）：

```json
{
  "model_path": "C:/path/to/your/models",
  "ocr_model": "inference.onnx",
  "tts_model": "kitten_tts_nano_v0_1.onnx"
}
```

---

## 🚫 无需模型也能使用

如果你不想下载模型文件，程序仍然可以正常运行！

**替代方案：**
- **OCR**：使用 Windows 10/11 自带的 OCR API（需要系统支持）
- **TTS**：使用 Edge TTS 在线服务或 Windows SAPI

在 `user_config.json` 中配置：

```json
{
  "ocr_engine": "windows",    // 使用 Windows OCR
  "tts_engine": "edge"        // 使用 Edge TTS
}
```

---

## 📊 模型详细信息

### OCR 模型

- **名称**：DBNet + ProxylessNAS
- **用途**：文字检测与识别
- **支持语言**：中文、英文
- **输入**：800x800 RGB 图像
- **输出**：文字区域坐标 + 识别文本
- **许可证**：Apache License 2.0
- **论文**：[Real-time Scene Text Detection with Differentiable Binarization](https://arxiv.org/pdf/1911.08947.pdf)

### TTS 模型

- **名称**：Kitten TTS Nano v0.1
- **用途**：文本转语音
- **支持语言**：中文、英文
- **采样率**：16kHz
- **音质**：自然流畅，适合教育场景
- **延迟**：< 100ms（实时合成）

---

## ❓ 常见问题

### Q: 模型文件下载很慢怎么办？
A: 建议使用网盘下载方式，或者使用下载工具（如 IDM、迅雷）加速。

### Q: 下载的模型文件损坏怎么办？
A: 检查文件大小是否与上面列出的一致。如果不一致，请重新下载。

### Q: 可以使用其他 OCR/TTS 模型吗？
A: 理论上可以，但需要修改代码以适配不同的模型格式和接口。

### Q: 模型文件可以商用吗？
A: OCR 模型采用 Apache License 2.0，允许商用。TTS 模型请查看其具体许可证。

### Q: 为什么不提供网盘下载？
A: 为了保证模型来源的安全性和可靠性，建议直接从官方渠道（达摩院 ModelScope）下载。官方渠道下载速度快，且能保证模型文件的完整性和安全性。

### Q: 为什么不把模型上传到 GitHub？
A: GitHub 对单个文件有 100MB 的限制，且大文件会使仓库克隆变慢。使用 Git LFS 也会增加复杂度。从官方下载更安全可靠。

---

## 📞 需要帮助？

如果你在下载或配置模型时遇到问题，欢迎：

- 📧 发送邮件：zjf20110511@qq.com
- 💬 提交 Issue：[GitHub Issues](https://github.com/yourusername/cidian-cpp/issues)
- 📖 查看主 README：[README.md](README.md)

---

<div align="center">

**感谢使用辞典！** 🎉

Made with ❤️ by 占俊凡 (15岁初三生)

</div>

