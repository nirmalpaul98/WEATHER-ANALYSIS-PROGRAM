// Date.cpp
//
// This file implements the Date class, which represents a date with day,
// month, and year attributes. It provides methods to set and get
// these values, along with overloaded stream operators for input and output.
//
// Version
// 01 16/11/2025 Nirmal Paul
//    Initial release
//---------------------------------------------------------------------------------

#include "Date.h"

//---------------------------------------------------------------------------------

Date::Date()
{
    m_day = 0;
    m_month = 0;
    m_year = 0000;
}

//---------------------------------------------------------------------------------

Date::Date(int day, int month, int year)
{
    m_day = day;
    m_month = month;
    m_year = year;
}

//---------------------------------------------------------------------------------

int Date::GetDay() const
{
    return m_day;
}

//---------------------------------------------------------------------------------

int Date::GetMonth() const
{
    return m_month;
}

//---------------------------------------------------------------------------------

int Date::GetYear() const
{
    return m_year;
}

//---------------------------------------------------------------------------------

void Date::SetDay(int day)
{
    m_day = day;
}

//---------------------------------------------------------------------------------

void Date::SetMonth(int month)
{
    m_month = month;
}

//---------------------------------------------------------------------------------

void Date::SetYear(int year)
{
    m_year = year;
}

//---------------------------------------------------------------------------------

bool operator<(const Date &lhs, const Date &rhs)
{
    if (lhs.GetYear() != rhs.GetYear())
    {
        return lhs.GetYear() < rhs.GetYear();
    }
    if (lhs.GetMonth() != rhs.GetMonth())
    {
        return lhs.GetMonth() < rhs.GetMonth();
    }
    return lhs.GetDay() < rhs.GetDay();
}

//---------------------------------------------------------------------------------

bool operator>(const Date &lhs, const Date &rhs)
{
    return rhs < lhs;
}

//---------------------------------------------------------------------------------

bool operator==(const Date &lhs, const Date &rhs)
{
    return lhs.GetYear() == rhs.GetYear() &&
           lhs.GetMonth() == rhs.GetMonth() &&
           lhs.GetDay() == rhs.GetDay();
}

//---------------------------------------------------------------------------------

bool operator!=(const Date &lhs, const Date &rhs)
{
    return !(lhs == rhs);
}

//---------------------------------------------------------------------------------

ostream &operator << (ostream &os, const Date &date)
{
    os << date.GetDay() << "/" << date.GetMonth() << "/" << date.GetYear();
    return os;
}
