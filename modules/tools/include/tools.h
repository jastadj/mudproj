#ifndef MUD_TOOLS_H
#define MUD_TOOLS_H

#include <string>
#include <vector>

namespace Tools
{
    // String Tools
    std::vector<std::string> split(std::string str, char delimiter = ' ', bool allow_empty = true, bool encapsulate_quotes = true);
    std::string toLower(std::string str);
    std::string toUpper(std::string str);
    std::string removeSpaces(std::string str);
    std::string getYesNo(bool y);
    bool isYes(std::string s);
    std::string simplifyString(std::string str);

    // Data Types
    int toInt(std::string tstr);
    unsigned long long toUnsignedLongLong(std::string str);

    // File Tools
    std::vector<std::string> getFilesAtPath(std::string path);
    bool fileExists(std::string filepath);
    std::string getFilename(std::string filepath);
    std::string getFileExtension(std::string filepath);
    std::string getFileDir(std::string filepath);

    // Timestamps
    const unsigned long long getUnixEpochTimestamp_s();
    std::string getDateStringFromUnixEpochTimestamp_s(unsigned long long epoch_s);
    std::string getTimeStringFromUnixEpochTimestamp_s(unsigned long long epoch_s);
    const unsigned long long getUnixEpochTimestamp_ms();
    const unsigned long long getUnixEpochTimestamp_ns();
    unsigned long long getUnixEpochTimestampFromDateTime_s(
        unsigned int year, unsigned int month, unsigned int day, unsigned int h, unsigned int m, unsigned int s);
}

#endif
