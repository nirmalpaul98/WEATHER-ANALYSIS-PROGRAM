// WeatherMenu.cpp
//
// This file implements the WeatherMenu class, which provides a menu-driven interface
// for users to interact with weather data analysis. The menu allows users to calculate
// and display average wind speed, air temperature, and solar radiation, as well as
// export these results to a file.
//
// Version
// 01 16/11/2025 Nirmal Paul
//    Initial release
//---------------------------------------------------------------------------------

#include "WeatherMenu.h"

//---------------------------------------------------------------------------------

WeatherMenu::WeatherMenu(WeatherUtilities &weatherUtilities) : m_weatherUtilities(weatherUtilities) {};

//---------------------------------------------------------------------------------

void WeatherMenu::Run()
{
    int choice;
    do
    {
        DisplayMenu();
        cin >> choice;
        ProcessChoice(choice);
    }
    while (choice != 5);
}

//---------------------------------------------------------------------------------

void WeatherMenu::DisplayMenu() const
{
    cout << "Weather Analysis\n";
    cout << "1. Average Wind Speed and Standard Deviation\n";
    cout << "2. Average Air Temperature and Standard Deviation\n";
    cout << "3. Sample Pearson Correlation Coefficient (sPCC)\n";
    cout << "4. Export option 1 to 3 to WindTempSolar.csv\n";
    cout << "5. Exit\n";
    cout << "Enter your choice: ";
}

//---------------------------------------------------------------------------------

void WeatherMenu::ProcessChoice(const int choice) const
{
    switch (choice)
    {
    case 1:
        GetAverageWindSpeed();
        break;
    case 2:
        GetMonthlyTemperatures();
        break;
    case 3:
        GetMonthlySPCC();
        break;
    case 4:
        GetMonthlyData();
        break;
    case 5:
        cout << "Exiting program. See you again...Thank you!!!" << endl;
        break;
    default:
        cout << "Invalid choice. Please enter a valid option!" << endl;
    }
}

//---------------------------------------------------------------------------------

void WeatherMenu::GetAverageWindSpeed() const
{
    int year, month;
    cout << "Enter year: ";
    cin >> year;
    cout << "Enter month (1-12): ";
    cin >> month;
    cout << endl;

    double avgSpeed, stdDev;
    if (m_weatherUtilities.GetAverageWindSpeed(month, year, avgSpeed, stdDev))
    {
        cout << GetMonthName(month) << " " << year << ":" << endl;
        cout << "Average wind speed: " << fixed << setprecision(1) << avgSpeed << " km/h" << endl;
        cout << "Sample stDev: " << fixed << setprecision(1) << stdDev << endl;
    }
    else
    {
        cout << "No Data" << endl;
    }
    cout << endl;
}

//---------------------------------------------------------------------------------

void WeatherMenu::GetMonthlyTemperatures() const
{
    int year;
    cout << "Enter year: ";
    cin >> year;
    cout << endl;

    Vector<double> avgTemps, stdDevs;
    if (m_weatherUtilities.GetMonthlyTemperatures(year, avgTemps, stdDevs))
    {
        cout << year << endl;
        for (int i = 0; i < 12; ++i)
        {
            double avgTemp, stdDev;
            avgTemps.At(i, avgTemp);
            stdDevs.At(i, stdDev);

            if (avgTemp == -1 && stdDev == -1)
            {
                cout << GetMonthName(i+1) << ": No Data" << endl;
            }
            else
            {
                cout << GetMonthName(i+1) << ": average: " << fixed << setprecision(1)
                     << avgTemp << " degrees C, stDev: " << fixed << setprecision(1)
                     << stdDev << endl;
            }
        }
    }
    else
    {
        cout << year << ": No Data" << endl;
    }
    cout << endl;
}

//---------------------------------------------------------------------------------

void WeatherMenu::GetMonthlySPCC() const
{
    int month;
    cout << "Enter month (1-12): ";
    cin >> month;

    double correlationST, correlationSR, correlationTR;

    if (m_weatherUtilities.GetMonthlyCorrelations(month, correlationST, correlationSR, correlationTR))
    {
        cout << "\nSample Pearson Correlation Coefficient for " << GetMonthName(month) << endl;
        cout << "S_T: " << fixed << setprecision(2) << correlationST << endl;
        cout << "S_R: " << fixed << setprecision(2) << correlationSR << endl;
        cout << "T_R: " << fixed << setprecision(2) << correlationTR << endl;
    }
    else
    {
        cout << "No data available for the specified month." << endl;
    }
    cout << endl;
}

//---------------------------------------------------------------------------------

void WeatherMenu::GetMonthlyData() const
{
    int year;
    cout << "Enter year: ";
    cin >> year;

    Vector<double> avgWindSpeeds, avgTemps, totalRadiation, madWindSpeeds, madTemps, stdDevWindSpeeds, stdDevTemps;
    if (m_weatherUtilities.GetMonthlyData(year, avgWindSpeeds,
                                          avgTemps, totalRadiation,
                                          madWindSpeeds, madTemps,
                                          stdDevWindSpeeds, stdDevTemps))
    {
        std::ofstream outFile("WindTempSolar.csv");
        if (!outFile.is_open())
        {
            std::cerr << "Error: Unable to create WindTempSolar.csv" << endl;
            return;
        }
        cout << endl;

        outFile << year << endl;
        outFile << "Month,Average Wind Speed(stdev, mad),Average Ambient Temperature(stdev, mad),Solar Radiation" << endl;

        for (int i = 0; i < 12; ++i)
        {
            double windSpeed, temp, radiation, madWind, madTemp, stdDevWind, stdDevTemp;
            avgWindSpeeds.At(i, windSpeed);
            avgTemps.At(i, temp);
            totalRadiation.At(i, radiation);
            madWindSpeeds.At(i, madWind);
            madTemps.At(i, madTemp);
            stdDevWindSpeeds.At(i, stdDevWind);
            stdDevTemps.At(i, stdDevTemp);

            if (windSpeed != 0 || temp != 0 || radiation != 0)
            {
                outFile << GetMonthName(i + 1) << ","
                        << fixed << setprecision(1) << windSpeed << "(" << stdDevWind << ", " << madWind << "),"
                        << fixed << setprecision(1) << temp << "(" << stdDevTemp << ", " << madTemp << "),"
                        << fixed << setprecision(1) << radiation << endl;
            }
        }

        outFile.close();
        cout << "Data written to WindTempSolar.csv" << endl;
    }
    else
    {
        cout << year << ": No Data" << endl;
    }
    cout << endl;
}

//---------------------------------------------------------------------------------
// Helper function to get month name
string WeatherMenu::GetMonthName(int month) const
{
    static const string monthNames[] =
    {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    if (month >= 1 && month <= 12)
    {
        return monthNames[month - 1];
    }
    return "Invalid Month";
}
