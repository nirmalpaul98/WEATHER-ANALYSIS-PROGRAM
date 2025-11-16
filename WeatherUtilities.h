#ifndef WEATHERUTILITIES_H
#define WEATHERUTILITIES_H

//---------------------------------------------------------------------------------

#include "WeatherData.h"
#include "Vector.h"
#include "Map.h"
#include "Bst.h"

#include <fstream>
#include <sstream>
#include <cmath>
#include <string>

using std::string;
using std::fstream;
using std::cerr;
using std::cout;
using std::endl;

//---------------------------------------------------------------------------------

    /**
     * @class WeatherUtilities
     * @brief Provides utilities for loading and processing weather data.
     *
     * This class handles loading weather data from a file and provides methods to calculate
     * statistics
     *
     * @author Nirmal Paul
     * @version 1.0
     * @date 06/10/2025
     *
     * @author Nirmal Paul
     * @version 2.0
     * @date 18/10/2025
     * Added nest map with vector and sort data to insert into bst
     *
     * @author Nirmal Paul
     * @version 3.0
     * @date 16/11/2025
     * Change to nested map with bst and added function pointer with
     * static members. Also change option 1 - 3 logic to accommodate
     * nested map with bst and function pointer
     *
     * @todo None
     * @bug None known at this time
     */

class WeatherUtilities {
public:

    /**
     * @brief Constructs a WeatherUtilities object.
     */
    WeatherUtilities();

    /**
     * @brief Loads weather data from a specified file.
     *
     * @param filename Name of the file to load weather data from.
     * @return True if data is loaded successfully; false otherwise.
     */
    bool LoadData(const string &filename);

    /**
     * @brief Calculates the average wind speed and its standard deviation for a given month and year.
     *
     * @param month The month for calculation.
     * @param year The year for calculation.
     * @param avgSpeed Stores the calculated average wind speed.
     * @param stdDev Stores the calculated standard deviation of wind speed.
     * @return True if data for the specified month and year is available; false otherwise.
     */
    bool GetAverageWindSpeed(int month, int year, double &avgSpeed, double &stdDev) const;

    /**
     * @brief Calculates the average air temperature and its standard deviation for each month of a given year.
     *
     * @param year The year for which monthly averages are calculated.
     * @param avgTemps Vector storing the monthly average temperatures.
     * @param stdDevs Vector storing the monthly standard deviations.
     * @return True if data for the specified year is found; false otherwise.
     */
    bool GetMonthlyTemperatures(int year, Vector<double> &avgTemps, Vector<double> &stdDevs) const;

    /**
     * @brief Computes correlation coefficients for wind speed, air temperature, and solar radiation for a specified month.
     *
     * @param month The month (1-12) for correlation calculation.
     * @param correlationST Stores the correlation between wind speed and temperature.
     * @param correlationSR Stores the correlation between wind speed and solar radiation.
     * @param correlationTR Stores the correlation between temperature and solar radiation.
     * @return True if sufficient data for correlation is available; false otherwise.
     */
    bool GetMonthlyCorrelations(int month, double &correlationST, double &correlationSR, double &correlationTR) const;

    /**
     * @brief Exports weather data for wind speed, air temperature, and solar radiation for each month of a given year.
     *
     * @param year The year for which data is retrieved.
     * @param avgWindSpeeds Vector to store average wind speeds.
     * @param avgTemps Vector to store average temperatures.
     * @param totalRadiation Vector to store total solar radiation.
     * @param madWindSpeeds Vector to store mean absolute deviation for wind speeds.
     * @param madTemps Vector to store mean absolute deviation for temperatures.
     * @param stdDevWindSpeeds Vector to store standard deviation for wind speeds.
     * @param stdDevTemps Vector to store standard deviation for temperatures.
     * @return True if data for the specified year is found; false otherwise.
     */
    bool GetMonthlyData(int year, Vector<double> &avgWindSpeeds,
                        Vector<double> &avgTemps, Vector<double> &totalRadiation,
                        Vector<double> &madWindSpeeds, Vector<double> &madTemps,
                        Vector<double> &stdDevWindSpeeds, Vector<double> &stdDevTemps) const;

private:

    Map<int, Map<int, Bst<WeatherData>>> m_dataByYearMonth; /// Organizes data by year and month.

    /// Static Members for Callback
    static Vector<double> *s_sortedWindSpeeds;
    static Vector<double> *s_sortedTemps;
    static Vector<double> *s_windSpeedsForCorrelation;
    static Vector<double> *s_temperaturesForCorrelation;
    static Vector<double> *s_solarRadiationForCorrelation;
    static Vector<double> *s_monthlyRadiation;

    /**
     * @brief Collects wind speed from a WeatherData object for statistical analysis.
     *
     * @param data WeatherData object used to collect wind speed.
     */
    static void CollectWindSpeeds(const WeatherData &data);

    /**
     * @brief Collects air temperature from a WeatherData object for statistical analysis.
     *
     * @param data WeatherData object used to collect temperature.
     */
    static void CollectTemperatures(const WeatherData &data);

    /**
     * @brief Collects wind speed for correlation analysis from WeatherData.
     *
     * @param data WeatherData object used to collect wind speed for correlation.
     */
    static void CollectWindSpeedsForCorrelation(const WeatherData &data);

    /**
     * @brief Collects air temperature for correlation analysis from WeatherData.
     *
     * @param data WeatherData object used to collect temperature for correlation.
     */
    static void CollectTemperaturesForCorrelation(const WeatherData &data);

    /**
     * @brief Collects solar radiation for correlation analysis from WeatherData.
     *
     * @param data WeatherData object used to collect solar radiation for correlation.
     */
    static void CollectSolarRadiationForCorrelation(const WeatherData &data);

    /**
     * @brief Collects solar radiation data from a WeatherData object for statistical analysis.
     *
     * @param data WeatherData object used to collect solar radiation.
     */
    static void CollectSolarRadiation(const WeatherData &data);

    /**
     * @brief Parses a date and time string into Date and Time objects.
     *
     * @param dateTimeStr The string containing date and time.
     * @param date The Date object to store parsed data.
     * @param time The Time object to store parsed data.
     * @return True if parsing is successful; false otherwise.
     */
    bool ParseDateTime(const string &dateTimeStr, Date &date, Time &time);

    /**
     * @brief Retrieves weather data for a specific year and month in the form of a BST.
     *
     * @param year The year to retrieve data for.
     * @param month The month to retrieve data for.
     * @param monthBst Reference to store the retrieved BST data.
     * @return True if data for the specified month and year is available; false otherwise.
     */
    bool GetWeatherData(int year, int month, Bst<WeatherData> &monthBst) const;

    /**
     * @brief Calculates the average of a vector of values.
     *
     * @param values Vector containing values for averaging.
     * @return The calculated average as a double.
     */
    double CalculateAverage(const Vector<double> &values) const;

    /**
     * @brief Calculates the standard deviation of a vector of values.
     *
     * @param values Vector containing values for calculation.
     * @param average The average used in the calculation.
     * @return The calculated standard deviation as a double.
     */
    double CalculateStandardDeviation(const Vector<double> &values, double average) const;

    /**
     * @brief Calculates the Mean Absolute Deviation (MAD) of a vector of values.
     *
     * @param values Vector containing values for MAD calculation.
     * @param average The average used in the calculation.
     * @return The calculated MAD as a double.
     */
    double CalculateMAD(const Vector<double> &values, double average) const;

    /**
     * @brief Calculates the Sample Pearson Correlation Coefficient (sPCC) between two sets of values.
     *
     * @param xValues First set of values for correlation calculation.
     * @param yValues Second set of values for correlation calculation.
     * @return The calculated sPCC as a double.
     */
    double CalculateSPCC(const Vector<double> &xValues, const Vector<double> &yValues) const;

};

#endif // WEATHERUTILITIES_H
