#include "logger.h"

#include <ctime>
#include <iostream>
#include <iomanip>

#define LOG_FILE "mud.log"

// Statics
std::ofstream Logger::m_LogFile = std::ofstream();
bool Logger::m_Initialized = false;
std::chrono::system_clock::time_point Logger::m_LogStartTime = std::chrono::system_clock::now();

std::string Logger::getLevelString(LEVEL level)
{
    switch (level)
    {
    case LEVEL::L_INFO:
        return "INFO";
        break;
    case LEVEL::L_ERROR:
        return "ERROR";
        break;
    default:
        break;
    }
    return "UNK";
}

bool Logger::init()
{
    bool result = false;
    if (!m_Initialized)
    {
        m_Initialized = true;

        // Open Log File
        m_LogFile.open(LOG_FILE, std::ios_base::out);

        // If unable to open the log file, write an error to stdout
        if (!m_LogFile.is_open())
        {
            std::cout << "Logger: error opening log file:" << LOG_FILE << std::endl;
            result = false;
        }
        // Log Header
        else
        {
            // Capture the Log Start Time
            m_LogStartTime = std::chrono::system_clock::now();
            // Log head
            m_LogFile << "MUD Log " << " [" << getTimestampString(m_LogStartTime) << "]" << std::endl;
            result = true;
        }
    }
    return result;
}

void Logger::logMessage(LEVEL level, std::string msg)
{
    if (!m_Initialized)
    {
        return;
    }

    std::stringstream oss;

    // Get timestamp
    std::chrono::system_clock::time_point ts = std::chrono::system_clock::now();
    // Convert to time_t
    std::time_t t = std::chrono::system_clock::to_time_t(ts);
    std::tm tm = *std::localtime(&t);   // use std::gmtime for UTC            
    
    // Prefix timestamp and level
    oss << "[" << getTimestampString(ts) << "]";
    oss << " " << std::setw(5) << std::setfill(' ') << getLevelString(level) << "]: ";
    oss << msg << std::endl;

    m_LogFile << oss.str();
    m_LogFile.flush();

    if (level == LEVEL::L_ERROR)
    {
        std::cerr << oss.str();
    }
    else
    {
        std::cout << oss.str();
    }
}

std::string Logger::getTimestampString(std::chrono::system_clock::time_point& tp)
{
    // Convert to time_t
    std::time_t t = std::chrono::system_clock::to_time_t(tp);
    std::tm tm = *std::localtime(&t);   // use std::gmtime for UTC            
    // Convert to string
    std::stringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}
