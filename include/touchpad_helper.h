#pragma once

#include "common.h"
#include <functional>

class TouchpadHelper {
public:
    using ContactCallback = std::function<void(const TouchpadContact*, size_t, long long)>;

    static TouchpadHelper& GetInstance();

    bool Initialize(HWND hwnd);
    void Shutdown();
    void SetCallback(ContactCallback callback);
    bool ProcessRawInput(WPARAM wParam, LPARAM lParam);
    static bool TouchpadExists();

private:
    TouchpadHelper() = default;
    ~TouchpadHelper() = default;

    ContactCallback m_callback;
    HWND m_hwnd = nullptr;
    TouchpadContact m_lastContacts[10];
    size_t m_lastContactCount = 0;
    long long m_lastTime = 0;
};