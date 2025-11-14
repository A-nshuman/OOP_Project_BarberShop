#include <iostream>
#include "headers/Customer.h"
using std::cout;
using std::endl;

void Customer::display() const
{
    cout << "Customer - ";
    Person::display();
    cout << "Loyalty points: " << loyaltyPoints << endl;
}