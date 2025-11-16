// Time.cpp
//
// This file implements the Time class, which represents a specific time of day
// using hours and minutes. It includes methods to get and set the time components.
//
// Version
// 01 06/03/2025 Nirmal Paul
//    Initial release
//---------------------------------------------------------------------------------

#include "Time.h"

//---------------------------------------------------------------------------------

Time::Time()
{
    m_minute = 0;
    m_hour = 0;
}

//---------------------------------------------------------------------------------

Time::Time(int minute, int hour)
{
    m_minute = minute;
    m_hour = hour;
}

//---------------------------------------------------------------------------------

int Time::GetMinute() const
{
    return m_minute;
}

//---------------------------------------------------------------------------------

int Time::GetHour() const
{
    return m_hour;
}

//---------------------------------------------------------------------------------

void Time::SetMinute(int minute)
{
    m_minute = minute;
}

//---------------------------------------------------------------------------------

void Time::SetHour(int hour)
{
    m_hour = hour;
}

//---------------------------------------------------------------------------------

bool operator<(const Time &lhs, const Time &rhs)
{
    if (lhs.GetHour() != rhs.GetHour())
    {
        return lhs.GetHour() < rhs.GetHour();
    }
    return lhs.GetMinute() < rhs.GetMinute();
}

//---------------------------------------------------------------------------------

bool operator>(const Time &lhs, const Time &rhs)
{
    if (lhs.GetHour() != rhs.GetHour())
    {
        return lhs.GetHour() > rhs.GetHour();
    }
    return lhs.GetMinute() > rhs.GetMinute();
}

//---------------------------------------------------------------------------------

bool operator==(const Time &lhs, const Time &rhs)
{
    return lhs.GetHour() == rhs.GetHour() && lhs.GetMinute() == rhs.GetMinute();
}

//---------------------------------------------------------------------------------

ostream &operator << (ostream &os, const Time &time)
{
    os << std::setw(2) << std::setfill('0') << time.GetHour() << ":"
       << std::setw(2) << std::setfill('0') << time.GetMinute();
    return os;
}
