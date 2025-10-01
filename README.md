# MouseLikeTouchPadCpp

一个为 Windows 精密触摸板带来类鼠标功能的 C++ 实现，从三指拖拽手势开始。

简体中文 | [English](README_en.md)

## 🎯 项目愿景

本项目旨在为 Windows 精密触摸板创造全面的类鼠标体验，实现高级手势控制，让触摸板交互像使用传统鼠标一样直观和强大。

### 当前功能

- ✅ **三指拖拽**：流畅可靠的三指拖拽手势实现
- ✅ **高级平滑算法**：精密的轨迹平滑算法，实现自然的光标移动
- ✅ **触摸隔离系统**：新触摸需要稳定 40ms 后才参与计算，防止意外触发
- ✅ **累积距离检测**：使用累积移动距离进行可靠的手势识别
- ✅ **实时 HID 处理**：直接集成 Windows Raw Input API，实现低延迟响应

### 计划功能

- 🔄 **左/右键手势**：点击和轻敲手势识别
- 🔄 **滚动手势**：双指滚动和惯性滚动
- 🔄 **多指手势**：四指和五指桌面导航
- 🔄 **自定义设置**：用户可配置的手势灵敏度和行为
- 🔄 **配置文件管理**：针对不同应用的手势配置文件

## 🚀 快速开始

### 系统要求

- Windows 10/11 配备精密触摸板
- MinGW-w64 或 Visual Studio 2019+
- CMake 3.16+（可选，用于 CMake 构建）

### 从源码构建

#### 方法一：直接使用 MinGW

```bash
# 克隆仓库
git clone <your-repo-url>
cd MouseLikeTouchPadCpp

# 创建构建目录
mkdir build

# 编译
g++ -std=c++17 -Iinclude -O2 -DWIN32_LEAN_AND_MEAN -DUNICODE -D_UNICODE src/*.cpp -o build/MouseLikeTouchPadCpp.exe -luser32 -lshell32 -lcomctl32 -ladvapi32 -lhid -lsetupapi -static-libgcc -static-libstdc++
```

#### 方法二：使用 CMake

```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

### 安装使用

1. 运行编译后的可执行文件 `MouseLikeTouchPadCpp.exe`
2. 应用程序将在系统托盘中运行
3. 右键点击托盘图标可访问设置和控制选项

## 🛠️ 技术架构

### 核心组件

#### HID 处理层 (`touchpad_helper.cpp`)
- **Raw Input 处理**：直接集成 Windows Raw Input API
- **HID 报告解析**：完整的精密触摸板 HID 报告分析
- **触摸跟踪**：实时手指触摸检测和跟踪

#### 手势识别 (`three_finger_drag.cpp`)
- **累积距离算法**：实现与原版 C# 项目相同的算法
- **状态管理**：健壮的手势启动和终止状态跟踪
- **定时器清理**：可配置超时时间的自动手势清理

#### 距离管理 (`distance_manager.cpp`)
- **触摸隔离系统**：新触摸需要 40ms 稳定期
- **可信触摸跟踪**：只有稳定的触摸参与距离计算
- **高级平滑**：多层平滑算法实现自然光标移动

#### 手指计数 (`finger_counter.cpp`)
- **阈值检测**：手势开始（30px）和停止（15px）的独立阈值
- **移动平均跟踪**：随时间累积移动距离
- **状态持久化**：在触摸变化时维护手势状态

### 算法详解

本项目实现了与原版 [ThreeFingerDragOnWindows](https://github.com/ClementGre/ThreeFingerDragOnWindows) C# 项目完全相同的算法：

1. **触摸隔离**：新手指触摸必须保持稳定 40ms 后才能参与手势检测
2. **累积距离**：随时间累积移动而不是使用瞬时距离测量
3. **双阈值系统**：手势开始（累积 30px）和停止（累积 15px）的不同阈值
4. **基于 ID 的跟踪**：严格的手指 ID 匹配确保手势连续性

## 📁 项目结构

```
MouseLikeTouchPadCpp/
├── include/           # 头文件
│   ├── common.h       # 通用数据结构
│   ├── touchpad_helper.h
│   ├── three_finger_drag.h
│   ├── distance_manager.h
│   ├── finger_counter.h
│   ├── mouse_operations.h
│   ├── config_manager.h
│   ├── system_tray.h
│   ├── logger.h
│   └── hid_api.h      # HID API 声明
├── src/               # 源文件
│   ├── main.cpp       # 应用程序入口点
│   ├── touchpad_helper.cpp
│   ├── three_finger_drag.cpp
│   ├── distance_manager.cpp
│   ├── finger_counter.cpp
│   ├── mouse_operations.cpp
│   ├── config_manager.cpp
│   ├── system_tray.cpp
│   └── logger.cpp
├── config/            # 配置文件
│   └── app_config.ini # 应用程序设置
├── build/             # 构建输出（被 git 忽略）
├── CMakeLists.txt     # CMake 构建配置
├── README.md          # 英文文档
├── README_zh.md       # 本文件
└── LICENSE            # 项目许可证
```

## ⚙️ 配置说明

应用程序使用位于 `config/app_config.ini` 的 INI 配置文件：

```ini
[ThreeFingerDrag]
Enabled=true
CursorMove=true
CursorSpeed=2.0
CursorAcceleration=1.0
CursorAveraging=2
MaxFingerMoveDistance=100.0
ReleaseDelay=200
AllowReleaseAndRestart=true
```

### 配置选项说明

- **Enabled**：启用/禁用三指拖拽功能
- **CursorMove**：允许拖拽过程中的光标移动
- **CursorSpeed**：移动速度倍数（默认：2.0）
- **CursorAcceleration**：加速度曲线强度（默认：1.0）
- **CursorAveraging**：平滑采样数量（默认：2）
- **MaxFingerMoveDistance**：允许的最大手指移动距离
- **ReleaseDelay**：手指停止移动后释放拖拽的延迟（毫秒）
- **AllowReleaseAndRestart**：允许短暂暂停后重新开始拖拽

## 🔍 故障排除

### 常见问题

1. **手势无法检测**
   - 确保您的设备配备精密触摸板
   - 检查应用程序是否以足够权限运行
   - 验证触摸板驱动程序是否为最新版本

2. **移动不平滑或有颠簸**
   - 调整 `CursorAveraging` 设置（更高的值 = 更平滑）
   - 修改 `CursorSpeed` 以获得不同的响应性
   - 检查系统性能并关闭资源密集型应用程序

3. **编译错误**
   - 确保链接所有必需的库：`user32`、`shell32`、`hid`、`setupapi`
   - 验证 MinGW 版本支持 C++17
   - 检查 Windows SDK 是否正确安装

### 调试日志

应用程序输出详细的日志以帮助诊断问题：

```
TFD: ID: 0 x,y: 500,400, ID: 1 x,y: 600,500, ID: 2 x,y: 700,600 | 15
    fingers: 3, original: 3, moving: 3/3, dist: 25.5
    START DRAG, click down
```

## 🤝 参与贡献

欢迎贡献！改进方向包括：

- 其他手势实现
- 性能优化
- 跨平台支持
- UI/UX 改进
- 测试覆盖率

### 开发指南

1. 遵循现有的代码风格和结构
2. 为复杂算法添加适当的注释
3. 为新功能包含相关测试
4. 为 API 更改更新文档

详细的贡献指南请参见 [CONTRIBUTING_zh.md](CONTRIBUTING_zh.md)。

## 📚 参考资料

本项目受以下项目启发并实现了其算法：

- [ThreeFingerDragOnWindows](https://github.com/ClementGre/ThreeFingerDragOnWindows) - 原版 C# 实现
- [Windows Raw Input API 文档](https://docs.microsoft.com/zh-cn/windows/win32/inputdev/raw-input)
- [HID 使用表](https://usb.org/sites/default/files/hut1_22.pdf) - USB HID 规范

## 📄 许可证

本项目采用 MIT 许可证 - 详情请参见 [LICENSE](LICENSE) 文件。

## 🙏 致谢

- ClementGre 提供的原版 C# 实现和算法设计
- Windows HID API 文档和社区示例
- MinGW-w64 项目提供编译工具链

---

**注意**：本项目目前正在积极开发中。三指拖拽功能已完全实现并稳定运行。更多类鼠标功能计划在未来版本中发布。

## 🌟 特色亮点

### 为什么选择这个项目？

1. **完全开源**：MIT 许可证，可自由使用和修改
2. **高性能**：低延迟、低 CPU 占用的实时处理
3. **算法精准**：与经过验证的 C# 项目算法完全一致
4. **模块化设计**：易于扩展和维护的代码结构
5. **用户友好**：简单的配置文件和系统托盘集成

### 技术优势

- **零学习成本**：如果您已经习惯了原版 C# 项目，这个 C++ 版本提供完全相同的用户体验
- **更好的性能**：C++ 实现提供更低的资源占用和更快的响应速度
- **更好的兼容性**：静态链接确保在不同 Windows 系统上的兼容性
- **可扩展性**：为未来的手势功能奠定了坚实的基础

立即试用，体验丝滑的三指拖拽功能！🚀