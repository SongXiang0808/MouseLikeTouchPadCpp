/**
 * @file logger.cpp
 * @brief 日志记录器实现，支持控制台输出和文件记录
 * @author Three Finger Drag C++ Team
 *
 * 功能特性：
 * 1. 单例模式，全局统一日志管理
 * 2. 支持同时输出到控制台和文件
 * 3. 自动添加时间戳
 * 4. Windows调试输出支持
 */

#include "logger.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <windows.h>

/**
 * @brief 获取日志记录器的单例实例
 * @return Logger& 日志记录器的引用
 */
Logger& Logger::GetInstance() {
    static Logger instance;
    return instance;
}

/**
 * @brief 记录日志消息
 * @param message 要记录的日志消息
 *
 * 日志输出流程：
 * 1. 添加时间戳（格式：HH:MM:SS）
 * 2. 输出到控制台（标准输出）
 * 3. 输出到Windows调试输出
 * 4. 如果启用文件记录，同时写入日志文件
 */
void Logger::Log(const std::string& message) {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);

    // 构建带时间戳的日志消息
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time_t), "%H:%M:%S") << " - " << message;

    std::string logMessage = oss.str();

    // 始终输出到控制台和调试输出
    std::cout << logMessage << std::endl;
    OutputDebugStringA((logMessage + "\n").c_str());

    // 如果启用，同时写入日志文件
    if (m_logToFile && m_logFile && m_logFile->is_open()) {
        *m_logFile << logMessage << std::endl;
        m_logFile->flush(); // 立即刷新到磁盘，确保日志不丢失
    }
}

/**
 * @brief 设置是否启用日志文件记录
 * @param enabled true 启用文件记录，false 禁用文件记录
 *
 * 启用时：
 * - 创建日志文件（追加模式）
 * - 写入启动标记
 *
 * 禁用时：
 * - 写入禁用标记
 * - 关闭并释放文件句柄
 */
void Logger::SetLogToFile(bool enabled) {
    m_logToFile = enabled;

    if (enabled && !m_logFile) {
        // 打开日志文件（追加模式）
        m_logFile = std::make_unique<std::ofstream>("three_finger_drag.log", std::ios::app);
        if (m_logFile->is_open()) {
            Log("=== Three Finger Drag C++ Started ===");
        }
    } else if (!enabled && m_logFile) {
        // 关闭日志文件
        if (m_logFile->is_open()) {
            Log("=== Logging to file disabled ===");
            m_logFile->close();
        }
        m_logFile.reset();
    }
}