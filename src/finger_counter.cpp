#include "finger_counter.h"
#include <algorithm>

FingerCounter::FingerCounter()
    : m_originalFingersCount(0)
    , m_shortDelayFingersCount(0)
    , m_shortDelayFingersMove(0.0f)
    , m_longDelayFingersCount(0)
    , m_longDelayFingersMove(0.0f) {
}

FingerCounter::FingerCountResult FingerCounter::CountMovingFingers(
    const TouchpadContact* contacts, size_t count,
    bool areContactsIdsCommons, float longestDist2D,
    bool hasFingersReleased) {

    FingerCountResult result = {};

    // 如果联系人ID不匹配或手指释放，重置计数器
    if (!areContactsIdsCommons && (count <= 1 || hasFingersReleased)) {
        m_originalFingersCount = 0;
    }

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

    // 只累积大于1像素的移动
    if (adjustedDist >= 1.0f) {
        m_shortDelayFingersMove += adjustedDist;
        m_longDelayFingersMove += adjustedDist;
    }

    // 短期移动阈值检测（用于停止检测）
    const float SHORT_THRESHOLD = 15.0f; // 对应C#的ThreeFingerDragStopThreshold
    if (m_shortDelayFingersMove >= SHORT_THRESHOLD) {
        m_shortDelayFingersCount = static_cast<int>(count);
        m_shortDelayFingersMove = 0.0f;
    }

    // 长期移动阈值检测（用于开始检测）
    const float LONG_THRESHOLD = 30.0f; // 对应C#的ThreeFingerDragStartThreshold
    if (m_longDelayFingersMove > LONG_THRESHOLD) {
        m_longDelayFingersCount = static_cast<int>(count);
        m_longDelayFingersMove = 0.0f;

        // 只有在原始手指数小于等于1时才更新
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

bool FingerCounter::AreContactsIdsCommons(const TouchpadContact* contacts1, size_t count1,
                                         const TouchpadContact* contacts2, size_t count2) {
    // 严格检查：长度必须相同且所有ID都匹配
    if (count1 != count2) {
        return false;
    }

    if (count1 == 0) {
        return true; // 两个空列表被认为是匹配的
    }

    // 计算匹配的联系人ID数量
    int matchCount = 0;
    for (size_t i = 0; i < count2; ++i) {
        for (size_t j = 0; j < count1; ++j) {
            if (contacts2[i].id == contacts1[j].id) {
                matchCount++;
                break;
            }
        }
    }

    // 所有联系人ID都必须匹配
    return matchCount == static_cast<int>(count2);
}