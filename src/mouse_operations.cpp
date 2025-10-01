#include "mouse_operations.h"
#include "logger.h"
#include <windows.h>
#include <iostream>

// Static members
float MouseOperations::s_decimalX = 0.0f;
float MouseOperations::s_decimalY = 0.0f;

// Structures for Windows API
struct MouseInputStruct {
    LONG dx;
    LONG dy;
    DWORD mouseData;
    DWORD dwFlags;
    DWORD time;
    ULONG_PTR dwExtraInfo;
};

struct InputStructCustom {
    DWORD type;
    union {
        MouseInputStruct mi;
    };
};

Point MouseOperations::GetCursorPosition() {
    POINT point;
    if (GetCursorPos(&point)) {
        return Point(static_cast<float>(point.x), static_cast<float>(point.y));
    }
    return Point(0, 0);
}

void MouseOperations::ShiftCursorPosition(float x, float y) {
    int intX = static_cast<int>(x + s_decimalX);
    int intY = static_cast<int>(y + s_decimalY);
    s_decimalX = x + s_decimalX - intX;
    s_decimalY = y + s_decimalY - intY;

    MoveMouse(intX, intY);
}

void MouseOperations::SetCursorPosition(float x, float y) {
    int intX = static_cast<int>(x + s_decimalX);
    int intY = static_cast<int>(y + s_decimalY);
    s_decimalX = x + s_decimalX - intX;
    s_decimalY = y + s_decimalY - intY;
    Point point = GetCursorPosition();

    MoveMouse(intX - static_cast<int>(point.x), intY - static_cast<int>(point.y));
}

void MouseOperations::MoveMouse(int dx, int dy) {
    Logger::GetInstance().Log("MoveMouse called with dx=" + std::to_string(dx) + ", dy=" + std::to_string(dy));

    InputStructCustom input = {};
    input.type = INPUT_MOUSE;
    input.mi.dx = dx;
    input.mi.dy = dy;
    input.mi.dwFlags = MOUSEEVENTF_MOVE;

    UINT result = SendInput(1, reinterpret_cast<INPUT*>(&input), sizeof(InputStructCustom));
    if (result == 0) {
        DWORD error = GetLastError();
        Logger::GetInstance().Log("Failed to move the mouse. Error code: " + std::to_string(error));
    } else {
        Logger::GetInstance().Log("MoveMouse succeeded, sent " + std::to_string(result) + " input(s)");
    }
}

void MouseOperations::MouseClick(int mouseEventFlag) {
    Logger::GetInstance().Log("MouseClick called with flag: " + std::to_string(mouseEventFlag));

    InputStructCustom input = {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = mouseEventFlag;

    UINT result = SendInput(1, reinterpret_cast<INPUT*>(&input), sizeof(InputStructCustom));
    if (result == 0) {
        DWORD error = GetLastError();
        Logger::GetInstance().Log("Failed to send mouse click. Error code: " + std::to_string(error));
    } else {
        Logger::GetInstance().Log("MouseClick succeeded, sent " + std::to_string(result) + " input(s)");
    }
}

void MouseOperations::ThreeFingersDragMouseDown(MouseButton button) {
    switch (button) {
    case MouseButton::Left:
        MouseClick(MOUSEEVENTF_LEFTDOWN);
        break;
    case MouseButton::Right:
        MouseClick(MOUSEEVENTF_RIGHTDOWN);
        break;
    case MouseButton::Middle:
        MouseClick(MOUSEEVENTF_MIDDLEDOWN);
        break;
    }
}

void MouseOperations::ThreeFingersDragMouseUp(MouseButton button) {
    switch (button) {
    case MouseButton::Left:
        MouseClick(MOUSEEVENTF_LEFTUP);
        break;
    case MouseButton::Right:
        MouseClick(MOUSEEVENTF_RIGHTUP);
        break;
    case MouseButton::Middle:
        MouseClick(MOUSEEVENTF_MIDDLEUP);
        break;
    }
}