/**
 * @file finger_counter.cpp
 * @brief 手指计数器实现，负责检测和计数触摸板上移动的手指
 * @author Three Finger Drag C++ Team
 *
 * 主要功能：
 * 1. 统计当前触摸板上的手指数量
 * 2. 通过移动距离阈值判断手指是否在移动
 * 3. 实现短期和长期的移动检测机制
 * 4. 检测触摸点ID的连续性
 */

#include "finger_counter.h"
#include <algorithm>

/**
 * @brief 构造函数
 * 初始化所有计数器和累积移动距离为0
 */
FingerCounter::FingerCounter()
    : m_originalFingersCount(0)
    , m_shortDelayFingersCount(0)
    , m_shortDelayFingersMove(0.0f)
    , m_longDelayFingersCount(0)
    , m_longDelayFingersMove(0.0f) {
}

/**
 * @brief 计数移动中的手指
 * @param contacts 当前帧的触摸点数组
 * @param count 触摸点数量
 * @param areContactsIdsCommons 当前帧和上一帧的触摸点ID是否匹配
 * @param longestDist2D 最长的移动距离
 * @param hasFingersReleased 是否有手指释放
 * @return FingerCountResult 包含各种手指计数结果
 *
 * 使用双阈值机制：
 * - 短期阈值（15像素）：用于停止检测
 * - 长期阈值（30像素）：用于开始检测
 * 这种设计提供了更好的稳定性和响应性
 */
FingerCounter::FingerCountResult FingerCounter::CountMovingFingers(
    const TouchpadContact* contacts, size_t count,
    bool areContactsIdsCommons, float longestDist2D,
    bool hasFingersReleased) {

    FingerCountResult result = {};

    // 如果触摸点ID不匹配或手指释放，重置原始手指计数
    if (!areContactsIdsCommons && (count <= 1 || hasFingersReleased)) {
        m_originalFingersCount = 0;
    }

    // 如果触摸点ID不连续或手指释放，清空累积移动并返回当前状态
    if (!areContactsIdsCommons || hasFingersReleased) {
        m_shortDelayFingersMove = 0.0f;
        m_longDelayFingersMove = 0.0f;
        result.fingersCount = 0;
        result.shortDelayMovingFingersCount = m_shortDelayFingersCount;
        result.longDelayMovingFingersCount = m_longDelayFingersCount;
        result.originalFingersCount = m_originalFingersCount;
        return result;
    }

    // 应用速度调整（简化版本，原版有复杂的速度计算）
    float adjustedDist = longestDist2D * 2.0f; // 简化的速度调整

    // 只累积大于1像素的移动，过滤掉微小抖动
    if (adjustedDist >= 1.0f) {
        m_shortDelayFingersMove += adjustedDist;
        m_longDelayFingersMove += adjustedDist;
    }

    // 短期移动阈值检测（用于停止检测）
    // 当累积移动达到此阈值时，更新短期手指计数
    const float SHORT_THRESHOLD = 15.0f; // 对应C#的ThreeFingerDragStopThreshold
    if (m_shortDelayFingersMove >= SHORT_THRESHOLD) {
        m_shortDelayFingersCount = static_cast<int>(count);
        m_shortDelayFingersMove = 0.0f; // 重置累积距离
    }

    // 长期移动阈值检测（用于开始检测）
    // 需要更多的移动才能确认拖拽开始，提高稳定性
    const float LONG_THRESHOLD = 30.0f; // 对应C#的ThreeFingerDragStartThreshold
    if (m_longDelayFingersMove > LONG_THRESHOLD) {
        m_longDelayFingersCount = static_cast<int>(count);
        m_longDelayFingersMove = 0.0f; // 重置累积距离

        // 只有在原始手指数小于等于1时才更新
        // 这确保了只在拖拽刚开始时记录手指数
        if (m_originalFingersCount <= 1) {
            m_originalFingersCount = static_cast<int>(count);
        }
    }

    result.fingersCount = static_cast<int>(count);
    result.shortDelayMovingFingersCount = m_shortDelayFingersCount;
    result.longDelayMovingFingersCount = m_longDelayFingersCount;
    result.originalFingersCount = m_originalFingersCount;

    return result;
}

/**
 * @brief 检查两组触摸点的ID是否完全匹配
 * @param contacts1 第一组触摸点数组
 * @param count1 第一组触摸点数量
 * @param contacts2 第二组触摸点数组
 * @param count2 第二组触摸点数量
 * @return bool 如果两组触摸点的ID完全匹配返回 true，否则返回 false
 *
 * 匹配规则：
 * 1. 两组触摸点数量必须相同
 * 2. 所有触摸点ID都必须能在另一组中找到对应的ID
 * 3. 空数组被认为是匹配的
 *
 * 这个方法用于判断触摸点集合是否连续，以便正确处理拖拽逻辑
 */
bool FingerCounter::AreContactsIdsCommons(const TouchpadContact* contacts1, size_t count1,
                                         const TouchpadContact* contacts2, size_t count2) {
    // 严格检查：长度必须相同且所有ID都匹配
    if (count1 != count2) {
        return false;
    }

    if (count1 == 0) {
        return true; // 两个空列表被认为是匹配的
    }

    // 计算匹配的触摸点ID数量
    int matchCount = 0;
    for (size_t i = 0; i < count2; ++i) {
        for (size_t j = 0; j < count1; ++j) {
            if (contacts2[i].id == contacts1[j].id) {
                matchCount++;
                break;
            }
        }
    }

    // 所有触摸点ID都必须匹配
    return matchCount == static_cast<int>(count2);
}