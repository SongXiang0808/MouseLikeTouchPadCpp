/**
 * @file common.h
 * @brief 通用数据结构和类型定义
 * @author MouseLikeTouchPadCpp Project
 */

#pragma once

#include <windows.h>
#include <string>
#include <memory>

/**
 * @brief 二维坐标点结构
 */
struct Point {
    float x, y;  // X和Y坐标

    Point() : x(0), y(0) {}
    Point(float x, float y) : x(x), y(y) {}

    /**
     * @brief 检查点是否为空（原点）
     * @return 如果点为(0,0)则返回true
     */
    bool IsNull() const { return x == 0 && y == 0; }
};

/**
 * @brief 触摸板触摸点结构
 * 注意：contact在本项目中指的是触摸点/触摸接触
 */
struct TouchpadContact {
    int id;          // 触摸ID，用于跟踪多个触摸点
    float x, y;      // 触摸点的X、Y坐标
    bool inRange;    // 触摸是否在检测范围内
    bool isDown;     // 触摸是否按下状态

    TouchpadContact() : id(0), x(0), y(0), inRange(false), isDown(false) {}
    TouchpadContact(int id, float x, float y, bool inRange, bool isDown)
        : id(id), x(x), y(y), inRange(inRange), isDown(isDown) {}

    /**
     * @brief 将触摸点信息转换为字符串
     * @return 包含触摸点详细信息的字符串
     */
    std::string ToString() const;
};

// 前向声明
class TouchpadHelper;     // 触摸板辅助类
class ThreeFingerDrag;    // 三指拖拽类
class ConfigManager;      // 配置管理类
class SystemTray;         // 系统托盘类
class Logger;             // 日志记录类