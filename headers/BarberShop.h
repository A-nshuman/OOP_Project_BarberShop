#ifndef BARBERSHOP_H
#define BARBERSHOP_H

#include <vector>
#include <fstream>
#include "Barber.h"
#include "Customer.h"
#include "Service.h"
#include "Appointment.h"
#include "WaitingList.h"

class BarberShop {
private:
    std::vector<Barber> barbers;
    std::vector<Customer> customers;
    std::vector<Service> services;
    std::vector<Appointment> appointments;
    WaitingList waiting;
    int nextAppointmentId;

    void loadSampleData();

public:
    BarberShop();
    void mainMenu();

    void addSampleData();
    void addBarber();
    void listBarbers() const;
    void addService();
    void listServices() const;
    void addCustomer();
    void listCustomers() const;

    void bookAppointment();
    void listAppointments() const;
    void rateBarber();
    void addToWaiting();
    void serveNextWaiting();
    void findClosestBarber();
    void showOpeningHours() const;
    void adminMenu();
    void saveToFiles() const;
    void loadFromFiles();
};

#endif