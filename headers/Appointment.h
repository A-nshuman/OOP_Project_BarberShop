#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <string>
#include "Customer.h"
#include "Barber.h"
#include "Service.h"

class Appointment
{
public:
    int id;
    Customer customer;
    Barber barber;
    Service service;
    string date; // simple "YYYY-MM-DD"
    string time; // "HH:MM"
    Appointment() : id(-1) {}
    Appointment(int i, const Customer &c, const Barber &b, const Service &s, const string &d, const string &t)
        : id(i), customer(c), barber(b), service(s), date(d), time(t) {}
    void display() const;
};

#endif // APPOINTMENT_H