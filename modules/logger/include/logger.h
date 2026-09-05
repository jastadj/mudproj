#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <chrono>
#include <sstream>

#define LOG_MSG(level, expr)                       \
    do {                                     \
        std::ostringstream _oss;             \
        _oss << expr;                        \
        Logger::logMessage(level, _oss.str());      \
    } while (0)

#define LOG_INFO(expr) LOG_MSG(Logger::LEVEL::L_INFO, expr)
#define LOG_ERROR(expr) LOG_MSG(Logger::LEVEL::L_ERROR, expr)

class Logger
{
public:
    enum LEVEL{L_ERROR, L_INFO};
    static std::string getLevelString(Logger::LEVEL level);

    static bool init();
    static void logMessage(Logger::LEVEL level, std::string msg);

    static std::string getTimestampString(std::chrono::system_clock::time_point& tp);
    
    Logger() = delete;
private:
    static std::ofstream m_LogFile;
    static bool m_Initialized;
    static std::chrono::system_clock::time_point m_LogStartTime;
};

#endif