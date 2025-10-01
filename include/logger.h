#pragma once

#include "common.h"
#include <iostream>
#include <fstream>
#include <memory>

class Logger {
public:
    static Logger& GetInstance();
    void Log(const std::string& message);
    void SetLogToFile(bool enabled);

private:
    Logger() = default;
    bool m_logToFile = false;
    std::unique_ptr<std::ofstream> m_logFile;
};