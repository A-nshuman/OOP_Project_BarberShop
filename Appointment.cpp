#include <iostream>
#include "headers/Appointment.h"
using std::cout;
using std::endl;

void Appointment::display() const {
    cout << "Appointment id: " << id << " on " << date << " " << time << '\n';
    customer.display();
    barber.display();
    service.display();
}