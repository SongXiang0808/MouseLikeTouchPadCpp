/**
 * @file distance_manager.cpp
 * @brief 距离管理器实现，计算触摸点移动距离并实现隔离机制
 * @author Three Finger Drag C++ Team
 *
 * 主要功能：
 * 1. 计算触摸点的2D移动距离
 * 2. 实现触摸点隔离系统，防止误触
 * 3. 应用速度和加速度算法
 */

#include "distance_manager.h"
#include <algorithm>
#include <cmath>
#include <vector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// 触摸点释放阈值时间（毫秒），对应原版C#的RELEASE_FINGERS_THRESHOLD_MS
// 新触摸点需要在隔离区停留至少这么长时间才能被信任
static const int RELEASE_FINGERS_THRESHOLD_MS = 40;

/**
 * @brief 获取移动距离最长的触摸点信息
 * @param oldContacts 上一帧的触摸点数组
 * @param oldCount 上一帧的触摸点数量
 * @param contacts 当前帧的触摸点数组
 * @param count 当前帧的触摸点数量
 * @param hasFingersReleased 是否有手指释放
 * @return DistanceResult 包含最长距离的触摸点ID、距离增量和2D距离
 *
 * 算法流程：
 * 1. 如果有手指释放，清空所有追踪状态
 * 2. 管理隔离系统：移除不存在的触摸点，处理新触摸点
 * 3. 计算可信触摸点的移动距离
 * 4. 返回移动距离最长的触摸点信息
 */
DistanceManager::DistanceResult DistanceManager::GetLongestDist2D(
    const TouchpadContact* oldContacts, size_t oldCount,
    const TouchpadContact* contacts, size_t count,
    bool hasFingersReleased) {

    DistanceResult result = {};
    result.longestContactId = 0;
    result.longestDistDelta = Point(0.0f, 0.0f);
    result.longestDist2D = 0.0f;

    if (hasFingersReleased) {
        // 手指释放时清空所有追踪状态
        m_quarantineContacts.clear();
        m_trustedContacts.clear();
        return result;
    }

    // === 隔离系统实现 ===

    // 1. 移除不再存在的触摸点
    // 清理已经离开触摸板的可信触摸点
    m_trustedContacts.erase(
        std::remove_if(m_trustedContacts.begin(), m_trustedContacts.end(),
            [contacts, count](int trustContactId) {
                for (size_t i = 0; i < count; ++i) {
                    if (contacts[i].id == trustContactId) {
                        return false; // 还存在，不移除
                    }
                }
                return true; // 不存在了，移除
            }),
        m_trustedContacts.end());

    // 清理已经离开触摸板的隔离触摸点
    for (auto it = m_quarantineContacts.begin(); it != m_quarantineContacts.end();) {
        bool found = false;
        for (size_t i = 0; i < count; ++i) {
            if (contacts[i].id == it->first) {
                found = true;
                break;
            }
        }
        if (!found) {
            it = m_quarantineContacts.erase(it);
        } else {
            ++it;
        }
    }

    // 2. 处理新触摸点和隔离解除
    long long currentTime = GetCurrentTimeMs();

    for (size_t i = 0; i < count; ++i) {
        int contactId = contacts[i].id;

        auto quarantineIt = m_quarantineContacts.find(contactId);
        if (quarantineIt != m_quarantineContacts.end()) {
            // 触摸点在隔离中，检查隔离期是否结束
            if (currentTime - quarantineIt->second > RELEASE_FINGERS_THRESHOLD_MS) {
                // 隔离期结束，移到可信列表
                m_trustedContacts.push_back(contactId);
                m_quarantineContacts.erase(quarantineIt);
            }
        } else {
            // 检查是否已经在可信列表中
            bool isTrusted = std::find(m_trustedContacts.begin(),
                                     m_trustedContacts.end(), contactId) != m_trustedContacts.end();
            if (!isTrusted) {
                // 新触摸点，加入隔离区
                m_quarantineContacts[contactId] = currentTime;
            }
        }
    }

    // === 距离计算 ===
    // 计算所有可信触摸点的移动距离，找出移动最远的触摸点

    float longestDist2D = 0.0f;
    int longestContactId = 0;
    Point longestDistDelta(0.0f, 0.0f);

    for (size_t i = 0; i < count; ++i) {
        int contactId = contacts[i].id;

        // 只处理可信的触摸点
        bool isTrusted = std::find(m_trustedContacts.begin(),
                                 m_trustedContacts.end(), contactId) != m_trustedContacts.end();
        if (!isTrusted) {
            continue;
        }

        // 在上一帧的触摸点中找到对应的ID，计算位移
        for (size_t j = 0; j < oldCount; ++j) {
            if (contacts[i].id == oldContacts[j].id) {
                float dx = contacts[i].x - oldContacts[j].x;
                float dy = contacts[i].y - oldContacts[j].y;
                // 计算欧几里得距离
                float dist2D = std::sqrt(dx * dx + dy * dy);

                // 更新最长距离记录
                if (dist2D > longestDist2D) {
                    longestDist2D = dist2D;
                    longestContactId = contactId;
                    longestDistDelta.x = dx;
                    longestDistDelta.y = dy;
                }
                break;
            }
        }
    }

    result.longestContactId = longestContactId;
    result.longestDistDelta = longestDistDelta;
    result.longestDist2D = longestDist2D;

    return result;
}

/**
 * @brief 应用速度和加速度算法到位移向量
 * @param delta 原始位移向量
 * @param elapsed 自上次更新以来经过的时间（毫秒）
 * @return Point 应用速度和加速度后的位移向量
 *
 * 算法步骤：
 * 1. 应用速度倍增器
 * 2. 计算鼠标移动速度
 * 3. 使用sigmoid函数计算加速度曲线
 * 4. 应用最终的速度调整
 *
 * 这使得快速移动时光标移动得更快，慢速移动时更精确
 */
Point DistanceManager::ApplySpeedAndAcc(const Point& delta, int elapsed) {
    // 基于原版C#的简化实现

    // 1. 应用速度调整
    Point result = delta;
    const float SPEED_MULTIPLIER = 2.0f; // 对应C# 120/60的速度调整
    result.x *= SPEED_MULTIPLIER;
    result.y *= SPEED_MULTIPLIER;

    // 2. 计算鼠标速度（简化版本）
    // 速度 = 距离 / 时间，限制最大速度为4.0
    float length = std::sqrt(result.x * result.x + result.y * result.y);
    float mouseVelocity = std::min(length / elapsed, 4.0f);
    // 防止无效值
    if (std::isnan(mouseVelocity) || std::isinf(mouseVelocity)) {
        mouseVelocity = 1.0f;
    }

    // 3. 应用加速度（简化的sigmoid函数）
    float pointerVelocity = 1.0f;
    if (mouseVelocity != 1.0f) {
        // 使用sigmoid函数创建平滑的加速度曲线
        float acceleration = 0.5f; // 简化的加速度系数
        float sigmoidInput = 2.6f * acceleration * (mouseVelocity - 1.0f) - 3.0f;
        float sigmoidValue = 1.0f / (1.0f + std::exp(-sigmoidInput));
        // 映射到0.7-1.5的范围
        pointerVelocity = 0.7f + 0.8f * sigmoidValue;
    }

    // 4. 应用最终加速度
    result.x *= pointerVelocity;
    result.y *= pointerVelocity;

    return result;
}

/**
 * @brief 获取当前时间的毫秒数
 * @return long long 从epoch开始的毫秒数
 *
 * 使用高精度时钟获取当前时间，用于隔离系统的时间判断
 */
long long DistanceManager::GetCurrentTimeMs() const {
    auto now = std::chrono::high_resolution_clock::now();
    auto duration = now.time_since_epoch();
    return std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
}