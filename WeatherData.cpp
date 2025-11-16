// WeatherData.cpp
//
// This file implements the WeatherData class, which represents weather data for a
// specific point in time, including wind speed, air temperature, and solar radiation.
//
// Version
// 01 16/11/2025 Nirmal Paul
//    Initial release
//---------------------------------------------------------------------------------

#include "WeatherData.h"

//---------------------------------------------------------------------------------

WeatherData::WeatherData()
{
    m_windSpeed = 0.0f;
    m_airTemperature = 0.0f;
    m_solarRadiation = 0.0f;
}

//---------------------------------------------------------------------------------

WeatherData::WeatherData(const Date &date,
                         const Time &time,
                         const float windSpeed,
                         const float airTemperature,
                         const float solarRadiation)
{
    m_date = date;
    m_time = time;
    m_windSpeed = windSpeed;
    m_airTemperature = airTemperature;
    m_solarRadiation = solarRadiation;
}

//---------------------------------------------------------------------------------

const Date &WeatherData::GetDate() const
{
    return m_date;
}

//---------------------------------------------------------------------------------

const Time &WeatherData::GetTime() const
{
    return m_time;
}

//---------------------------------------------------------------------------------

float WeatherData::GetWindSpeed() const
{
    return m_windSpeed;
}

//---------------------------------------------------------------------------------

float WeatherData::GetAirTemperature() const
{
    return m_airTemperature;
}

//---------------------------------------------------------------------------------

float WeatherData::GetSolarRadiation() const
{
    return m_solarRadiation;
}

//---------------------------------------------------------------------------------

void WeatherData::SetDate(const Date &date)
{
    m_date = date;
}

//---------------------------------------------------------------------------------

void WeatherData::SetTime(const Time &time)
{
    m_time = time;
}

//---------------------------------------------------------------------------------

void WeatherData::SetWindSpeed(const float windSpeed)
{
    m_windSpeed = windSpeed;
}

//---------------------------------------------------------------------------------

void WeatherData::SetAirTemperature(const float airTemperature)
{
    m_airTemperature = airTemperature;
}

//---------------------------------------------------------------------------------

void WeatherData::SetSolarRadiation(const float solarRadiation)
{
    m_solarRadiation = solarRadiation;
}

//---------------------------------------------------------------------------------

bool operator<(const WeatherData &lhs, const WeatherData &rhs)
{
    if (lhs.GetDate() != rhs.GetDate())
    {
        return lhs.GetDate() < rhs.GetDate();
    }
    return lhs.GetTime() < rhs.GetTime();
}

//---------------------------------------------------------------------------------

bool operator>(const WeatherData &lhs, const WeatherData &rhs)
{
    if (lhs.GetDate() != rhs.GetDate())
    {
        return lhs.GetDate() > rhs.GetDate();
    }
    return lhs.GetTime() > rhs.GetTime();
}

//---------------------------------------------------------------------------------

bool operator==(const WeatherData &lhs, const WeatherData &rhs)
{
    return lhs.GetDate() == rhs.GetDate() && lhs.GetTime() == rhs.GetTime();
}
