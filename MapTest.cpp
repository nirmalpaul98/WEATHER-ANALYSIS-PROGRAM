#include <iostream>
#include "Map.h"

using std::cout;
using std::endl;
using std::string;

//---------------------------------------------------------------------------------

int main()
{
    cout << "--- Test 1: Default constructor ---" << endl;
    Map<int, string> myMap;
    cout << "Map is empty" << endl;
    cout << endl;

    cout << "--- Test 2: Add elements to Map ---" << endl;
    myMap[1] = "Thor Odinson";
    myMap[2] = "Spiderman";
    myMap[3] = "Doctor Strange";
    cout << "Elements added using operator[]:" << endl;
    cout << "1. Thor Odinson" << endl;
    cout << "2. Spiderman" << endl;
    cout << "3. Doctor Strange" << endl;
    cout << endl;

    cout << "--- Test 3: Retrieving Elements with Get Method ---" << endl;
    string value;
    if (myMap.Get(2, value))
    {
        cout << "Retrieved value at key 2: " << value << endl;
    }
    else
    {
        cout << "Key 2 not found in Map." << endl;
    }
    cout << endl;

    cout << "--- Test 4: Updating Existing Key using Operator[] ---" << endl;
    myMap[1] = "Loki";
    if (myMap.Get(1, value))
    {
        cout << "Updated value at key 1: " << value << endl;
    }
    cout << endl;

    return 0;
}
