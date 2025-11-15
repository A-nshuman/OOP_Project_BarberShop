#include <iostream>
#include "headers/Service.h"
using std::cout;
using std::endl;

void Service::display() const {
    cout << name << " | Price: " << price << " | Duration: " << duration << "min" << endl;
}