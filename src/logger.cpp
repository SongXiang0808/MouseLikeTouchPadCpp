#include "logger.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <windows.h>

Logger& Logger::GetInstance() {
    static Logger instance;
    return instance;
}

void Logger::Log(const std::string& message) {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);

    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time_t), "%H:%M:%S") << " - " << message;

    std::string logMessage = oss.str();

    // Always output to console/debug output
    std::cout << logMessage << std::endl;
    OutputDebugStringA((logMessage + "\n").c_str());

    // Also log to file if enabled
    if (m_logToFile && m_logFile && m_logFile->is_open()) {
        *m_logFile << logMessage << std::endl;
        m_logFile->flush();
    }
}

void Logger::SetLogToFile(bool enabled) {
    m_logToFile = enabled;

    if (enabled && !m_logFile) {
        m_logFile = std::make_unique<std::ofstream>("three_finger_drag.log", std::ios::app);
        if (m_logFile->is_open()) {
            Log("=== Three Finger Drag C++ Started ===");
        }
    } else if (!enabled && m_logFile) {
        if (m_logFile->is_open()) {
            Log("=== Logging to file disabled ===");
            m_logFile->close();
        }
        m_logFile.reset();
    }
}