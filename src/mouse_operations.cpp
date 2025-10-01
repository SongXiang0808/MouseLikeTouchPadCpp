/**
 * @file mouse_operations.cpp
 * @brief 鼠标操作封装实现，提供鼠标移动和点击的底层接口
 * @author Three Finger Drag C++ Team
 *
 * 主要功能：
 * 1. 封装Windows SendInput API进行鼠标操作
 * 2. 提供亚像素精度的鼠标移动
 * 3. 支持左键、右键、中键的按下和释放
 * 4. 详细的日志记录
 */

#include "mouse_operations.h"
#include "logger.h"
#include <windows.h>
#include <iostream>

// 静态成员：用于保存小数部分，实现亚像素精度
float MouseOperations::s_decimalX = 0.0f;
float MouseOperations::s_decimalY = 0.0f;

// Windows API所需的结构体定义
struct MouseInputStruct {
    LONG dx;           // X轴位移
    LONG dy;           // Y轴位移
    DWORD mouseData;   // 鼠标数据（滚轮等）
    DWORD dwFlags;     // 鼠标事件标志
    DWORD time;        // 时间戳
    ULONG_PTR dwExtraInfo; // 额外信息
};

struct InputStructCustom {
    DWORD type;        // 输入类型
    union {
        MouseInputStruct mi;
    };
};

/**
 * @brief 获取当前光标位置
 * @return Point 光标的屏幕坐标
 */
Point MouseOperations::GetCursorPosition() {
    POINT point;
    if (GetCursorPos(&point)) {
        return Point(static_cast<float>(point.x), static_cast<float>(point.y));
    }
    return Point(0, 0);
}

/**
 * @brief 相对移动光标位置（支持亚像素精度）
 * @param x X轴位移（可以是小数）
 * @param y Y轴位移（可以是小数）
 *
 * 工作原理：
 * 1. 将新的位移加上之前累积的小数部分
 * 2. 提取整数部分用于实际移动
 * 3. 保存剩余的小数部分用于下次累积
 *
 * 这样可以确保即使每次移动的距离很小（小于1像素），
 * 经过多次累积后也能正确移动
 */
void MouseOperations::ShiftCursorPosition(float x, float y) {
    int intX = static_cast<int>(x + s_decimalX);
    int intY = static_cast<int>(y + s_decimalY);
    s_decimalX = x + s_decimalX - intX;
    s_decimalY = y + s_decimalY - intY;

    MoveMouse(intX, intY);
}

/**
 * @brief 设置光标到指定的绝对位置
 * @param x 目标X坐标
 * @param y 目标Y坐标
 *
 * 通过计算当前位置和目标位置的差值，
 * 使用相对移动来实现绝对定位
 */
void MouseOperations::SetCursorPosition(float x, float y) {
    int intX = static_cast<int>(x + s_decimalX);
    int intY = static_cast<int>(y + s_decimalY);
    s_decimalX = x + s_decimalX - intX;
    s_decimalY = y + s_decimalY - intY;
    Point point = GetCursorPosition();

    // 计算相对位移并移动
    MoveMouse(intX - static_cast<int>(point.x), intY - static_cast<int>(point.y));
}

/**
 * @brief 执行鼠标相对移动
 * @param dx X轴位移（像素）
 * @param dy Y轴位移（像素）
 *
 * 使用Windows SendInput API发送鼠标移动事件
 * 记录详细的调试信息和错误处理
 */
void MouseOperations::MoveMouse(int dx, int dy) {
    Logger::GetInstance().Log("MoveMouse called with dx=" + std::to_string(dx) + ", dy=" + std::to_string(dy));

    // 构建鼠标输入结构
    InputStructCustom input = {};
    input.type = INPUT_MOUSE;
    input.mi.dx = dx;
    input.mi.dy = dy;
    input.mi.dwFlags = MOUSEEVENTF_MOVE;

    // 发送输入事件
    UINT result = SendInput(1, reinterpret_cast<INPUT*>(&input), sizeof(InputStructCustom));
    if (result == 0) {
        DWORD error = GetLastError();
        Logger::GetInstance().Log("Failed to move the mouse. Error code: " + std::to_string(error));
    } else {
        Logger::GetInstance().Log("MoveMouse succeeded, sent " + std::to_string(result) + " input(s)");
    }
}

/**
 * @brief 执行鼠标点击事件
 * @param mouseEventFlag 鼠标事件标志（如 MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP 等）
 *
 * 通用的鼠标事件发送函数，可以发送按下、释放等各种鼠标事件
 */
void MouseOperations::MouseClick(int mouseEventFlag) {
    Logger::GetInstance().Log("MouseClick called with flag: " + std::to_string(mouseEventFlag));

    // 构建鼠标输入结构
    InputStructCustom input = {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = mouseEventFlag;

    // 发送输入事件
    UINT result = SendInput(1, reinterpret_cast<INPUT*>(&input), sizeof(InputStructCustom));
    if (result == 0) {
        DWORD error = GetLastError();
        Logger::GetInstance().Log("Failed to send mouse click. Error code: " + std::to_string(error));
    } else {
        Logger::GetInstance().Log("MouseClick succeeded, sent " + std::to_string(result) + " input(s)");
    }
}

/**
 * @brief 三指拖拽时按下鼠标按钮
 * @param button 要按下的鼠标按钮（左键、右键或中键）
 *
 * 根据配置的拖拽按钮，发送相应的按下事件
 */
void MouseOperations::ThreeFingersDragMouseDown(MouseButton button) {
    switch (button) {
    case MouseButton::Left:
        MouseClick(MOUSEEVENTF_LEFTDOWN);
        break;
    case MouseButton::Right:
        MouseClick(MOUSEEVENTF_RIGHTDOWN);
        break;
    case MouseButton::Middle:
        MouseClick(MOUSEEVENTF_MIDDLEDOWN);
        break;
    }
}

/**
 * @brief 三指拖拽时释放鼠标按钮
 * @param button 要释放的鼠标按钮（左键、右键或中键）
 *
 * 根据配置的拖拽按钮，发送相应的释放事件
 */
void MouseOperations::ThreeFingersDragMouseUp(MouseButton button) {
    switch (button) {
    case MouseButton::Left:
        MouseClick(MOUSEEVENTF_LEFTUP);
        break;
    case MouseButton::Right:
        MouseClick(MOUSEEVENTF_RIGHTUP);
        break;
    case MouseButton::Middle:
        MouseClick(MOUSEEVENTF_MIDDLEUP);
        break;
    }
}