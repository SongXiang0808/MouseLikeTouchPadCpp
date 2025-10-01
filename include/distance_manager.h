#pragma once

#include "common.h"
#include <vector>
#include <map>
#include <chrono>

class DistanceManager {
public:
    struct DistanceResult {
        int longestContactId;
        Point longestDistDelta;
        float longestDist2D;
    };

    DistanceResult GetLongestDist2D(const TouchpadContact* oldContacts, size_t oldCount,
                                   const TouchpadContact* contacts, size_t count,
                                   bool hasFingersReleased);

    static Point ApplySpeedAndAcc(const Point& delta, int elapsed);

private:
    // 隔离系统：新联系人需要等待40ms后才能参与距离计算
    std::map<int, long long> m_quarantineContacts; // contactId -> timestamp
    std::vector<int> m_trustedContacts; // 可信的联系人ID列表

    long long GetCurrentTimeMs() const;
};