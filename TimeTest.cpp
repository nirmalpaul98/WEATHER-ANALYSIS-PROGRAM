#include "Time.h"
#include <iostream>

using std::cout;
using std::endl;
using std::cin;

int main()
{
    Time myTime;
    cout << "--- Test 1: Default Constructor ---" << endl;
    cout << "Time: " << myTime << endl;
    cout << endl;

    Time secondTime(30, 14);
    cout << "--- Test 2: Parameterized Constructor ---" << endl;
    cout << "Time: " << secondTime << endl;
    cout << endl;

    cout << "--- Test 3: Setter Testing ---" << endl;
    myTime.SetHour(8);
    myTime.SetMinute(45);
    cout << "Updated Time: " << myTime << endl;
    cout << endl;

    cout << "--- Test 4: Comparison Operators ---" << endl;
    Time earlierTime(0, 15);
    Time laterTime(30, 16);

    cout << "Comparing Times: " << earlierTime << " and " << laterTime << endl;
    if (earlierTime < laterTime)
    {
        cout << "earlierTime is less than laterTime" << endl;
    }
    else
    {
        cout << "earlierTime is not less than laterTime" << endl;
    }

    if (earlierTime > laterTime)
    {
        cout << "earlierTime is greater than laterTime" << endl;
    }
    else
    {
        cout << "earlierTime is not greater than laterTime" << endl;
    }

    if (earlierTime == laterTime)
    {
        cout << "earlierTime is equal to laterTime" << endl;
    }
    else
    {
        cout << "earlierTime is not equal to laterTime" << endl;
    }
    cout << endl;

    cout << "--- Test 5: Equality Operator with Identical Times ---" << endl;
    Time identicalTime(30, 16);
    cout << "Comparing Times: " << laterTime << " and " << identicalTime << endl;
    if (laterTime == identicalTime)
    {
        cout << "laterTime is equal to identicalTime" << endl;
    }
    else
    {
        cout << "laterTime is not equal to identicalTime" << endl;
    }

    return 0;
}

