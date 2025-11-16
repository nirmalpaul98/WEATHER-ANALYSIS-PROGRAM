#ifndef WEATHERMENU_H_INCLUDED
#define WEATHERMENU_H_INCLUDED

//---------------------------------------------------------------------------------

#include "WeatherUtilities.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>

using std::cin;
using std::string;
using std::setprecision;
using std::fixed;

//---------------------------------------------------------------------------------

    /**
     * @class WeatherMenu
     * @brief Handles the user interface for weather data analysis.
     *
     * This class is responsible for displaying the menu and processing user input
     * to calculate and display weather data
     *
     * @author Nirmal Paul
     * @version 1.0
     * @date 16/11/2025
     *
     * @todo None
     * @bug None known at this time
     */

class WeatherMenu
{
public:

    /**
     * @brief Constructs a WeatherMenu object with a reference to WeatherUtilities.
     *
     * @param weatherUtilities A reference to a WeatherUtilities object for processing weather data.
     */
    WeatherMenu(WeatherUtilities &weatherUtilities);

    /**
     * @brief Starts the main menu loop and processes user choices.
     */
    void Run();

private:

    WeatherUtilities &m_weatherUtilities; /// Reference to the WeatherUtilities object to process data.

    /**
     * @brief Displays the main menu with options for weather data analysis.
     */
    void DisplayMenu() const;

    /**
     * @brief Processes the user's menu choice.
     *
     * @param choice The selected menu option.
     */
    void ProcessChoice(int choice) const;

    /**
     * @brief Displays the average wind speed for the specified period.
     */
    void GetAverageWindSpeed() const;

    /**
     * @brief Displays the average air temperature for each month.
     */
    void GetMonthlyTemperatures() const;

    /**
     * @brief Displays the total solar radiation for each month.
     */
    void GetMonthlySPCC() const;

    /**
     * @brief Exports data (wind speed, temperature, solar radiation) to a CSV file.
     */
    void GetMonthlyData() const;

    /**
     * @brief Retrieves the name of a month based on its number (1-12).
     *
     * @param month The month number, where 1 represents January and 12 represents December.
     * @return The name of the month as a string.
     */
    string GetMonthName(int month) const;
};

#endif // WEATHERMENU_H_INCLUDED
