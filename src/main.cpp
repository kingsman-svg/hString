#include <iostream>
#include "hstring.h"
using namespace std;

int main() {
    hstring obj1 = "abcd";
    hstring obj2 = obj1;

    cout << obj1 << endl;
    cout << obj2 << endl;

    hstring obj3 = obj1 + obj2;
    cout << obj3 << endl;

    char str[] = "1234";
    hstring obj4 = obj1 + str;
    cout << obj4 << endl;

    hstring obj5 = obj4 - "23";
    cout << obj5 << endl; 
    
    int pos = obj5.find("123");
    cout << pos << endl;

    hstring obj6;
    obj6 = 1234134;
    cout << obj6 << endl;
    obj6 = -124213;
    cout << obj6 << endl;

    hstring obj7 = "123456789";
    obj7.replace(6, "34", "abc");
    cout << obj7 << endl;;

    return 0;
}