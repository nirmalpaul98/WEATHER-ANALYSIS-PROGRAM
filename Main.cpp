// Main.cpp
//
// This file contains the main function, which initializes the weather analysis system
// by loading data and starting the menu-driven user interface for interacting with
// weather data.
//
// Version
// 01 16/11/2025 Nirmal Paul
// Initial release
//---------------------------------------------------------------------------------

#include "WeatherMenu.h"

//---------------------------------------------------------------------------------

int main()
{
    string dataSourceFilename = "data/data_source.txt";

    std::ifstream dataSourceFile(dataSourceFilename);
    if (!dataSourceFile.is_open())
    {
        std::cerr << "Error: Unable to open " << dataSourceFilename << endl;
        return 1;
    }

    WeatherUtilities weatherUtilities;
    string dataFilename;

    while (getline(dataSourceFile, dataFilename))
    {
        dataFilename = "data/" + dataFilename;

        cout << "Attempting to load data from: " << dataFilename << endl;

        if (!weatherUtilities.LoadData(dataFilename))
        {
            std::cerr << "Error: Unable to load data from " << dataFilename << endl;
            return 1;
        }
    }
    dataSourceFile.close();

    WeatherMenu menu(weatherUtilities);
    menu.Run();

    return 0;
}
