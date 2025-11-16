#include <iostream>
#include "WeatherData.h"
#include "Date.h"
#include "Time.h"

using std::cout;
using std::endl;

int main()
{
    cout << "--- Test 1: Default Constructor ---" << endl;
    WeatherData myWeatherData;
    cout << "Date: " << myWeatherData.GetDate() << " "
         << "Time: " << myWeatherData.GetTime() << " "
         << "Wind Speed: " << myWeatherData.GetWindSpeed() << " km/h "
         << "Air Temperature: " << myWeatherData.GetAirTemperature() << " C "
         << "Solar Radiation: " << myWeatherData.GetSolarRadiation() << " W/m²" << endl;
    cout << endl;

    cout << "--- Test 2: Parameterized Constructor ---" << endl;
    Date testDate(25, 12, 2020);
    Time testTime(14, 30);
    WeatherData myWeatherData2(testDate, testTime, 10.5f, 22.3f, 550.0f);
    cout << "Date: " << myWeatherData2.GetDate() << " "
         << "Time: " << myWeatherData2.GetTime() << " "
         << "Wind Speed: " << myWeatherData2.GetWindSpeed() << " km/h "
         << "Air Temperature: " << myWeatherData2.GetAirTemperature() << " °C "
         << "Solar Radiation: " << myWeatherData2.GetSolarRadiation() << " W/m²" << endl;
    cout << endl;

    cout << "--- Test 3: Setter Testing ---" << endl;
    WeatherData myWeather;
    myWeather.SetDate(Date(1, 1, 2023));
    myWeather.SetTime(Time(12, 0));
    myWeather.SetWindSpeed(15.2f);
    myWeather.SetAirTemperature(28.4f);
    myWeather.SetSolarRadiation(600.5f);

    cout << "Date: " << myWeather.GetDate() << " "
         << "Time: " << myWeather.GetTime() << " "
         << "Wind Speed: " << myWeather.GetWindSpeed() << " km/h "
         << "Air Temperature: " << myWeather.GetAirTemperature() << " °C "
         << "Solar Radiation: " << myWeather.GetSolarRadiation() << " W/m²" << endl;
    cout << endl;

    cout << "--- Test 4: Comparison Operators ---" << endl;
    WeatherData earlierData(Date(15, 6, 2021), Time(10, 30), 12.0f, 25.0f, 500.0f);
    WeatherData laterData(Date(16, 6, 2021), Time(12, 45), 8.5f, 20.0f, 450.0f);

    cout << "Comparing Weather Data Entries: " << endl;
    cout << "Earlier Date: " << earlierData.GetDate() << " " << earlierData.GetTime() << endl;
    cout << "Later Date: " << laterData.GetDate() << " " << laterData.GetTime() << endl;

    if (earlierData < laterData)
    {
        cout << "earlierData is less than laterData" << endl;
    }
    else
    {
        cout << "earlierData is not less than laterData" << endl;
    }

    if (earlierData > laterData)
    {
        cout << "earlierData is greater than laterData" << endl;
    }
    else
    {
        cout << "earlierData is not greater than laterData" << endl;
    }

    if (earlierData == laterData)
    {
        cout << "earlierData is equal to laterData" << endl;
    }
    else
    {
        cout << "earlierData is not equal to laterData" << endl;
    }
    cout << endl;
    cout << "--- Test 5: Equality Operator with Identical WeatherData ---" << endl;
    WeatherData identicalData(Date(16, 6, 2021), Time(12, 45), 8.5f, 20.0f, 450.0f);
    cout << "Comparing laterData with identicalData: " << endl;
    cout << "laterData Date and Time: " << laterData.GetDate() << " " << laterData.GetTime() << endl;
    cout << "identicalData Date and Time: " << identicalData.GetDate() << " " << identicalData.GetTime() << endl;

    if (laterData == identicalData)
    {
        cout << "laterData is equal to identicalData" << endl;
    }
    else
    {
        cout << "laterData is not equal to identicalData" << endl;
    }

    return 0;
}
