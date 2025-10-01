#include "config_manager.h"
#include "logger.h"
#include <fstream>
#include <sstream>
#include <windows.h>
#include <shlobj.h>

ConfigManager& ConfigManager::GetInstance() {
    static ConfigManager instance;
    return instance;
}

std::string ConfigManager::GetConfigFilePath() {
    char path[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathA(nullptr, CSIDL_APPDATA, nullptr, 0, path))) {
        std::string configDir = std::string(path) + "\\MouseLikeTouchPadCpp";
        CreateDirectoryA(configDir.c_str(), nullptr); // Create directory if it doesn't exist
        return configDir + "\\config.txt";
    }
    return "config.txt"; // Fallback to current directory
}

bool ConfigManager::LoadConfig() {
    std::ifstream file(GetConfigFilePath());
    if (!file.is_open()) {
        Logger::GetInstance().Log("Config file not found, using defaults");
        return SaveConfig(); // Save default config
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue; // Skip empty lines and comments

        auto pos = line.find('=');
        if (pos == std::string::npos) continue;

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);

        // Trim whitespace
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);

        if (key == "enabled") {
            m_config.enabled = (value == "true" || value == "1");
        } else if (key == "dragButton") {
            if (value == "left") m_config.dragButton = MouseButton::Left;
            else if (value == "right") m_config.dragButton = MouseButton::Right;
            else if (value == "middle") m_config.dragButton = MouseButton::Middle;
        } else if (key == "cursorMove") {
            m_config.cursorMove = (value == "true" || value == "1");
        } else if (key == "cursorAveraging") {
            m_config.cursorAveraging = std::stoi(value);
        } else if (key == "maxFingerMoveDistance") {
            m_config.maxFingerMoveDistance = std::stof(value);
        } else if (key == "allowReleaseAndRestart") {
            m_config.allowReleaseAndRestart = (value == "true" || value == "1");
        } else if (key == "releaseDelay") {
            m_config.releaseDelay = std::stoi(value);
        } else if (key == "logToFile") {
            m_config.logToFile = (value == "true" || value == "1");
        }
    }

    Logger::GetInstance().Log("Configuration loaded successfully");
    return true;
}

bool ConfigManager::SaveConfig() {
    std::ofstream file(GetConfigFilePath());
    if (!file.is_open()) {
        Logger::GetInstance().Log("Failed to save config file");
        return false;
    }

    file << "# Three Finger Drag C++ Configuration\n";
    file << "# Boolean values: true/false or 1/0\n\n";

    file << "enabled=" << (m_config.enabled ? "true" : "false") << "\n";

    file << "dragButton=";
    switch (m_config.dragButton) {
    case MouseButton::Left: file << "left"; break;
    case MouseButton::Right: file << "right"; break;
    case MouseButton::Middle: file << "middle"; break;
    }
    file << "\n";

    file << "cursorMove=" << (m_config.cursorMove ? "true" : "false") << "\n";
    file << "cursorAveraging=" << m_config.cursorAveraging << "\n";
    file << "maxFingerMoveDistance=" << m_config.maxFingerMoveDistance << "\n";
    file << "allowReleaseAndRestart=" << (m_config.allowReleaseAndRestart ? "true" : "false") << "\n";
    file << "releaseDelay=" << m_config.releaseDelay << "\n";
    file << "logToFile=" << (m_config.logToFile ? "true" : "false") << "\n";

    Logger::GetInstance().Log("Configuration saved successfully");
    return true;
}