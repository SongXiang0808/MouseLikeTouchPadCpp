#pragma once

#include "common.h"
#include <memory>

// Forward declarations
class DistanceManager;
class FingerCounter;

class ThreeFingerDrag {
public:
    static const int RELEASE_FINGERS_THRESHOLD_MS = 40;

    ThreeFingerDrag();
    ~ThreeFingerDrag();

    void OnTouchpadContact(const TouchpadContact* contacts, size_t count, long long elapsed);

private:
    std::unique_ptr<DistanceManager> m_distanceManager;
    std::unique_ptr<FingerCounter> m_fingerCounter;
    bool m_isDragging;

    // For timer functionality
    void* m_dragEndTimer;  // HANDLE to Windows timer

    // Averaging variables for smooth cursor movement
    float m_averagingX;
    float m_averagingY;
    int m_averagingCount;

    void OnTimerElapsed();
    void StopDrag();
    int GetReleaseDelay();

    // Static timer callback
    static void CALLBACK TimerCallback(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime);
};