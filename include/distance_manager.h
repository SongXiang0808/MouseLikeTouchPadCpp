/**
 * @file distance_manager.h
 * @brief 触摸点距离计算管理器
 * @author MouseLikeTouchPadCpp Project
 */

#pragma once

#include "common.h"
#include <vector>
#include <map>
#include <chrono>

/**
 * @brief 距离管理器类，负责计算触摸点移动距离
 *
 * 该类负责：
 * - 追踪触摸点的移动距离并找出移动距离最长的触摸点
 * - 实现隔离系统，防止新触摸点立即参与计算（避免误触）
 * - 应用速度和加速度曲线，提供更自然的光标移动体验
 * - 管理可信触摸点列表，确保计算的准确性
 */
class DistanceManager {
public:
    /**
     * @brief 距离计算结果结构
     */
    struct DistanceResult {
        int longestContactId;      // 移动距离最长的触摸点ID
        Point longestDistDelta;    // 该触摸点的位移向量（delta）
        float longestDist2D;       // 二维平面上的移动距离
    };

    /**
     * @brief 计算所有触摸点中移动距离最长的触摸点
     * @param oldContacts 上一帧的触摸点数组
     * @param oldCount 上一帧的触摸点数量
     * @param contacts 当前帧的触摸点数组
     * @param count 当前帧的触摸点数量
     * @param hasFingersReleased 是否有手指被释放
     * @return DistanceResult 包含最长距离触摸点的信息
     */
    DistanceResult GetLongestDist2D(const TouchpadContact* oldContacts, size_t oldCount,
                                   const TouchpadContact* contacts, size_t count,
                                   bool hasFingersReleased);

    /**
     * @brief 应用速度和加速度曲线到位移向量
     * @param delta 原始位移向量
     * @param elapsed 经过的时间（毫秒）
     * @return Point 应用速度和加速度后的位移向量
     */
    static Point ApplySpeedAndAcc(const Point& delta, int elapsed);

private:
    // 隔离系统：新触摸点需要等待40ms后才能参与距离计算，防止误触
    std::map<int, long long> m_quarantineContacts;  // 隔离触摸点映射：触摸点ID -> 首次出现时间戳
    std::vector<int> m_trustedContacts;             // 可信触摸点ID列表

    /**
     * @brief 获取当前系统时间（毫秒）
     * @return long long 当前时间戳（毫秒）
     */
    long long GetCurrentTimeMs() const;
};