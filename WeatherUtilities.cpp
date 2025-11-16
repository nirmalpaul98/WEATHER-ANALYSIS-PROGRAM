// WeatherUtilities.cpp
//
// This file implements the WeatherUtilities class, which provides various functions to
// load, process, and analyze weather data, including calculating averages, standard
// deviations, and solar radiation totals for specific periods.
//
// Version
// 01 16/11/2025 Nirmal Paul
//    Initial release
//---------------------------------------------------------------------------------

#include "WeatherUtilities.h"

//---------------------------------------------------------------------------------

WeatherUtilities::WeatherUtilities() {}

//---------------------------------------------------------------------------------

bool WeatherUtilities::LoadData(const string &filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error: Unable to open file " << filename << endl;
        return false;
    }

    cout << "File opened successfully: " << filename << endl;

    string line;
    int lineCount = 0;

    // Read the header line to identify column indices
    getline(file, line);
    std::istringstream headerStream(line);
    Vector<string> headers;
    string header;

    // Initialize indices to -1 to indicate not found
    int wastIndex = -1, windSpeedIndex = -1, solarRadiationIndex = -1, temperatureIndex = -1;

    int colIndex = 0;
    while (getline(headerStream, header, ','))
    {
        headers.Add(header);

        if (header == "WAST")
        {
            wastIndex = colIndex;
        }
        else if (header == "S" || header == "Wind_Speed")
        {
            windSpeedIndex = colIndex;
        }
        else if (header == "SR" || header == "Solar_Rad")
        {
            solarRadiationIndex = colIndex;
        }
        else if (header == "T")
        {
            temperatureIndex = colIndex;
        }
        colIndex++;
    }

    // Check if all required columns are present
    if (wastIndex == -1 || windSpeedIndex == -1 || solarRadiationIndex == -1 || temperatureIndex == -1)
    {
        std::cerr << "Error: Missing required columns in the file header" << endl;
        return false;
    }

    cout << "Header parsed successfully: " << line << endl;

    int totalRecords = 0;

    // Process each data row
    while (std::getline(file, line))
    {
        lineCount++;
        std::istringstream rowStream(line);
        Vector<string> rowValues;
        string value;

        // Read each value in the row
        while (getline(rowStream, value, ','))
        {
            rowValues.Add(value);
        }

        // Find the largest index among wastIndex, windSpeedIndex, solarRadiationIndex, temperatureIndex
        int maxIndex = wastIndex;
        if (windSpeedIndex > maxIndex)
        {
            maxIndex = windSpeedIndex;
        }
        if (solarRadiationIndex > maxIndex)
        {
            maxIndex = solarRadiationIndex;
        }
        if (temperatureIndex > maxIndex)
        {
            maxIndex = temperatureIndex;
        }

        // Check if the row has the correct number of columns
        if (rowValues.GetSize() <= maxIndex)
        {
            std::cerr << "Error: Incomplete data on line " << lineCount << endl;
            continue;
        }

        // Parse the values based on the identified indices
        string dateTimeStr;
        rowValues.At(wastIndex, dateTimeStr);

        string windSpeedStr;
        rowValues.At(windSpeedIndex, windSpeedStr);

        string solarRadiationStr;
        rowValues.At(solarRadiationIndex, solarRadiationStr);

        string temperatureStr;
        rowValues.At(temperatureIndex, temperatureStr);

        // Skip line if the fields contain N/A or empty
        if (windSpeedStr == "N/A" || windSpeedStr.empty() ||
            solarRadiationStr == "N/A" || solarRadiationStr.empty() ||
            temperatureStr == "N/A" || temperatureStr.empty())
        {
            continue;
        }

        // Convert wind speed, solar radiation, and temperature to doubles
        double windSpeed = std::stod(windSpeedStr);
        double solarRadiation = std::stod(solarRadiationStr);
        double temperature = std::stod(temperatureStr);

        // Parse date and time
        Date date;
        Time time;
        if (!ParseDateTime(dateTimeStr, date, time))
        {
            std::cerr << "Error parsing date/time string on line " << lineCount << endl;
            continue;
        }

        // Create a WeatherData object
        WeatherData data(date, time, windSpeed, temperature, solarRadiation);

        // Extract year and month from the Date object
        int year = date.GetYear();
        int month = date.GetMonth();

        // Insert the WeatherData into the nested Map and Bst
        Map<int, Bst<WeatherData>> &yearMap = m_dataByYearMonth[year];
        Bst<WeatherData> &monthBst = yearMap[month];
        monthBst.Insert(data);

        totalRecords++;

        if (lineCount % 10000 == 0)
        {
            cout << "Processed " << lineCount << " lines" << endl;
        }
    }

    cout << "Total lines processed: " << lineCount << endl;
    cout << "Total records loaded: " << totalRecords << endl;
    cout << endl;

    return totalRecords > 0;
}

//---------------------------------------------------------------------------------

bool WeatherUtilities::ParseDateTime(const string &dateTimeStr, Date &date, Time &time)
{
    std::istringstream iss(dateTimeStr);
    string dateStr, timeStr;

    if (!getline(iss, dateStr, ' ') || !getline(iss, timeStr))
    {
        return false;
    }

    std::istringstream dateStream(dateStr);
    string dayStr, monthStr, yearStr;
    if (!getline(dateStream, dayStr, '/') ||
        !getline(dateStream, monthStr, '/') ||
        !getline(dateStream, yearStr))
    {
        return false;
    }

    std::istringstream timeStream(timeStr);
    string hourStr, minuteStr;
    if (!getline(timeStream, hourStr, ':') || !getline(timeStream, minuteStr))
    {
        return false;
    }

    date = Date(stoi(dayStr), stoi(monthStr), stoi(yearStr));
    time = Time(stoi(hourStr), stoi(minuteStr));

    return true;
}

//---------------------------------------------------------------------------------

// Initialize static members
Vector<double> *WeatherUtilities::s_sortedWindSpeeds = nullptr;
Vector<double> *WeatherUtilities::s_sortedTemps = nullptr;
Vector<double> *WeatherUtilities::s_windSpeedsForCorrelation = nullptr;
Vector<double> *WeatherUtilities::s_temperaturesForCorrelation = nullptr;
Vector<double> *WeatherUtilities::s_solarRadiationForCorrelation = nullptr;
Vector<double> *WeatherUtilities::s_monthlyRadiation = nullptr;

//---------------------------------------------------------------------------------
// Function Pointer

// Function to Collect Wind Speeds
void WeatherUtilities::CollectWindSpeeds(const WeatherData &data)
{
    if (s_sortedWindSpeeds != nullptr)
    {
        s_sortedWindSpeeds->Add(data.GetWindSpeed() * 3.6); // Convert m/s to km/h
    }
}

// Function to Collect Temperatures
void WeatherUtilities::CollectTemperatures(const WeatherData &data)
{
    if (s_sortedTemps != nullptr)
    {
        s_sortedTemps->Add(data.GetAirTemperature());
    }
}

// Function to Collect Wind Speeds for Correlation
void WeatherUtilities::CollectWindSpeedsForCorrelation(const WeatherData &data)
{
    if (s_windSpeedsForCorrelation != nullptr)
    {
        s_windSpeedsForCorrelation->Add(data.GetWindSpeed() * 3.6); // Convert m/s to km/h
    }
}

// Function to Collect Temperatures for Correlation
void WeatherUtilities::CollectTemperaturesForCorrelation(const WeatherData &data)
{
    if (s_temperaturesForCorrelation != nullptr)
    {
        s_temperaturesForCorrelation->Add(data.GetAirTemperature());
    }
}

// Function to Collect Solar Radiation for Correlation
void WeatherUtilities::CollectSolarRadiationForCorrelation(const WeatherData &data)
{
    if (s_solarRadiationForCorrelation != nullptr)
    {
        s_solarRadiationForCorrelation->Add(data.GetSolarRadiation());
    }
}

// Function to collect solar radiation
void WeatherUtilities::CollectSolarRadiation(const WeatherData &data)
{
    if (s_monthlyRadiation != nullptr)
    {
        s_monthlyRadiation->Add(data.GetSolarRadiation());
    }
}

//---------------------------------------------------------------------------------
// Menu Option 1: GetAverageWindSpeed
bool WeatherUtilities::GetAverageWindSpeed(int month, int year, double &avgSpeed, double &stdDev) const
{
    Bst<WeatherData> monthBst;
    if (!GetWeatherData(year, month, monthBst))
    {
        return false;
    }

    if (monthBst.IsEmpty())
    {
        return false;
    }

    Vector<double> windSpeeds; // Temporary storage
    WeatherUtilities::s_sortedWindSpeeds = &windSpeeds; // Set the function pointer

    // Traverse the Bst in-order using function pointer
    monthBst.inOrder(WeatherUtilities::CollectWindSpeeds);

    WeatherUtilities::s_sortedWindSpeeds = nullptr;

    // Calculate average and standard deviation
    avgSpeed = CalculateAverage(windSpeeds);
    stdDev = CalculateStandardDeviation(windSpeeds, avgSpeed);
    return true;
}

//---------------------------------------------------------------------------------
// Menu Option 2: GetMonthlyTemperatures
bool WeatherUtilities::GetMonthlyTemperatures(int year, Vector<double> &avgTemps, Vector<double> &stdDevs) const
{
    for (int month = 1; month <= 12; ++month)
    {
        // Retrieve the Bst year and month
        Bst<WeatherData> monthBst;
        if (!GetWeatherData(year, month, monthBst) || monthBst.IsEmpty())
        {
            avgTemps.Add(-1.0);
            stdDevs.Add(-1.0);
            continue;
        }

        Vector<double> temperatures; // Temporary storage
        WeatherUtilities::s_sortedTemps = &temperatures; // Set the function pointer

        // Traverse the Bst in-order using function pointer
        monthBst.inOrder(WeatherUtilities::CollectTemperatures);

        WeatherUtilities::s_sortedTemps = nullptr;

        // Calculate average and standard deviation
        double avgTemp = CalculateAverage(temperatures);
        double stdDevTemp = CalculateStandardDeviation(temperatures, avgTemp);

        avgTemps.Add(avgTemp);
        stdDevs.Add(stdDevTemp);
    }

    // Check whether there is month
    bool dataFound = false;
    for (int i = 0; i < avgTemps.GetSize(); ++i)
    {
        double temp;
        avgTemps.At(i, temp);
        if (temp != -1.0)
        {
            dataFound = true;
            break;
        }
    }

    return dataFound;
}

//---------------------------------------------------------------------------------
// Menu Option 3: GetMonthlySPCC
bool WeatherUtilities::GetMonthlyCorrelations(int month,
                                              double &correlationST,
                                              double &correlationSR,
                                              double &correlationTR) const
{
    Vector<double> windSpeeds, temperatures, solarRadiation; // Temporary storage

    for (int year = 2000; year <= 2024; ++year)
    {
        Bst<WeatherData> monthBst;
        if (GetWeatherData(year, month, monthBst) && !monthBst.IsEmpty())
        {
            // Collect wind speeds
            WeatherUtilities::s_windSpeedsForCorrelation = &windSpeeds;
            monthBst.inOrder(WeatherUtilities::CollectWindSpeedsForCorrelation);
            WeatherUtilities::s_windSpeedsForCorrelation = nullptr;

            // Collect temperatures
            WeatherUtilities::s_temperaturesForCorrelation = &temperatures;
            monthBst.inOrder(WeatherUtilities::CollectTemperaturesForCorrelation);
            WeatherUtilities::s_temperaturesForCorrelation = nullptr;

            // Collect solar radiation
            WeatherUtilities::s_solarRadiationForCorrelation = &solarRadiation;
            monthBst.inOrder(WeatherUtilities::CollectSolarRadiationForCorrelation);
            WeatherUtilities::s_solarRadiationForCorrelation = nullptr;
        }
    }

    if (windSpeeds.GetSize() == 0 || temperatures.GetSize() == 0 || solarRadiation.GetSize() == 0)
    {
        return false;
    }

    // Calculate SPCC values using collected data
    correlationST = CalculateSPCC(windSpeeds, temperatures);
    correlationSR = CalculateSPCC(windSpeeds, solarRadiation);
    correlationTR = CalculateSPCC(temperatures, solarRadiation);

    return true;
}

//---------------------------------------------------------------------------------
// Menu option 4: Output to CSV
bool WeatherUtilities::GetMonthlyData(int year, Vector<double> &avgWindSpeeds,
                                      Vector<double> &avgTemps, Vector<double> &totalRadiation,
                                      Vector<double> &madWindSpeeds, Vector<double> &madTemps,
                                      Vector<double> &stdDevWindSpeeds, Vector<double> &stdDevTemps) const
{
    for (int month = 1; month <= 12; ++month)
    {
        Vector<double> windSpeeds, temperatures;
        Vector<double> monthlyRadiation;  // Temporary storage

        s_monthlyRadiation = &monthlyRadiation;
        s_sortedWindSpeeds = &windSpeeds;
        s_sortedTemps = &temperatures;  // Set function pointer

        Bst<WeatherData> monthBst;
        if (!GetWeatherData(year, month, monthBst) || monthBst.IsEmpty())
        {
            avgWindSpeeds.Add(0);
            avgTemps.Add(0);
            totalRadiation.Add(0);
            madWindSpeeds.Add(0);
            madTemps.Add(0);
            stdDevWindSpeeds.Add(0);
            stdDevTemps.Add(0);
            continue;
        }

        // Traverse the Bst and collect data
        monthBst.inOrder(WeatherUtilities::CollectWindSpeeds);
        monthBst.inOrder(WeatherUtilities::CollectTemperatures);
        monthBst.inOrder(WeatherUtilities::CollectSolarRadiation);

        // Process and store calculated data
        if (windSpeeds.GetSize() > 0)
        {
            double avgWind = CalculateAverage(windSpeeds);
            double avgTemp = CalculateAverage(temperatures);

            avgWindSpeeds.Add(avgWind);
            avgTemps.Add(avgTemp);

            // Calculate total radiation for the month
            double monthlyRadiationTotal = 0;
            for (int i = 0; i < s_monthlyRadiation->GetSize(); ++i)
            {
                double value;
                s_monthlyRadiation->At(i, value);
                monthlyRadiationTotal += value;
            }
            totalRadiation.Add(monthlyRadiationTotal);

            madWindSpeeds.Add(CalculateMAD(windSpeeds, avgWind));
            madTemps.Add(CalculateMAD(temperatures, avgTemp));
            stdDevWindSpeeds.Add(CalculateStandardDeviation(windSpeeds, avgWind));
            stdDevTemps.Add(CalculateStandardDeviation(temperatures, avgTemp));
        }
        else
        {
            avgWindSpeeds.Add(0);
            avgTemps.Add(0);
            totalRadiation.Add(0);
            madWindSpeeds.Add(0);
            madTemps.Add(0);
            stdDevWindSpeeds.Add(0);
            stdDevTemps.Add(0);
        }
    }

    return avgWindSpeeds.GetSize() > 0;
}

//---------------------------------------------------------------------------------
// Helper function to retrieve Bst<WeatherData> Year and Month
bool WeatherUtilities::GetWeatherData(int year, int month, Bst<WeatherData> &monthBst) const
{
    Map<int, Bst<WeatherData>> yearMap;
    if (!m_dataByYearMonth.Get(year, yearMap))
    {
        return false;
    }
    if (!yearMap.Get(month, monthBst))
    {
        return false;
    }
    return true;
}

//---------------------------------------------------------------------------------

double WeatherUtilities::CalculateAverage(const Vector<double> &values) const
{
    double sum = 0.0;
    for (int i = 0; i < values.GetSize(); ++i)
    {
        double value;
        values.At(i, value);
        sum += value;
    }
    return sum / values.GetSize();
}

//---------------------------------------------------------------------------------

double WeatherUtilities::CalculateStandardDeviation(const Vector<double> &values, double average) const
{
    double sumSquaredDiff = 0.0;
    for (int i = 0; i < values.GetSize(); ++i)
    {
        double value;
        values.At(i, value);
        double diff = value - average;
        sumSquaredDiff += diff * diff;
    }
    return std::sqrt(sumSquaredDiff / values.GetSize());
}

//---------------------------------------------------------------------------------

double WeatherUtilities::CalculateMAD(const Vector<double> &values, double average) const
{
    double mad = 0.0;
    for (int i = 0; i < values.GetSize(); ++i)
    {
        double value;
        values.At(i, value);
        mad += std::abs(value - average);
    }
    return mad / values.GetSize();
}

//---------------------------------------------------------------------------------

double WeatherUtilities::CalculateSPCC(const Vector<double> &xValues, const Vector<double> &yValues) const
{
    if (xValues.GetSize() != yValues.GetSize() || xValues.GetSize() == 0)
    {
        return 0.0;
    }

    double meanX = CalculateAverage(xValues);
    double meanY = CalculateAverage(yValues);
    double numerator = 0.0;
    double sumXDeviationSquared = 0.0;
    double sumYDeviationSquared = 0.0;

    for (int i = 0; i < xValues.GetSize(); ++i)
    {
        double x, y;
        xValues.At(i, x);
        yValues.At(i, y);
        numerator += (x - meanX) * (y - meanY);
        sumXDeviationSquared += (x - meanX) * (x - meanX);
        sumYDeviationSquared += (y - meanY) * (y - meanY);
    }

    double denominator = std::sqrt(sumXDeviationSquared * sumYDeviationSquared);

    if (denominator != 0.0)
    {
        return numerator / denominator;
    }
    else
    {
        return 0.0;
    }
}
