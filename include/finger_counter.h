#pragma once

#include "common.h"

class FingerCounter {
public:
    FingerCounter();

    struct FingerCountResult {
        int fingersCount;
        int shortDelayMovingFingersCount;
        int longDelayMovingFingersCount;
        int originalFingersCount;
    };

    FingerCountResult CountMovingFingers(const TouchpadContact* contacts, size_t count,
                                       bool areContactsIdsCommons, float longestDist2D,
                                       bool hasFingersReleased);

    static bool AreContactsIdsCommons(const TouchpadContact* contacts1, size_t count1,
                                     const TouchpadContact* contacts2, size_t count2);

private:
    int m_originalFingersCount;
    int m_shortDelayFingersCount;
    float m_shortDelayFingersMove;
    int m_longDelayFingersCount;
    float m_longDelayFingersMove;
};