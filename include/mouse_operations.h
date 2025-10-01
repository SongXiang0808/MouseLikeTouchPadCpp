#pragma once

#include "common.h"

enum class MouseButton {
    Left,
    Right,
    Middle
};

class MouseOperations {
public:
    static Point GetCursorPosition();
    static void ShiftCursorPosition(float x, float y);
    static void SetCursorPosition(float x, float y);
    static void MouseClick(int mouseEventFlag);
    static void ThreeFingersDragMouseDown(MouseButton button = MouseButton::Left);
    static void ThreeFingersDragMouseUp(MouseButton button = MouseButton::Left);

private:
    static float s_decimalX;
    static float s_decimalY;
    static void MoveMouse(int dx, int dy);
};