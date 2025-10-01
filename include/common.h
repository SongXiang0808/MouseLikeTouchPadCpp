#pragma once

#include <windows.h>
#include <string>
#include <memory>

struct Point {
    float x, y;

    Point() : x(0), y(0) {}
    Point(float x, float y) : x(x), y(y) {}

    bool IsNull() const { return x == 0 && y == 0; }
};

struct TouchpadContact {
    int id;
    float x, y;
    bool inRange;
    bool isDown;

    TouchpadContact() : id(0), x(0), y(0), inRange(false), isDown(false) {}
    TouchpadContact(int id, float x, float y, bool inRange, bool isDown)
        : id(id), x(x), y(y), inRange(inRange), isDown(isDown) {}

    std::string ToString() const;
};

// Forward declarations
class TouchpadHelper;
class ThreeFingerDrag;
class ConfigManager;
class SystemTray;
class Logger;