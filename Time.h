#ifndef TIME_H_INCLUDED
#define TIME_H_INCLUDED

//---------------------------------------------------------------------------------

#include <iostream>
#include <string>
#include <iomanip>

using std::istream;
using std::ostream;
using std::string;

//---------------------------------------------------------------------------------

    /**
     * @class Time
     * @brief Represents time with hour and minute
     *
     * This class stores the details of time: Hour and Minute,
     * along with methods to access and modify these attributes
     *
     * @author Nirmal Paul
     * @version 1.0
     * @date 20/10/2025
     *
     * @author Nirmal Paul
     * @version 2.0
     * @date 16/11/2025
     * Added overloaded operator
     *
     * @todo None
     * @bug None known at this time
     */

class Time
{
public:

    /**
     * @brief Constructs a default Time object with uninitialized hour and minute.
     */
    Time();

    /**
     * @brief Constructs a Time object with specified hour and minute.
     *
     * @param minute The initial minute value.
     * @param hour The initial hour value.
     */
    Time(int minute, int hour);

    /**
     * @brief Retrieves the minute of the time.
     *
     * @return The minute as an integer.
     */
    int GetMinute() const;

    /**
     * @brief Retrieves the hour of the time.
     *
     * @return The hour as an integer.
     */
    int GetHour() const;

    /**
     * @brief Sets the minute of the time.
     *
     * @param minute The minute to be set.
     */
    void SetMinute(int minute);

    /**
     * @brief Sets the hour of the time.
     *
     * @param hour The hour to be set.
     */
    void SetHour(int hour);

private:

    int m_minute;
    int m_hour;
};

//---------------------------------------------------------------------------------
// Overloaded operators for Time

/**
 * \brief Less than operator, compares two Time objects by their time values
 *
 * \param lhs The left-hand side Time object
 * \param rhs The right-hand side Time object
 * \return True if lhs is earlier than rhs, false otherwise
 */
bool operator<(const Time &lhs, const Time &rhs);

//---------------------------------------------------------------------------------

/**
 * \brief Greater than operator, compares two Time objects by their time values
 *
 * \param lhs The left-hand side Time object
 * \param rhs The right-hand side Time object
 * \return True if lhs is later than rhs, false otherwise
 */
bool operator>(const Time &lhs, const Time &rhs);

//---------------------------------------------------------------------------------

/**
 * \brief Equality operator, checks if two Time objects have the same time
 *
 * \param lhs The left-hand side Time object
 * \param rhs The right-hand side Time object
 * \return True if lhs and rhs represent the same time, false otherwise
 */
bool operator==(const Time &lhs, const Time &rhs);

//---------------------------------------------------------------------------------

/**
 * \brief Overloaded output stream operator for the Time class
 *
 * \param os The output stream where data will be written
 * \param time The Time object to be outputted
 * \return A reference to the output stream
 */
ostream &operator<<(ostream &os, const Time &time);

#endif // TIME_H_INCLUDED
