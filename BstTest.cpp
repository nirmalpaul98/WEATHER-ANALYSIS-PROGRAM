#include "Bst.h"

void printKey(const int& key);

//---------------------------------------------------------------------------------

int main()
{
    cout << "--- Test 1: Bst constructor ---" << endl;
    Bst<int> myTree;
    cout << "Tree is empty" << endl;
    cout << endl;

    cout << "--- Test 2: Insert elements into Bst ---" << endl;
    myTree.Insert(50);
    myTree.Insert(5);
    myTree.Insert(25);
    myTree.Insert(15);
    myTree.Insert(30);
    myTree.Insert(10);
    myTree.Insert(20);
    myTree.Insert(45);
    myTree.Insert(40);
    cout << "Inserting elements: 50, 5, 25, 15, 30, 10, 20, 45, 40" << endl;
    cout << endl;

    cout << "--- Test 3: Search elements in Bst ---" << endl;
    cout << "Searching for 10..." << endl;
    if(myTree.Search(10))
    {
        cout << "10 is found" << endl;
    }
    else
    {
        cout << "10 is not found" << endl;
    }
    cout << endl;

    cout << "--- Test 4: Bst Traversal ---" << endl;
    cout << "In-order traversal: ";
    myTree.inOrder(printKey);
    cout << "\nPre-order traversal: ";
    myTree.preOrder(printKey);
    cout << "\nPost-order traversal: ";
    myTree.postOrder(printKey);
    cout << endl << endl;

    cout << "--- Test 5: Copy constructor ---" << endl;
    Bst<int> copyTree = myTree;
    cout << "Copy in-order tree: ";
    copyTree.inOrder(printKey);
    cout << endl << endl;

    cout << "--- Test 6: Assignment operator ---" << endl;
    Bst<int> assignedTree;
    assignedTree = myTree;
    cout << "Pre-order traversal after assigning from a tree: ";
    assignedTree.preOrder(printKey);
    cout << endl << endl;

    cout << "--- Test 7: Verify deep copy before inserting ---" << endl;
    cout << "In-order traversal before inserting: ";
    assignedTree.inOrder(printKey);
    cout << endl << endl;

    cout << "--- Test 8: Verify deep copy after inserting ---" << endl;
    assignedTree.Insert(100);
    cout << "Insert 100 into assigned tree and traverse in order: ";
    assignedTree.inOrder(printKey);
    cout << endl;

    return 0;
}

//---------------------------------------------------------------------------------
// Function pointer to print each key in the node
void printKey(const int& key)
{
    cout << key << " ";
}
