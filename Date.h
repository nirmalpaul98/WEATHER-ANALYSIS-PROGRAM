#ifndef DATE_H_INCLUDED
#define DATE_H_INCLUDED

//---------------------------------------------------------------------------------

#include <iostream>
#include <string>

using std::istream;
using std::ostream;
using std::string;

//---------------------------------------------------------------------------------

    /**
     * @class Date
     * @brief Represents a date with day, month, and year.
     *
     * This class stores the details of a date, including the day, month, and year,
     * and provides methods to access and modify these attributes.
     *
     * @version 2.0
     * @date 16/11/2025
     *
     * @author Nirmal Paul
     */
class Date
{
public:
    /**
     * @brief Default constructor for Date.
     */
    Date();

    /**
     * @brief Constructs a Date with specific day, month, and year.
     *
     * @param day The day of the month.
     * @param month The month of the year.
     * @param year The year.
     */
    Date(int day, int month, int year);

    /**
     * @brief Gets the day of the date.
     *
     * @return The day as an integer.
     */
    int GetDay() const;

    /**
     * @brief Gets the month of the date.
     *
     * @return The month as an integer.
     */
    int GetMonth() const;

    /**
     * @brief Gets the year of the date.
     *
     * @return The year as an integer.
     */
    int GetYear() const;

    /**
     * @brief Sets the day of the date.
     *
     * @param day The day to set.
     */
    void SetDay(int day);

    /**
     * @brief Sets the month of the date.
     *
     * @param month The month to set.
     */
    void SetMonth(int month);

    /**
     * @brief Sets the year of the date.
     *
     * @param year The year to set.
     */
    void SetYear(int year);

private:

    int m_day;
    int m_month;
    int m_year;
};

//---------------------------------------------------------------------------------
// Overloaded operators for Date

/**
 * \brief Less than operator, compares two Date objects by their date values
 *
 * \param lhs The left-hand side Date object
 * \param rhs The right-hand side Date object
 * \return True if lhs is earlier than rhs, false otherwise
 */
bool operator<(const Date &lhs, const Date &rhs);

//---------------------------------------------------------------------------------

/**
 * \brief Greater than operator, compares two Date objects by their date values
 *
 * \param lhs The left-hand side Date object
 * \param rhs The right-hand side Date object
 * \return True if lhs is later than rhs, false otherwise
 */
bool operator>(const Date &lhs, const Date &rhs);

//---------------------------------------------------------------------------------

/**
 * \brief Equality operator, checks if two Date objects have the same date
 *
 * \param lhs The left-hand side Date object
 * \param rhs The right-hand side Date object
 * \return True if lhs and rhs are the same date, false otherwise
 */
bool operator==(const Date &lhs, const Date &rhs);

//---------------------------------------------------------------------------------

/**
 * \brief Inequality operator, checks if two Date objects do not have the same date
 *
 * \param lhs The left-hand side Date object
 * \param rhs The right-hand side Date object
 * \return True if lhs and rhs are different dates, false otherwise
 */
bool operator!=(const Date &lhs, const Date &rhs);

//---------------------------------------------------------------------------------

/**
 * \brief Output stream operator, formats and outputs Date to ostream
 *
 * \param os The output stream to write to
 * \param date The Date object to output
 * \return Reference to the output stream
 */
ostream &operator<<(ostream &os, const Date &date);

#endif // DATE_H_INCLUDED
