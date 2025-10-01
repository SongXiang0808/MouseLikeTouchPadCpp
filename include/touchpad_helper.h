/**
 * @file touchpad_helper.h
 * @brief 触摸板HID输入处理辅助类
 * @author MouseLikeTouchPadCpp Project
 */

#pragma once

#include "common.h"
#include <functional>

/**
 * @brief 触摸板辅助类，负责处理Windows Raw Input API的HID数据
 *
 * 该类是单例模式，负责：
 * - 注册和处理触摸板的Raw Input消息
 * - 解析HID报告数据，提取触摸点信息
 * - 通过回调函数将触摸数据传递给上层处理模块
 */
class TouchpadHelper {
public:
    /**
     * @brief 触摸点回调函数类型定义
     * @param contacts 触摸点数组指针
     * @param count 触摸点数量
     * @param timestamp 时间戳（毫秒）
     */
    using ContactCallback = std::function<void(const TouchpadContact*, size_t, long long)>;

    /**
     * @brief 获取单例实例
     * @return TouchpadHelper实例引用
     */
    static TouchpadHelper& GetInstance();

    /**
     * @brief 初始化触摸板辅助类
     * @param hwnd 窗口句柄，用于接收Raw Input消息
     * @return 初始化成功返回true，失败返回false
     */
    bool Initialize(HWND hwnd);

    /**
     * @brief 关闭并清理资源
     */
    void Shutdown();

    /**
     * @brief 设置触摸点数据回调函数
     * @param callback 回调函数，当检测到触摸点变化时调用
     */
    void SetCallback(ContactCallback callback);

    /**
     * @brief 处理Raw Input消息
     * @param wParam Windows消息的wParam参数
     * @param lParam Windows消息的lParam参数，包含Raw Input数据
     * @return 处理成功返回true，失败返回false
     */
    bool ProcessRawInput(WPARAM wParam, LPARAM lParam);

    /**
     * @brief 检查系统是否存在触摸板设备
     * @return 存在触摸板返回true，否则返回false
     */
    static bool TouchpadExists();

private:
    TouchpadHelper() = default;
    ~TouchpadHelper() = default;

    ContactCallback m_callback;              // 触摸点数据回调函数
    HWND m_hwnd = nullptr;                   // 关联的窗口句柄
    TouchpadContact m_lastContacts[10];      // 上次的触摸点数据（最多10个触摸点）
    size_t m_lastContactCount = 0;           // 上次的触摸点数量
    long long m_lastTime = 0;                // 上次处理的时间戳
};