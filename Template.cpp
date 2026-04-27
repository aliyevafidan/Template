#include <iostream>
#include <string>
#include "Dictionary.h"

using namespace std;

int main() {
    Dictionary<int, string> myDict;

    myDict.add(1, "Apple");
    myDict.add(2, "Banana");
    myDict.add(3, "Strawberry");

  
    cout << "Initial Key 1: " << myDict[1] << endl;
    myDict[1] = "My Apple";
    cout << "Modified Key 1: " << myDict[1] << endl;

   
    cout << "Item at 2: " << myDict.item(2) << endl;
    cout << "Total Elements: " << myDict.count() << endl;

   
    const int* allKeys = myDict.keys();
    cout << "Key List: ";
    for (size_t i = 0; i < myDict.count(); i++)
        cout << allKeys[i] << " ";
    cout << endl;

 
    const string* allValues = myDict.values();
    cout << "Value List: ";
    for (size_t i = 0; i < myDict.count(); i++)
        cout << allValues[i] << " ";
    cout << endl;

 
    delete[] allKeys;
    delete[] allValues;

    return 0;
}