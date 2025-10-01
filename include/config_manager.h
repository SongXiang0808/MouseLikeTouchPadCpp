#pragma once

#include "common.h"
#include "mouse_operations.h"
#include <string>

struct AppConfig {
    bool enabled = true;
    MouseButton dragButton = MouseButton::Left;
    bool cursorMove = true;
    int cursorAveraging = 2;
    float maxFingerMoveDistance = 0.0f; // 0 means no limit
    bool allowReleaseAndRestart = true;
    int releaseDelay = 200; // milliseconds
    bool logToFile = false;
};

class ConfigManager {
public:
    static ConfigManager& GetInstance();

    bool LoadConfig();
    bool SaveConfig();

    const AppConfig& GetConfig() const { return m_config; }
    void SetConfig(const AppConfig& config) { m_config = config; }

    // Individual setters for convenience
    void SetEnabled(bool enabled) { m_config.enabled = enabled; }
    void SetDragButton(MouseButton button) { m_config.dragButton = button; }

private:
    ConfigManager() = default;
    AppConfig m_config;
    std::string GetConfigFilePath();
};