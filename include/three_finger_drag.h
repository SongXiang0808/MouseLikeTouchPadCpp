/**
 * @file three_finger_drag.h
 * @brief 三指拖拽功能实现
 * @author MouseLikeTouchPadCpp Project
 */

#pragma once

#include "common.h"
#include <memory>

// 前向声明
class DistanceManager;
class FingerCounter;

/**
 * @brief 三指拖拽类，实现触摸板三指拖拽功能
 *
 * 该类负责：
 * - 检测三指触摸手势并触发拖拽操作
 * - 平滑处理光标移动，提供流畅的拖拽体验
 * - 管理拖拽状态和延迟释放机制
 * - 协调距离管理器和手指计数器进行手势识别
 */
class ThreeFingerDrag {
public:
    static const int RELEASE_FINGERS_THRESHOLD_MS = 40;  // 手指释放延迟阈值（毫秒）

    /**
     * @brief 构造函数，初始化三指拖拽管理器
     */
    ThreeFingerDrag();

    /**
     * @brief 析构函数，清理资源
     */
    ~ThreeFingerDrag();

    /**
     * @brief 处理触摸板触摸点事件
     * @param contacts 触摸点数组指针
     * @param count 触摸点数量
     * @param elapsed 自上次事件以来经过的时间（毫秒）
     */
    void OnTouchpadContact(const TouchpadContact* contacts, size_t count, long long elapsed);

private:
    std::unique_ptr<DistanceManager> m_distanceManager;  // 距离管理器，用于计算触摸点移动距离
    std::unique_ptr<FingerCounter> m_fingerCounter;      // 手指计数器，用于识别移动手指数量
    bool m_isDragging;                                   // 当前是否处于拖拽状态

    // 定时器功能相关
    void* m_dragEndTimer;  // Windows定时器句柄，用于延迟释放拖拽

    // 平滑光标移动的平均值变量
    float m_averagingX;     // X方向平均值累加器
    float m_averagingY;     // Y方向平均值累加器
    int m_averagingCount;   // 平均值采样计数

    /**
     * @brief 定时器超时回调，用于延迟释放拖拽
     */
    void OnTimerElapsed();

    /**
     * @brief 停止拖拽操作，释放鼠标左键
     */
    void StopDrag();

    /**
     * @brief 获取拖拽释放延迟时间
     * @return 延迟时间（毫秒）
     */
    int GetReleaseDelay();

    /**
     * @brief Windows定时器静态回调函数
     * @param hwnd 窗口句柄
     * @param uMsg 消息类型
     * @param idEvent 定时器ID
     * @param dwTime 系统时间
     */
    static void CALLBACK TimerCallback(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime);
};