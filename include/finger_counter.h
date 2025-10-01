/**
 * @file finger_counter.h
 * @brief 移动手指数量统计器
 * @author MouseLikeTouchPadCpp Project
 */

#pragma once

#include "common.h"

/**
 * @brief 手指计数器类，负责统计移动手指的数量
 *
 * 该类负责：
 * - 统计当前移动的手指数量
 * - 使用短延迟和长延迟两种机制来平滑手指计数
 * - 防止手指数量的瞬时波动影响手势识别
 * - 判断触摸点ID集合是否保持不变
 */
class FingerCounter {
public:
    /**
     * @brief 构造函数，初始化手指计数器
     */
    FingerCounter();

    /**
     * @brief 手指计数结果结构
     */
    struct FingerCountResult {
        int fingersCount;                   // 最终的移动手指数量（综合考虑延迟）
        int shortDelayMovingFingersCount;   // 短延迟下的移动手指数量
        int longDelayMovingFingersCount;    // 长延迟下的移动手指数量
        int originalFingersCount;           // 原始的移动手指数量（未经延迟处理）
    };

    /**
     * @brief 统计移动的手指数量
     * @param contacts 当前触摸点数组
     * @param count 触摸点数量
     * @param areContactsIdsCommons 当前触摸点ID集合是否与上次相同
     * @param longestDist2D 移动距离最长的触摸点的距离值
     * @param hasFingersReleased 是否有手指被释放
     * @return FingerCountResult 包含不同延迟机制下的手指计数结果
     */
    FingerCountResult CountMovingFingers(const TouchpadContact* contacts, size_t count,
                                       bool areContactsIdsCommons, float longestDist2D,
                                       bool hasFingersReleased);

    /**
     * @brief 判断两个触摸点数组的ID集合是否相同
     * @param contacts1 第一个触摸点数组
     * @param count1 第一个数组的触摸点数量
     * @param contacts2 第二个触摸点数组
     * @param count2 第二个数组的触摸点数量
     * @return bool 如果两个数组包含相同的触摸点ID集合则返回true
     */
    static bool AreContactsIdsCommons(const TouchpadContact* contacts1, size_t count1,
                                     const TouchpadContact* contacts2, size_t count2);

private:
    int m_originalFingersCount;      // 原始手指数量（未经延迟平滑）
    int m_shortDelayFingersCount;    // 短延迟手指数量
    float m_shortDelayFingersMove;   // 短延迟累计移动距离
    int m_longDelayFingersCount;     // 长延迟手指数量
    float m_longDelayFingersMove;    // 长延迟累计移动距离
};