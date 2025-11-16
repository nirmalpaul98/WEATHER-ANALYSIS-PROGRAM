#include "Vector.h"
#include "Date.h"
#include "Time.h"

using std::cout;
using std::endl;
using std::string;

int main()
{
    cout << "--- Test 1: Construct Vector of int ---" << endl;
    Vector<int> vec;
    cout << "Size: " << vec.GetSize() << endl;

    vec.Add(10);
    vec.Add(20);
    vec.Add(30);
    cout << "Current size: " << vec.GetSize() << endl;

    vec.Add(40);
    vec.Add(50);
    vec.Add(60);
    cout << "Current size: " << vec.GetSize() << endl;
    cout << endl;

    cout << "--- Test 2: Construct Vector of string ---" << endl;
    Vector<string> vecStr;
    vecStr.Add("Hello");
    vecStr.Add("World");
    cout << "Size: " << vecStr.GetSize() << endl;
    cout << endl;

    cout << "--- Test 3: Insert into Vector of int ---" << endl;
    vec.Insert(1, 15);
    cout << "Inserted 15 at index 1." << endl;
    cout << "Current size: " << vec.GetSize() << endl;
    cout << endl;

    cout << "--- Test 4: At() in Vector of int ---" << endl;
    int item;
    vec.At(1, item);
    cout << "Element at index 1: " << item << endl;
    cout << "Current size: " << vec.GetSize() << endl;
    cout << endl;

    cout << "--- Test 5: Modify() in Vector of int ---" << endl;
    vec.Modify(1, 100);
    int modifiedItem;
    vec.At(1, modifiedItem);
    cout << "Element at index 1: " << item << endl;
    cout << "Modified element at index 1: " << modifiedItem << endl;
    cout << "Current size: " << vec.GetSize() << endl;
    cout << endl;

    cout << "--- Test 6: Delete() in Vector of int ---" << endl;
    vec.Delete(1);
    cout << "Successfully deleted index 1" << endl;
    cout << "Current size: " << vec.GetSize() << endl;
    cout << endl;

    cout << "--- Test 7: Remove() in Vector of int ---" << endl;
    int removedItem;
    vec.Remove(removedItem);
    cout << "The last element removed: " << removedItem << endl;
    cout << "Current size: " << vec.GetSize() << endl;

    return 0;
}
