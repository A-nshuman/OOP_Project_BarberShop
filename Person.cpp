#include <iostream>
#include "headers/Person.h"
using std::cout;
using std::endl;

void Person::display() const
{
    cout << "Name: " << name << ", Phone: " << phone << endl;
}