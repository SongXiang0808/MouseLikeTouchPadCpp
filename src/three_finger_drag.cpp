#include "three_finger_drag.h"
#include "distance_manager.h"
#include "finger_counter.h"
#include "mouse_operations.h"
#include "logger.h"
#include "config_manager.h"
#include <windows.h>
#include <sstream>

// Global pointer for timer callback
static ThreeFingerDrag* g_threeFingerDragInstance = nullptr;

ThreeFingerDrag::ThreeFingerDrag()
    : m_distanceManager(std::make_unique<DistanceManager>())
    , m_fingerCounter(std::make_unique<FingerCounter>())
    , m_isDragging(false)
    , m_dragEndTimer(nullptr)
    , m_averagingX(0.0f)
    , m_averagingY(0.0f)
    , m_averagingCount(0) {

    g_threeFingerDragInstance = this;
}

ThreeFingerDrag::~ThreeFingerDrag() {
    if (m_dragEndTimer) {
        KillTimer(nullptr, reinterpret_cast<UINT_PTR>(m_dragEndTimer));
    }
    g_threeFingerDragInstance = nullptr;
}

void ThreeFingerDrag::OnTouchpadContact(const TouchpadContact* contacts, size_t count, long long elapsed) {
    // Convert to non-const for compatibility (in real implementation, you'd handle this better)
    static std::vector<TouchpadContact> oldContacts;

    bool hasFingersReleased = elapsed > RELEASE_FINGERS_THRESHOLD_MS;

    // Log contact information
    std::ostringstream oss;
    oss << "TFD: ";
    for (size_t i = 0; i < oldContacts.size(); ++i) {
        oss << oldContacts[i].ToString();
        if (i < oldContacts.size() - 1) oss << ", ";
    }
    oss << " | ";
    for (size_t i = 0; i < count; ++i) {
        oss << contacts[i].ToString();
        if (i < count - 1) oss << ", ";
    }
    oss << " | " << elapsed;
    Logger::GetInstance().Log(oss.str());

    bool areContactsIdsCommons = FingerCounter::AreContactsIdsCommons(
        oldContacts.data(), oldContacts.size(), contacts, count);

    auto distanceResult = m_distanceManager->GetLongestDist2D(
        oldContacts.data(), oldContacts.size(), contacts, count, hasFingersReleased);

    auto fingerResult = m_fingerCounter->CountMovingFingers(
        contacts, count, areContactsIdsCommons, distanceResult.longestDist2D, hasFingersReleased);

    std::ostringstream logOss;
    logOss << "    fingers: " << fingerResult.fingersCount
           << ", original: " << fingerResult.originalFingersCount
           << ", moving: " << fingerResult.shortDelayMovingFingersCount
           << "/" << fingerResult.longDelayMovingFingersCount
           << ", dist: " << distanceResult.longestDist2D;
    Logger::GetInstance().Log(logOss.str());

    // Reset dragging state if no contacts
    if (count == 0) {
        if (m_isDragging) {
            Logger::GetInstance().Log("    STOP DRAG - no contacts");
            StopDrag();
        }
        // Reset averaging state
        m_averagingX = 0.0f;
        m_averagingY = 0.0f;
        m_averagingCount = 0;
    }
    // Start dragging conditions - 严格按照原版C#逻辑
    if (fingerResult.fingersCount >= 3 && areContactsIdsCommons &&
        fingerResult.longDelayMovingFingersCount == 3 &&
        fingerResult.originalFingersCount == 3 && !m_isDragging) {

        m_isDragging = true;
        Logger::GetInstance().Log("    START DRAG, click down");
        MouseOperations::ThreeFingersDragMouseDown();

        // Reset averaging state when starting new drag
        m_averagingX = 0.0f;
        m_averagingY = 0.0f;
        m_averagingCount = 0;
    }
    // Stop dragging conditions - 按照原版C#逻辑
    else if (m_isDragging &&
             (fingerResult.shortDelayMovingFingersCount < 2 ||
              (fingerResult.originalFingersCount != 3 && fingerResult.originalFingersCount >= 2))) {

        Logger::GetInstance().Log("    STOP DRAG, click up");
        StopDrag();
    }
    // Continue dragging - 严格按照原版C#逻辑
    else if (fingerResult.fingersCount >= 2 && fingerResult.originalFingersCount == 3 &&
             areContactsIdsCommons && m_isDragging) {

        auto& config = ConfigManager::GetInstance().GetConfig();

        // Simple cursor movement (with basic configuration support)
        if (config.cursorMove && !distanceResult.longestDistDelta.IsNull()) {
            // Check max finger move distance limit
            if (config.maxFingerMoveDistance != 0.0f &&
                distanceResult.longestDist2D > config.maxFingerMoveDistance) {
                Logger::GetInstance().Log("    DISCARDING MOVE, (x, y) = (" +
                    std::to_string(distanceResult.longestDistDelta.x) + ", " +
                    std::to_string(distanceResult.longestDistDelta.y) + ")");
            } else {
                Point delta = DistanceManager::ApplySpeedAndAcc(distanceResult.longestDistDelta, static_cast<int>(elapsed));

                Logger::GetInstance().Log("    MOVING, (x, y) = (" +
                    std::to_string(distanceResult.longestDistDelta.x) + ", " +
                    std::to_string(distanceResult.longestDistDelta.y) + ")");

                // Use configured averaging
                if (config.cursorAveraging > 1) {
                    m_averagingX += delta.x;
                    m_averagingY += delta.y;
                    m_averagingCount++;

                    if (m_averagingCount >= config.cursorAveraging) {
                        MouseOperations::ShiftCursorPosition(m_averagingX, m_averagingY);
                        m_averagingX = 0;
                        m_averagingY = 0;
                        m_averagingCount = 0;
                    }
                } else {
                    MouseOperations::ShiftCursorPosition(delta.x, delta.y);
                }
            }

            // Reset timer
            if (m_dragEndTimer) {
                KillTimer(nullptr, reinterpret_cast<UINT_PTR>(m_dragEndTimer));
            }
            m_dragEndTimer = reinterpret_cast<void*>(SetTimer(nullptr, 0, GetReleaseDelay(), TimerCallback));
        }
    }

    // Store current contacts for next iteration
    oldContacts.clear();
    for (size_t i = 0; i < count; ++i) {
        oldContacts.push_back(contacts[i]);
    }

    Logger::GetInstance().Log("");
}

void ThreeFingerDrag::OnTimerElapsed() {
    if (m_isDragging) {
        Logger::GetInstance().Log("    STOP DRAG FROM TIMER, Left click up");
        Logger::GetInstance().Log("");
        StopDrag();
    }
}

void ThreeFingerDrag::StopDrag() {
    m_isDragging = false;
    MouseOperations::ThreeFingersDragMouseUp();
}

int ThreeFingerDrag::GetReleaseDelay() {
    // Simple release delay - in real implementation, this would be configurable
    return std::max(200, RELEASE_FINGERS_THRESHOLD_MS); // 200ms default
}

void CALLBACK ThreeFingerDrag::TimerCallback(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime) {
    if (g_threeFingerDragInstance) {
        g_threeFingerDragInstance->OnTimerElapsed();
    }
}