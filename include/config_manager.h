/**
 * @file config_manager.h
 * @brief 配置管理器头文件
 * @author MouseLikeTouchPad项目组
 *
 * 提供应用程序配置的加载、保存和管理功能，采用单例模式确保全局唯一配置实例
 */

#pragma once

#include "common.h"
#include "mouse_operations.h"
#include <string>

/**
 * @brief 应用程序配置结构体
 *
 * 存储所有可配置的应用程序参数，包括功能开关、鼠标行为设置和日志选项
 */
struct AppConfig {
    bool enabled = true;                            ///< 功能启用状态，控制触摸板手势处理是否生效
    MouseButton dragButton = MouseButton::Left;     ///< 三指拖拽时模拟的鼠标按键类型（左键/右键/中键）
    bool cursorMove = true;                         ///< 是否启用三指拖拽时的光标移动功能
    int cursorAveraging = 2;                        ///< 光标位置平均采样数，用于平滑光标移动（减少抖动）
    float maxFingerMoveDistance = 0.0f;             ///< 允许的最大手指移动距离（像素），0表示无限制
    bool allowReleaseAndRestart = true;             ///< 是否允许释放后重新开始拖拽（手指抬起后可继续拖拽）
    int releaseDelay = 200;                         ///< 释放延迟时间（毫秒），手指抬起后保持拖拽状态的时长
    bool logToFile = false;                         ///< 是否将日志输出到文件
};

/**
 * @brief 配置管理器类
 *
 * 负责应用程序配置的持久化存储和运行时管理，采用单例模式。
 * 主要职责：
 * - 从配置文件加载设置
 * - 保存设置到配置文件
 * - 提供配置项的读取和修改接口
 * - 管理配置文件路径
 */
class ConfigManager {
public:
    /**
     * @brief 获取配置管理器的单例实例
     * @return 配置管理器的全局唯一实例引用
     */
    static ConfigManager& GetInstance();

    /**
     * @brief 从配置文件加载配置
     * @return 加载成功返回true，失败返回false（将使用默认配置）
     */
    bool LoadConfig();

    /**
     * @brief 保存当前配置到配置文件
     * @return 保存成功返回true，失败返回false
     */
    bool SaveConfig();

    /**
     * @brief 获取当前配置
     * @return 配置结构体的常量引用
     */
    const AppConfig& GetConfig() const { return m_config; }

    /**
     * @brief 设置完整配置
     * @param config 新的配置结构体
     */
    void SetConfig(const AppConfig& config) { m_config = config; }

    /**
     * @brief 设置功能启用状态
     * @param enabled true为启用，false为禁用
     */
    void SetEnabled(bool enabled) { m_config.enabled = enabled; }

    /**
     * @brief 设置拖拽按键类型
     * @param button 鼠标按键类型（左键/右键/中键）
     */
    void SetDragButton(MouseButton button) { m_config.dragButton = button; }

private:
    ConfigManager() = default;  ///< 私有构造函数，确保单例模式
    AppConfig m_config;         ///< 当前配置实例

    /**
     * @brief 获取配置文件的完整路径
     * @return 配置文件路径字符串
     */
    std::string GetConfigFilePath();
};