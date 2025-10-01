#include "distance_manager.h"
#include <algorithm>
#include <cmath>
#include <vector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// 对应原版C#的RELEASE_FINGERS_THRESHOLD_MS
static const int RELEASE_FINGERS_THRESHOLD_MS = 40;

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

    // 1. 移除不再存在的联系人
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

    // 移除不再存在的隔离联系人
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

    // 2. 处理新联系人和隔离解除
    long long currentTime = GetCurrentTimeMs();

    for (size_t i = 0; i < count; ++i) {
        int contactId = contacts[i].id;

        auto quarantineIt = m_quarantineContacts.find(contactId);
        if (quarantineIt != m_quarantineContacts.end()) {
            // 联系人在隔离中，检查是否到期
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
                // 新联系人，加入隔离
                m_quarantineContacts[contactId] = currentTime;
            }
        }
    }

    // === 距离计算 ===

    float longestDist2D = 0.0f;
    int longestContactId = 0;
    Point longestDistDelta(0.0f, 0.0f);

    for (size_t i = 0; i < count; ++i) {
        int contactId = contacts[i].id;

        // 只处理可信的联系人
        bool isTrusted = std::find(m_trustedContacts.begin(),
                                 m_trustedContacts.end(), contactId) != m_trustedContacts.end();
        if (!isTrusted) {
            continue;
        }

        // 在旧联系人中找到对应的ID
        for (size_t j = 0; j < oldCount; ++j) {
            if (contacts[i].id == oldContacts[j].id) {
                float dx = contacts[i].x - oldContacts[j].x;
                float dy = contacts[i].y - oldContacts[j].y;
                float dist2D = std::sqrt(dx * dx + dy * dy);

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

Point DistanceManager::ApplySpeedAndAcc(const Point& delta, int elapsed) {
    // 基于原版C#的简化实现

    // 1. 应用速度调整
    Point result = delta;
    const float SPEED_MULTIPLIER = 2.0f; // 对应C# 120/60的速度调整
    result.x *= SPEED_MULTIPLIER;
    result.y *= SPEED_MULTIPLIER;

    // 2. 计算鼠标速度（简化版本）
    float length = std::sqrt(result.x * result.x + result.y * result.y);
    float mouseVelocity = std::min(length / elapsed, 4.0f);
    if (std::isnan(mouseVelocity) || std::isinf(mouseVelocity)) {
        mouseVelocity = 1.0f;
    }

    // 3. 应用加速度（简化的sigmoid函数）
    float pointerVelocity = 1.0f;
    if (mouseVelocity != 1.0f) {
        // 简化的加速度曲线
        float acceleration = 0.5f; // 简化的加速度系数
        float sigmoidInput = 2.6f * acceleration * (mouseVelocity - 1.0f) - 3.0f;
        float sigmoidValue = 1.0f / (1.0f + std::exp(-sigmoidInput));
        pointerVelocity = 0.7f + 0.8f * sigmoidValue;
    }

    // 4. 应用最终加速度
    result.x *= pointerVelocity;
    result.y *= pointerVelocity;

    return result;
}

long long DistanceManager::GetCurrentTimeMs() const {
    auto now = std::chrono::high_resolution_clock::now();
    auto duration = now.time_since_epoch();
    return std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
}