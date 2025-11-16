#include <iostream>
#include "Date.h"

using std::cout;
using std::endl;

int main()
{
    Date myDate;
    cout << "--- Test 1: Default Constructor ---" << endl;
    cout << "Date: " << myDate.GetDay() << " "
                        << myDate.GetMonth() << " "
                        << myDate.GetYear() << endl;
    cout << endl;

    Date secondDate(20, 04, 1992);
    cout << "--- Test 2: Parameterized Construction ---" << endl;
    cout << "Date: " << secondDate.GetDay() << " "
                        << secondDate.GetMonth() << " "
                        << secondDate.GetYear() << endl;
    cout << endl;

    cout << "--- Test 2: Parameterized Construction ---" << endl;
    myDate.SetDay(10);
    myDate.SetMonth(10);
    myDate.SetYear(2024);
    cout << "Date: " << myDate << endl;
    cout << endl;

    cout << "--- Test 3: Setter Testing ---" << endl;
    myDate.SetDay(10);
    myDate.SetMonth(10);
    myDate.SetYear(2024);
    cout << "Updated Date: " << myDate << endl;
    cout << endl;

    cout << "--- Test 4: Comparison Operators ---" << endl;
    Date earlierDate(5, 5, 2023);
    Date laterDate(15, 10, 2024);

    cout << "Comparing Dates: " << earlierDate << " and " << laterDate << endl;
    if (earlierDate < laterDate)
    {
        cout << "earlierDate is less than laterDate" << endl;
    }
    else
    {
        cout << "earlierDate is not less than laterDate" << endl;
    }

    if (earlierDate > laterDate)
    {
        cout << "earlierDate is greater than laterDate" << endl;
    }
    else
    {
        cout << "earlierDate is not greater than laterDate" << endl;
    }

    if (earlierDate == laterDate)
    {
        cout << "earlierDate is equal to laterDate" << endl;
    }
    else
    {
        cout << "earlierDate is not equal to laterDate" << endl;
    }

    if (earlierDate != laterDate)
    {
        cout << "earlierDate is not equal to laterDate" << endl;
    }
    else
    {
        cout << "earlierDate is equal to laterDate" << endl;
    }

    return 0;
}
