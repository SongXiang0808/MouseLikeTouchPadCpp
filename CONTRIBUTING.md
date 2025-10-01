# 参与 MouseLikeTouchPadCpp 项目贡献

感谢您对 MouseLikeTouchPadCpp 项目的贡献兴趣！本文档为贡献者提供指南和信息。

简体中文 | [English](CONTRIBUTING_en.md)

## 🎯 项目目标

- 为 Windows 精密触摸板创造全面的类鼠标体验
- 保持高性能和低延迟
- 提供流畅自然的手势识别
- 支持可定制的用户体验

## 🛠️ 开发环境设置

### 系统要求

- Windows 10/11 开发环境
- MinGW-w64 或 Visual Studio 2019+
- CMake 3.16+（推荐）
- Git 版本控制工具

### 设置开发环境

1. **克隆仓库**
   ```bash
   git clone <your-repo-url>
   cd MouseLikeTouchPadCpp
   ```

2. **构建项目**
   ```bash
   mkdir build && cd build
   cmake ..
   cmake --build . --config Release
   ```

3. **运行测试**（可用时）
   ```bash
   ctest
   ```

## 📝 编码规范

### 代码风格

- **缩进**：4个空格（不使用制表符）
- **命名约定**：
  - 类名：`PascalCase`（例如：`TouchpadHelper`）
  - 函数/方法：`PascalCase`（例如：`ProcessRawInput`）
  - 变量：`camelCase`（例如：`contactId`）
  - 成员变量：`m_camelCase`（例如：`m_isDragging`）
  - 常量：`UPPER_SNAKE_CASE`（例如：`RELEASE_FINGERS_THRESHOLD_MS`）

- **文件组织**：
  - 头文件放在 `include/` 目录
  - 源文件放在 `src/` 目录
  - 每个类一个文件对（`.h` 和 `.cpp`）

### 文档要求

- 为复杂算法使用清晰、描述性的注释
- 使用 Doxygen 风格的注释记录公共 API
- 为非显而易见的代码段包含内联注释
- 对于重大更改要更新 README.md

### 代码风格示例

```cpp
class TouchpadHelper {
public:
    // 函数功能的简要描述
    bool ProcessRawInput(WPARAM wParam, LPARAM lParam);

private:
    bool m_isInitialized;
    static const int BUFFER_SIZE = 1024;
};

bool TouchpadHelper::ProcessRawInput(WPARAM wParam, LPARAM lParam) {
    // 获取原始输入数据的大小
    UINT dataSize = 0;
    GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT,
                   nullptr, &dataSize, sizeof(RAWINPUTHEADER));

    // 处理输入...
    return true;
}
```

## 🔍 贡献领域

### 高优先级

1. **额外手势实现**
   - 带惯性的双指滚动
   - 点击检测
   - 右键手势
   - 四/五指桌面导航

2. **性能优化**
   - 减少空闲时的 CPU 使用
   - 优化 HID 解析算法
   - 内存使用改进

3. **用户体验**
   - 配置 GUI 界面
   - 系统托盘改进
   - 更好的错误处理和用户反馈

### 中等优先级

1. **测试框架**
   - 核心算法的单元测试
   - 集成测试
   - 性能基准测试

2. **跨平台支持**
   - Linux 支持调研
   - macOS 兼容性研究

3. **高级功能**
   - 应用程序特定的手势配置文件
   - 手势适应性的机器学习
   - 手势录制和回放

## 🐛 错误报告

报告错误时，请包含：

1. **环境信息**：
   - Windows 版本
   - 触摸板硬件/驱动程序
   - 应用程序版本

2. **复现步骤**：
   - 清晰的编号步骤
   - 预期行为与实际行为对比
   - 截图/视频（如适用）

3. **调试信息**：
   - 相关日志输出
   - 配置文件内容
   - 系统规格

## 💡 功能请求

对于功能请求，请提供：

1. **用例描述**：这解决了什么问题？
2. **建议方案**：应该如何工作？
3. **考虑的替代方案**：考虑了哪些其他方法？
4. **实现注意事项**：任何技术考虑因素

## 🔄 拉取请求流程

1. **分叉并创建分支**
   ```bash
   git checkout -b feature/your-feature-name
   ```

2. **进行更改**
   - 遵循编码标准
   - 如适用，添加测试
   - 更新文档

3. **测试您的更改**
   - 确保所有现有功能正常工作
   - 测试边缘情况
   - 验证性能影响

4. **提交拉取请求**
   - 使用描述性标题和说明
   - 引用任何相关问题
   - 对于 UI 更改包含截图

### 拉取请求检查列表

- [ ] 代码遵循项目风格指南
- [ ] 完成自我审查
- [ ] 为复杂代码添加注释
- [ ] 文档已更新
- [ ] 测试已添加/更新（如适用）
- [ ] 没有新的编译器警告
- [ ] 功能在目标硬件上测试过

## 🧪 测试指南

### 手动测试

- 在不同触摸板硬件上测试（如可能）
- 验证手势识别准确性
- 检查各种负载条件下的性能
- 测试配置更改

### 自动化测试

- 为纯函数编写单元测试
- 为可测试组件模拟 Windows API
- 为手势算法使用基于属性的测试

## 📚 理解代码库

### 关键组件

1. **HID 处理**（`touchpad_helper.cpp`）
   - 原始 Windows HID 输入处理
   - 联系人解析和验证

2. **手势识别**（`three_finger_drag.cpp`）
   - 手势检测状态机
   - 时序和阈值管理

3. **距离计算**（`distance_manager.cpp`）
   - 联系人隔离系统
   - 移动距离累积

4. **鼠标操作**（`mouse_operations.cpp`）
   - Windows SendInput API 集成
   - 光标移动和点击

### 算法流程

```
原始 HID 输入 → 联系人解析 → 隔离检查 → 距离计算 →
手势识别 → 状态管理 → 鼠标操作
```

## 📞 获取帮助

- **问题**：打开带有"question"标签的 GitHub issue
- **讨论**：使用 GitHub Discussions 进行一般话题
- **实时帮助**：检查是否有 Discord/聊天社区

## 🎉 认可

贡献者将会：
- 在 README.md 致谢部分列出
- 在发布说明中标记其贡献
- 被邀请为项目方向提供意见

## 🌏 本地化支持

我们欢迎帮助项目国际化：

- 翻译文档到其他语言
- 添加多语言 UI 支持
- 本地化错误消息和用户界面

### 支持的语言

- 英文（默认）
- 简体中文
- 其他语言（欢迎贡献）

## 🔧 开发工具推荐

### IDE 和编辑器

- **Visual Studio Code**：推荐用于跨平台开发
- **Visual Studio Community**：Windows 上的完整 IDE
- **CLion**：JetBrains 的 C++ IDE
- **Qt Creator**：轻量级且功能强大

### 调试工具

- **GDB**：命令行调试器
- **Visual Studio Debugger**：图形化调试
- **Process Monitor**：Windows 系统监控
- **DebugView**：实时日志查看

### 性能分析

- **Visual Studio Profiler**：内置性能分析
- **Intel VTune**：高级性能分析
- **PerfView**：Windows 性能工具

## 📊 代码质量

### 静态分析

- 使用 clang-tidy 进行代码检查
- 启用编译器警告（-Wall -Wextra）
- 定期运行静态分析工具

### 代码审查

- 所有拉取请求都需要代码审查
- 关注算法正确性和性能影响
- 检查内存泄漏和资源管理

感谢您对 MouseLikeTouchPadCpp 项目的贡献！🚀