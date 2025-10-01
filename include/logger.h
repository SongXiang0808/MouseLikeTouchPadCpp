/**
 * @file logger.h
 * @brief 日志记录器头文件
 * @author MouseLikeTouchPad项目组
 *
 * 提供统一的日志记录接口，支持控制台输出和文件输出两种模式
 */

#pragma once

#include "common.h"
#include <iostream>
#include <fstream>
#include <memory>

/**
 * @brief 日志记录器类
 *
 * 采用单例模式的日志管理器，负责应用程序的日志输出。
 * 主要功能：
 * - 统一的日志记录接口
 * - 支持控制台输出（默认）
 * - 支持文件输出（可配置）
 * - 自动管理日志文件的打开和关闭
 *
 * 使用示例：
 * @code
 * Logger::GetInstance().Log("应用程序启动");
 * Logger::GetInstance().SetLogToFile(true);  // 启用文件日志
 * @endcode
 */
class Logger {
public:
    /**
     * @brief 获取日志记录器的单例实例
     * @return 日志记录器的全局唯一实例引用
     */
    static Logger& GetInstance();

    /**
     * @brief 记录一条日志消息
     * @param message 要记录的日志内容
     *
     * 根据配置将日志输出到控制台或文件。
     * 输出格式：[时间戳] message
     */
    void Log(const std::string& message);

    /**
     * @brief 设置是否将日志输出到文件
     * @param enabled true为启用文件日志，false为仅输出到控制台
     *
     * 启用文件日志时会在程序目录下创建日志文件。
     * 禁用时会关闭已打开的日志文件。
     */
    void SetLogToFile(bool enabled);

private:
    Logger() = default;                             ///< 私有构造函数，确保单例模式
    bool m_logToFile = false;                       ///< 是否启用文件日志输出
    std::unique_ptr<std::ofstream> m_logFile;       ///< 日志文件输出流（智能指针管理）
};