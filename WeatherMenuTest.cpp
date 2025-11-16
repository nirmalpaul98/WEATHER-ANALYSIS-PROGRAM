#include "WeatherUtilities.h"
#include "WeatherMenu.h"
#include <iostream>
#include <cassert>

using std::cout;
using std::endl;

int main() {

    cout << "--- Test 1: Menu Display ---" << endl;

    WeatherUtilities weatherUtilities;
    bool loadSuccess = weatherUtilities.LoadData("data/MetData_Mar01-2015-Mar01-2016-ALL.csv");
    assert(loadSuccess && "Failed to load data for WeatherUtilities.");

    WeatherMenu menu(weatherUtilities);

    cout << "Display the Menu: " << endl;
    menu.DisplayMenu();

    cout << "Display the Menu: " << endl;
    menu.DisplayMenu();

    cout << "\n--- Test 2: Get Average Wind Speed ---" << endl;
    int year = 2015;
    int month = 3;
    double avgSpeed, stdDev;

    bool windSpeedSuccess = weatherUtilities.GetAverageWindSpeed(month, year, avgSpeed, stdDev);
    if (windSpeedSuccess) {
        cout << "Average Wind Speed for March 2015: " << avgSpeed << " km/h, StdDev: " << stdDev << endl;
    } else {
        cout << "No data for March 2015." << endl;
    }

    cout << "\n--- Test 3: Get Monthly Temperatures ---" << endl;

    Vector<double> avgTemps, stdDevs;
    bool tempSuccess = weatherUtilities.GetMonthlyTemperatures(year, avgTemps, stdDevs);
    assert(tempSuccess && "Failed to retrieve monthly temperatures for 2015.");

    for (int i = 0; i < 12; ++i) {
        double avgTemp, stdDev;
        avgTemps.At(i, avgTemp);
        stdDevs.At(i, stdDev);
        if (avgTemp == -1) {
            cout << menu.GetMonthName(i + 1) << ": No Data" << endl;
        } else {
            cout << menu.GetMonthName(i + 1) << ": Average: " << avgTemp << " C, StdDev: " << stdDev << endl;
        }
    }

    cout << "\n--- Test 4: Get Monthly Solar Radiation ---" << endl;

    Vector<double> totalRadiation;
    bool solarSuccess = weatherUtilities.GetMonthlySolarRadiation(year, totalRadiation);
    assert(solarSuccess && "Failed to retrieve monthly solar radiation for 2015.");

    for (int i = 0; i < 12; ++i) {
        double radiation;
        totalRadiation.At(i, radiation);
        if (radiation == -1) {
            cout << menu.GetMonthName(i + 1) << ": No Data" << endl;
        } else {
            cout << menu.GetMonthName(i + 1) << ": " << radiation << " kWh/m^2" << endl;
        }
    }

    cout << "\n--- Test 5: Export Data to CSV ---" << endl;

    menu.GetMonthlyData();

    cout << "--- All WeatherMenu tests completed successfully ---" << endl;

    return 0;
}
