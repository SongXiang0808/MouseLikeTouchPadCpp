/**
 * @file config_manager.cpp
 * @brief 配置管理器实现，负责加载、保存和管理应用程序配置
 * @author Three Finger Drag C++ Team
 */

#include "config_manager.h"
#include "logger.h"
#include <fstream>
#include <sstream>
#include <windows.h>
#include <shlobj.h>

/**
 * @brief 获取配置管理器的单例实例
 * @return ConfigManager& 配置管理器的引用
 */
ConfigManager& ConfigManager::GetInstance() {
    static ConfigManager instance;
    return instance;
}

/**
 * @brief 获取配置文件的完整路径
 * @return std::string 配置文件的完整路径
 *
 * 配置文件存储在 %APPDATA%\MouseLikeTouchPadCpp\config.txt
 * 如果无法获取 APPDATA 路径，则回退到当前目录下的 config.txt
 */
std::string ConfigManager::GetConfigFilePath() {
    char path[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathA(nullptr, CSIDL_APPDATA, nullptr, 0, path))) {
        std::string configDir = std::string(path) + "\\MouseLikeTouchPadCpp";
        CreateDirectoryA(configDir.c_str(), nullptr); // 如果目录不存在则创建
        return configDir + "\\config.txt";
    }
    return "config.txt"; // 回退到当前目录
}

/**
 * @brief 从配置文件加载配置
 * @return bool 加载成功返回 true，失败返回 false
 *
 * 从配置文件中读取配置项，支持的格式：
 * - key=value 格式
 * - # 开头的注释行会被跳过
 * - 空行会被跳过
 *
 * 如果配置文件不存在，会使用默认配置并保存到文件
 */
bool ConfigManager::LoadConfig() {
    std::ifstream file(GetConfigFilePath());
    if (!file.is_open()) {
        Logger::GetInstance().Log("Config file not found, using defaults");
        return SaveConfig(); // 保存默认配置
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue; // 跳过空行和注释

        auto pos = line.find('=');
        if (pos == std::string::npos) continue;

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);

        // 去除首尾空白字符
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);

        // 解析配置项
        if (key == "enabled") {
            // 功能启用/禁用
            m_config.enabled = (value == "true" || value == "1");
        } else if (key == "dragButton") {
            // 拖拽使用的鼠标按钮
            if (value == "left") m_config.dragButton = MouseButton::Left;
            else if (value == "right") m_config.dragButton = MouseButton::Right;
            else if (value == "middle") m_config.dragButton = MouseButton::Middle;
        } else if (key == "cursorMove") {
            // 是否启用光标移动
            m_config.cursorMove = (value == "true" || value == "1");
        } else if (key == "cursorAveraging") {
            // 光标平滑处理的采样数
            m_config.cursorAveraging = std::stoi(value);
        } else if (key == "maxFingerMoveDistance") {
            // 手指最大移动距离阈值
            m_config.maxFingerMoveDistance = std::stof(value);
        } else if (key == "allowReleaseAndRestart") {
            // 是否允许释放后重新开始拖拽
            m_config.allowReleaseAndRestart = (value == "true" || value == "1");
        } else if (key == "releaseDelay") {
            // 释放延迟时间（毫秒）
            m_config.releaseDelay = std::stoi(value);
        } else if (key == "logToFile") {
            // 是否记录日志到文件
            m_config.logToFile = (value == "true" || value == "1");
        }
    }

    Logger::GetInstance().Log("Configuration loaded successfully");
    return true;
}

/**
 * @brief 将当前配置保存到配置文件
 * @return bool 保存成功返回 true，失败返回 false
 *
 * 以 key=value 格式保存所有配置项到配置文件
 * 文件开头包含配置说明注释
 */
bool ConfigManager::SaveConfig() {
    std::ofstream file(GetConfigFilePath());
    if (!file.is_open()) {
        Logger::GetInstance().Log("Failed to save config file");
        return false;
    }

    // 写入配置文件头部注释
    file << "# Three Finger Drag C++ Configuration\n";
    file << "# Boolean values: true/false or 1/0\n\n";

    // 功能启用状态
    file << "enabled=" << (m_config.enabled ? "true" : "false") << "\n";

    // 拖拽按钮配置
    file << "dragButton=";
    switch (m_config.dragButton) {
    case MouseButton::Left: file << "left"; break;
    case MouseButton::Right: file << "right"; break;
    case MouseButton::Middle: file << "middle"; break;
    }
    file << "\n";

    // 光标移动配置
    file << "cursorMove=" << (m_config.cursorMove ? "true" : "false") << "\n";
    file << "cursorAveraging=" << m_config.cursorAveraging << "\n";

    // 手指移动阈值
    file << "maxFingerMoveDistance=" << m_config.maxFingerMoveDistance << "\n";

    // 释放和重启配置
    file << "allowReleaseAndRestart=" << (m_config.allowReleaseAndRestart ? "true" : "false") << "\n";
    file << "releaseDelay=" << m_config.releaseDelay << "\n";

    // 日志配置
    file << "logToFile=" << (m_config.logToFile ? "true" : "false") << "\n";

    Logger::GetInstance().Log("Configuration saved successfully");
    return true;
}