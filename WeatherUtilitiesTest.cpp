#include "WeatherUtilities.h"
#include <iostream>
#include <cassert>

using std::cout;
using std::endl;
using std::string;

int main() {
    WeatherUtilities weatherUtilities;

    cout << "--- Test 1: LoadData Function ---" << endl;
    bool loadSuccess = weatherUtilities.LoadData("data/MetData_Mar01-2015-Mar01-2016-ALL.csv");
    assert(loadSuccess && "Failed to load data from the file!");
    cout << "Data loaded successfully." << endl;
    cout << endl;

    cout << "--- Test 2: GetAverageWindSpeed Function ---" << endl;
    double avgWindSpeed = 0.0;
    double windSpeedStdDev = 0.0;
    bool windSpeedSuccess = weatherUtilities.GetAverageWindSpeed(3, 2015, avgWindSpeed, windSpeedStdDev);
    if (windSpeedSuccess)
    {
        cout << "March 2015: Average Wind Speed: " << avgWindSpeed << " km/h, Stdev: " << windSpeedStdDev << endl;
    }
    else
    {
        cout << "No data for March 2015." << endl;
    }
    cout << endl;

    cout << "--- Test 3: GetMonthlyTemperatures Function ---" << endl;
    Vector<double> avgTemps, stdDevs;
    bool tempSuccess = weatherUtilities.GetMonthlyTemperatures(2015, avgTemps, stdDevs);
    assert(tempSuccess && "Failed to get monthly temperatures!");

    for (int i = 0; i < 12; ++i)
    {
        double avgTemp, stdDev;
        avgTemps.At(i, avgTemp);
        stdDevs.At(i, stdDev);
        if (avgTemp == -1)
        {
            cout << "Month " << i+1 << ": No Data" << endl;
        }
        else
        {
            cout << "Month " << i+1 << ": Average Temp: " << avgTemp << " C, Stdev: " << stdDev << endl;
        }
    }
    cout << endl;

    cout << "--- Test 4: GetMonthlyData Function ---" << endl;
    Vector<double> avgWindSpeeds, avgTempsMonthly, totalRadiationMonthly, madWindSpeeds, madTemps, stdDevWindSpeeds, stdDevTemps;
    bool monthlyDataSuccess = weatherUtilities.GetMonthlyData(2015, avgWindSpeeds, avgTempsMonthly, totalRadiationMonthly,
                                                              madWindSpeeds, madTemps, stdDevWindSpeeds, stdDevTemps);
    assert(monthlyDataSuccess && "Failed to get monthly weather data!");

    for (int i = 0; i < 12; ++i)
    {
        double avgWindSpeed, avgTemp, radiation, madWind, madTemp, stdDevWind, stdDevTemp;
        avgWindSpeeds.At(i, avgWindSpeed);
        avgTempsMonthly.At(i, avgTemp);
        totalRadiationMonthly.At(i, radiation);
        madWindSpeeds.At(i, madWind);
        madTemps.At(i, madTemp);
        stdDevWindSpeeds.At(i, stdDevWind);
        stdDevTemps.At(i, stdDevTemp);

        cout << "Month " << i + 1 << ": "
             << "Avg Wind Speed: " << avgWindSpeed << " km/h, "
             << "Avg Temp: " << avgTemp << " C, "
             << "Solar Radiation: " << radiation << " kWh/m^2, "
             << "MAD Wind Speed: " << madWind << ", "
             << "MAD Temp: " << madTemp << ", "
             << "StdDev Wind Speed: " << stdDevWind << ", "
             << "StdDev Temp: " << stdDevTemp << endl;
    }
    cout << endl;

    cout << "--- Test 5: GetMonthlyCorrelations Function ---" << endl;
    double correlationST, correlationSR, correlationTR;
    bool correlationSuccess = weatherUtilities.GetMonthlyCorrelations(3, correlationST, correlationSR, correlationTR);
    if (correlationSuccess)
    {
        cout << "March Correlations: "
             << "Wind-Temp (S-T): " << correlationST << ", "
             << "Wind-Solar (S-R): " << correlationSR << ", "
             << "Temp-Solar (T-R): " << correlationTR << endl;
    }
    else
    {
        cout << "Insufficient data for March correlations." << endl;
    }
    cout << endl;

    return 0;
}
