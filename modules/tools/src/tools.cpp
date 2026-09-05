#include "tools.h"

#include <filesystem>
#include <sstream>

using namespace Tools;

std::vector<std::string> Tools::split(std::string str, char delimiter, bool allow_empty, bool encapsulate_quotes)
{
	std::vector<std::string> words;

	size_t quote_start_pos = str.find_first_of('"');
	size_t quote_next_pos = str.find_first_of('"', quote_start_pos + 1);
	size_t pos = str.find_first_of(delimiter);

	if (pos > quote_start_pos && pos < quote_next_pos)
	{
		pos = str.find_first_of(delimiter, quote_next_pos);
	}

	if (str.empty())
	{
		return words;
	}

	// While no more delimiter found
	while (pos != std::string::npos)
	{
		std::string new_word = str.substr(0, pos);

		if (!allow_empty)
		{
			if (!new_word.empty())
			{
				words.push_back(new_word);
			}
		}
		else
		{
			words.push_back(new_word);
		}
		str.erase(0, pos + 1);

		pos = str.find_first_of(delimiter);
		quote_start_pos = str.find_first_of('"');
		quote_next_pos = str.find_first_of('"', quote_start_pos + 1);
		if (pos > quote_start_pos && pos < quote_next_pos)
		{
			pos = str.find_first_of(delimiter, quote_next_pos);
		}
	}

	// add word to word list
	words.push_back(str);

	// strip quotes off the words beg/end
	for (int i = 0; i < words.size(); i++)
	{
		if (words[i].size() >= 2)
		{
			if (words[i].front() == '"' && words[i].back() == '"')
			{
				std::string sq = words[i];
				sq.erase(sq.size() - 1, 1);
				sq.erase(0, 1);
				words[i] = sq;
			}
		}
	}

	if (!allow_empty)
	{
		for (int i = words.size() - 1; i >= 0; i--)
		{
			if (words[i].empty())
			{
				words.erase(words.begin() + i);
			}
		}
	}

	return words;
}

std::string Tools::toLower(std::string str)
{
	for (auto& c : str)
	{
		c = std::tolower(c);
	}
	return str;
}

std::string Tools::toUpper(std::string str)
{
	for (auto& c : str)
	{
		c = std::toupper(c);
	}
	return str;
}

std::string Tools::removeSpaces(std::string str)
{
	std::size_t pos = str.find_first_of(' ');
	while (pos != std::string::npos)
	{
		str = str.erase(pos, 1);
		pos = str.find_first_of(' ');
	}
	return str;
}

std::string Tools::getYesNo(bool y)
{
	return (y ? "Yes" : "No");
}

bool Tools::isYes(std::string s)
{
	s = toLower(s);
	return (s == "y" || s == "yes");
}

std::string Tools::simplifyString(std::string str)
{
	std::string result;
	result.reserve(str.size());
	for (unsigned char c : str)
	{
		// printable ascii characters
		if (c >= 0x20 && c <= 0x7e)
		{
			result.push_back(c);
		}
	}
	return result;
}

int Tools::toInt(std::string str)
{
	int val = 0;
	str = toLower(str);
	if (str.find("0x") == 0)
	{
		str = str.substr(2);
		sscanf_s(str.c_str(), "%x", &val);
	}
	else
	{
		val = atoi(str.c_str());
	}
	return val;
}

unsigned long long Tools::toUnsignedLongLong(std::string str)
{
	unsigned long long val = 0;
	str = toLower(str);
	if (str.find("0x") == 0)
	{
		unsigned int intval = 0;
		str = str.substr(2);
		sscanf_s(str.c_str(), "%x", &intval);
		return static_cast<unsigned long long>(intval);
	}
	else
	{
		char* end;
		val = strtoull(str.c_str(), &end, 10);
	}
	return val;
}

std::vector<std::string> Tools::getFilesAtPath(std::string path)
{
	std::vector<std::string> files;
	if (std::filesystem::is_directory(path))
	{
		std::filesystem::path p(path);
		std::filesystem::directory_iterator it(p);
		for (auto& file : it)
		{
			if (file.is_regular_file())
			{
				files.push_back(file.path().filename().string());
			}
		}
	}
	return files;
}

bool Tools::fileExists(std::string filepath)
{
	return std::filesystem::exists(filepath);
}

std::string Tools::getFilename(std::string filepath)
{
	std::filesystem::path fp(filepath);
	return fp.filename().string();
}

std::string Tools::getFileExtension(std::string filepath)
{
	std::filesystem::path fp(filepath);
	return fp.filename().extension().string();
}

std::string Tools::getFileDir(std::string filepath)
{
	if (std::filesystem::is_regular_file(filepath))
	{
		std::filesystem::path p(filepath);
		return p.parent_path().string();
	}
	return "";
}

const unsigned long long Tools::getUnixEpochTimestamp_s()
{
	auto current_time = std::chrono::system_clock::now();
	auto duration = current_time.time_since_epoch();
	const unsigned long long epoch_time = std::chrono::duration_cast<std::chrono::seconds>(duration).count();
	return epoch_time;
}

std::string Tools::getDateStringFromUnixEpochTimestamp_s(unsigned long long epoch_s)
{
	// Convert to time_t
	std::time_t t = static_cast<std::time_t>(epoch_s);
	std::tm tm = *std::localtime(&t);   // use std::gmtime for UTC            
	// Convert to string
	std::stringstream oss;
	oss << std::put_time(&tm, "%Y-%m-%d");
	return oss.str();
}

std::string Tools::getTimeStringFromUnixEpochTimestamp_s(unsigned long long epoch_s)
{
	// Convert to time_t
	std::time_t t = static_cast<std::time_t>(epoch_s);
	std::tm tm = *std::localtime(&t);   // use std::gmtime for UTC            
	// Convert to string
	std::stringstream oss;
	oss << std::put_time(&tm, "%H:%M:%S");
	return oss.str();
}

const unsigned long long Tools::getUnixEpochTimestamp_ms()
{
	auto current_time = std::chrono::system_clock::now();
	auto duration = current_time.time_since_epoch();
	const unsigned long long epoch_time = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
	return epoch_time;
}

const unsigned long long Tools::getUnixEpochTimestamp_ns()
{
	auto current_time = std::chrono::system_clock::now();
	auto duration = current_time.time_since_epoch();
	const unsigned long long epoch_time = std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count();
	return epoch_time;
}

// Returns Unix epoch timestamp (seconds since 1970-01-01 00:00:00 UTC)
// for the given UTC date/time. Assumes valid input (no range checking).
unsigned long long Tools::getUnixEpochTimestampFromDateTime_s(
	unsigned int year, unsigned int month, unsigned int day, unsigned int h, unsigned int m, unsigned int s)
{
	// Valid?
	if (year < 1970 || month < 1 || month > 12 || day < 1 || day > 31 || h >= 24 || m >= 60 || s >= 60)
	{
		return 0;
	}

	// Days from a non-leap year before each month (0-based month index)
	static const unsigned int days_before_month[12] = {
		0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334
	};

	// Number of days from 1970-01-01 to the start of the given year
	auto is_leap = [](unsigned int y) {
		return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
	};

	long long days = 0;

	// Accumulate full years from 1970
	for (unsigned int y = 1970; y < year; ++y) {
		days += is_leap(y) ? 366 : 365;
	}

	// Add days from complete months in the current year
	days += days_before_month[month - 1];

	// Add leap day if after February in a leap year
	if (month > 2 && is_leap(year)) {
		++days;
	}

	// Add remaining days of the month (day is 1-based)
	days += day - 1;

	// Convert to seconds and add the time-of-day
	unsigned long long seconds = static_cast<unsigned long long>(days) * 86400ULL
		+ static_cast<unsigned long long>(h) * 3600ULL
		+ static_cast<unsigned long long>(m) * 60ULL
		+ static_cast<unsigned long long>(s);

	return seconds;
}

