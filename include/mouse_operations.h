/**
 * @file mouse_operations.h
 * @brief 鼠标操作封装头文件
 * @author MouseLikeTouchPad项目组
 *
 * 提供鼠标光标控制和鼠标事件模拟的高级接口，支持精确的亚像素级光标移动
 */

#pragma once

#include "common.h"

/**
 * @brief 鼠标按键枚举
 *
 * 定义支持的鼠标按键类型，用于指定点击和拖拽操作使用的按键
 */
enum class MouseButton {
    Left,   ///< 鼠标左键
    Right,  ///< 鼠标右键
    Middle  ///< 鼠标中键
};

/**
 * @brief 鼠标操作类
 *
 * 封装Windows平台的鼠标操作API，提供以下功能：
 * - 光标位置的获取和设置
 * - 支持亚像素精度的光标移动（累积小数部分）
 * - 鼠标按键的按下、释放和点击操作
 * - 三指拖拽手势的鼠标事件模拟
 *
 * 所有方法均为静态方法，无需实例化即可使用
 */
class MouseOperations {
public:
    /**
     * @brief 获取当前光标位置
     * @return 光标的屏幕坐标（Point结构体）
     */
    static Point GetCursorPosition();

    /**
     * @brief 相对移动光标位置（支持亚像素精度）
     * @param x X轴方向的移动距离（可以是小数，小数部分会累积）
     * @param y Y轴方向的移动距离（可以是小数，小数部分会累积）
     *
     * 该方法支持亚像素精度移动，小数部分会累积到静态变量中，
     * 当累积值超过1像素时才会执行实际的光标移动
     */
    static void ShiftCursorPosition(float x, float y);

    /**
     * @brief 设置光标的绝对位置
     * @param x 目标X坐标
     * @param y 目标Y坐标
     */
    static void SetCursorPosition(float x, float y);

    /**
     * @brief 发送鼠标点击事件
     * @param mouseEventFlag Windows鼠标事件标志（如MOUSEEVENTF_LEFTDOWN）
     *
     * 直接发送Windows定义的鼠标事件标志到系统
     */
    static void MouseClick(int mouseEventFlag);

    /**
     * @brief 模拟三指拖拽的鼠标按下事件
     * @param button 要按下的鼠标按键类型，默认为左键
     *
     * 发送指定按键的按下事件，用于开始拖拽操作
     */
    static void ThreeFingersDragMouseDown(MouseButton button = MouseButton::Left);

    /**
     * @brief 模拟三指拖拽的鼠标释放事件
     * @param button 要释放的鼠标按键类型，默认为左键
     *
     * 发送指定按键的释放事件，用于结束拖拽操作
     */
    static void ThreeFingersDragMouseUp(MouseButton button = MouseButton::Left);

private:
    static float s_decimalX; ///< X轴方向累积的小数部分（用于亚像素精度）
    static float s_decimalY; ///< Y轴方向累积的小数部分（用于亚像素精度）

    /**
     * @brief 执行实际的鼠标移动操作
     * @param dx X轴方向的整数位移
     * @param dy Y轴方向的整数位移
     *
     * 内部方法，调用Windows API执行光标的相对移动
     */
    static void MoveMouse(int dx, int dy);
};