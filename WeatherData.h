#ifndef WEATHERDATA_H_INCLUDED
#define WEATHERDATA_H_INCLUDED

//---------------------------------------------------------------------------------

#include "Date.h"
#include "Time.h"
#include "Vector.h"

//---------------------------------------------------------------------------------

    /**
     * @class WeatherData
     * @brief Represents date, time, wind speed, air temperature, and solar radiation for weather
     *
     * This class handle and store weather information for analysis and computing in the program
     *
     * @author Nirmal Paul
     * @version 1.0
     * @date 10/11/2025
     *
     * @author Nirmal Paul
     * @version 2.0
     * @date 16/11/2025
     * Added overloaded operator
     *
     * @todo None
     * @bug None known at this time
     */

class WeatherData
{
public:

    /**
     * @brief Constructs a WeatherData object with default values.
     */
    WeatherData();

    /**
     * @brief Constructs a WeatherData object with specified values.
     *
     * @param date The date for the weather data.
     * @param time The time for the weather data.
     * @param windSpeed The wind speed in m/s.
     * @param airTemperature The air temperature in degrees Celsius.
     * @param solarRadiation The solar radiation in W/m².
     */
    WeatherData(const Date &date, const Time &time, float windSpeed, float airTemperature, float solarRadiation);

    /**
     * @brief Retrieves the Date associated with the WeatherData.
     *
     * @return A reference to the Date object.
     */
    const Date &GetDate() const;

    /**
     * @brief Retrieves the Time associated with the WeatherData.
     *
     * @return A reference to the Time object.
     */
    const Time &GetTime() const;

    /**
     * @brief Retrieves the wind speed.
     *
     * @return The wind speed in m/s.
     */
    float GetWindSpeed() const;

    /**
     * @brief Retrieves the air temperature.
     *
     * @return The air temperature in degrees Celsius.
     */
    float GetAirTemperature() const;

    /**
     * @brief Retrieves the solar radiation.
     *
     * @return The solar radiation in W/m².
     */
    float GetSolarRadiation() const;

    /**
     * @brief Sets the date for the WeatherData.
     *
     * @param date The Date to set.
     */
    void SetDate(const Date &date);

    /**
     * @brief Sets the time for the WeatherData.
     *
     * @param time The Time to set.
     */
    void SetTime(const Time &time);

    /**
     * @brief Sets the wind speed.
     *
     * @param windSpeed The wind speed in m/s.
     */
    void SetWindSpeed(float windSpeed);

    /**
     * @brief Sets the air temperature.
     *
     * @param airTemperature The air temperature in degrees Celsius.
     */
    void SetAirTemperature(float airTemperature);

    /**
     * @brief Sets the solar radiation.
     *
     * @param solarRadiation The solar radiation in W/m².
     */
    void SetSolarRadiation(float solarRadiation);

private:

    Date m_date;
    Time m_time;
    float m_windSpeed;
    float m_airTemperature;
    float m_solarRadiation;
};

//---------------------------------------------------------------------------------
// Overloaded operators for WeatherData

/**
 * \brief Less than operator, compares two WeatherData objects by their data values
 *
 * \param lhs The left-hand side WeatherData object
 * \param rhs The right-hand side WeatherData object
 * \return True if lhs is considered less than rhs, based on specific comparison criteria
 */
bool operator<(const WeatherData &lhs, const WeatherData &rhs);

//---------------------------------------------------------------------------------

/**
 * \brief Greater than operator, compares two WeatherData objects by their data values
 *
 * \param lhs The left-hand side WeatherData object
 * \param rhs The right-hand side WeatherData object
 * \return True if lhs is considered greater than rhs, based on specific comparison criteria
 */
bool operator>(const WeatherData &lhs, const WeatherData &rhs);

//---------------------------------------------------------------------------------

/**
 * \brief Equality operator, checks if two WeatherData objects represent the same data
 *
 * \param lhs The left-hand side WeatherData object
 * \param rhs The right-hand side WeatherData object
 * \return True if lhs and rhs represent the same data, false otherwise
 */
bool operator==(const WeatherData &lhs, const WeatherData &rhs);

#endif // WEATHERDATA_H_INCLUDED
