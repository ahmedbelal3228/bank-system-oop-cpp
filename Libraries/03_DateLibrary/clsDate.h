
#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include "../01_StringLibrary/clsString.h"
using namespace std;

class clsDate
{
private:
    short _day = 0;
    short _month = 0;
    short _year = 0;

public:
    // ____________________________________________
    clsDate()
    {
        using namespace chrono;

        // Get current time
        auto now = system_clock::now();

        // Convert to time_t
        time_t now_time_t = system_clock::to_time_t(now);

        // Convert to local time
        tm localTime{};
#if defined(_WIN32) || defined(_WIN64)
        localtime_s(&localTime, &now_time_t); // Windows safe version
#else
        localtime_r(&now_time_t, &localTime); // Linux/Mac safe version
#endif

        _year = 1900 + localTime.tm_year; // Adjust year
        _month = 1 + localTime.tm_mon;    // Adjust mon th (0–11 → 1–12)
        _day = localTime.tm_mday;
    }

    // ____________________________________________
    clsDate(std::string date)
    {
        std::vector<std::string> vDate = clsString::splitString(date, "/");

        if (vDate.size() == 3)
        {
            _day = static_cast<short>(std::stoi(vDate[0]));
            _month = static_cast<short>(std::stoi(vDate[1]));
            _year = static_cast<short>(std::stoi(vDate[2]));
        }
    }
    // ____________________________________________
    clsDate(short day, short month, short year)
        : _day(day), _month(month), _year(year)
    {
    }

    // ____________________________________________
    void setDay(short day) { _day = day; }
    void setMonth(short month) { _month = month; }
    void setYear(short year) { _year = year; }

    // ____________________________________________
    short getDay() const { return _day; }
    short getMonth() const { return _month; }
    short getYear() const { return _year; }

    // ____________________________________________
    static std::string dateToString(const clsDate &date, std::string sep = "/")
    {
        return std::to_string(date.getDay()) + sep +
               std::to_string(date.getMonth()) + sep +
               std::to_string(date.getYear());
    }

    // ____________________________________________
    std::string dateToString() const
    {
        return dateToString(*this);
    }

    void print() const
    {
        std::cout << dateToString();
    }

    // ____________________________________________
    // Function to get the current time
    static string getCurrentTime()
    {
        using namespace chrono;

        // Get the current system time.
        time_t currentTime = system_clock::to_time_t(system_clock::now());

        // Convert it to the computer's local time safely.
        tm localTime{};
#if defined(_WIN32) || defined(_WIN64)
        localtime_s(&localTime, &currentTime);
#else
        localtime_r(&currentTime, &localTime);
#endif

        // Format the result as HH:MM:SS.
        ostringstream formattedTime;
        formattedTime << setfill('0')
                      << setw(2) << localTime.tm_hour << ":"
                      << setw(2) << localTime.tm_min << ":"
                      << setw(2) << localTime.tm_sec;

        return formattedTime.str();
    }
};
