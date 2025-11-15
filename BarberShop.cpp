#include <iostream>
#include <cmath>
#include <regex>
#include <sstream>
#include <limits>
#include "headers/BarberShop.h"
using std::cin;
using std::cout;
using std::endl;

BarberShop::BarberShop() : nextAppointmentId(1) {
    loadSampleData();
}

void BarberShop::loadSampleData() {
    services.push_back(Service("Haircut", 200, 30));
    services.push_back(Service("Shave", 100, 15));
    services.push_back(Service("Hair Color", 500, 60));

    barbers.push_back(Barber("Amit", "9990001111", 2, 3, "09:00", "19:00"));
    barbers.push_back(Barber("Bikram", "9990002222", 5, 1, "10:00", "20:00"));
    barbers.push_back(Barber("Charan", "9990003333", 1, 7, "08:00", "17:00"));

    customers.push_back(Customer("Rahul", "8881112222"));
    customers.push_back(Customer("Sana", "8881113333"));
}

void BarberShop::addSampleData() { loadSampleData(); }

void BarberShop::mainMenu() {
    int choice;
    while (true) {
        cout << "\n=== Barber Shop Interface ===\n";
        cout << "1. Book Appointment\n2. Add to Waiting List\n3. Serve next from Waiting List\n4. Rate a Barber\n5. View Barbers\n6. View Services\n7. Find Closest Barber\n8. View Opening/Closing Hours\n9. Admin Mode\n10. List Appointments\n11. Save & Exit" << endl;
        cout << "Choose: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        switch (choice) {
        case 1:
            bookAppointment();
            break;
        case 2:
            addToWaiting();
            break;
        case 3:
            serveNextWaiting();
            break;
        case 4:
            rateBarber();
            break;
        case 5:
            listBarbers();
            break;
        case 6:
            listServices();
            break;
        case 7:
            findClosestBarber();
            break;
        case 8:
            showOpeningHours();
            break;
        case 9:
            adminMenu();
            break;
        case 10:
            listAppointments();
            break;
        case 11:
            saveToFiles();
            cout << "Saved. Exiting.\n";
            return;
        default:
            cout << "Invalid choice\n";
            break;
        }
    }
}

void BarberShop::addBarber() {
    string name, phone, o, c;
    int x, y;
    cout << "Enter barber name: ";
    std::getline(cin, name);
    cout << "Phone: ";
    std::getline(cin, phone);
    cout << "Location x y (ints): ";
    cin >> x >> y;
    cin.ignore();
    cout << "Open time (HH:MM): ";
    std::getline(cin, o);
    cout << "Close time (HH:MM): ";
    std::getline(cin, c);
    barbers.emplace_back(name, phone, x, y, o, c);
    cout << "Barber added.\n";
}

void BarberShop::listBarbers() const {
    cout << "\n--Barbers--\n";
    for (size_t i = 0; i < barbers.size(); ++i) {
        cout << i + 1 << ". ";
        barbers[i].display();
    }
}

void BarberShop::addService() {
    string n;
    int p, d;
    cout << "Service name: ";
    std::getline(cin, n);
    cout << "Price: ";
    cin >> p;
    cout << "Duration (min): ";
    cin >> d;
    cin.ignore();
    services.emplace_back(n, p, d);
    cout << "Service added.\n";
}

void BarberShop::listServices() const {
    cout << "\n--Services--\n";
    for (size_t i = 0; i < services.size(); ++i) {
        cout << i + 1 << ". ";
        services[i].display();
    }
}

void BarberShop::addCustomer() {
    string n, p;
    cout << "Customer name: ";
    std::getline(cin, n);
    cout << "Phone: ";
    std::getline(cin, p);
    customers.emplace_back(n, p);
    cout << "Customer added.\n";
}

void BarberShop::listCustomers() const {
    cout << "\n--Customers--\n";
    for (size_t i = 0; i < customers.size(); ++i) {
        cout << i + 1 << ". ";
        customers[i].display();
    }
}

// File-local helpers for validating date/time input
static bool isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

static bool validDate(const std::string &date) {
    std::regex re("^\\d{4}-\\d{2}-\\d{2}$");
    if (!std::regex_match(date, re))
        return false;
    int y = 0, m = 0, d = 0;
    char sep1 = 0, sep2 = 0;
    std::istringstream ss(date);
    if (!(ss >> y >> sep1 >> m >> sep2 >> d))
        return false;
    if (sep1 != '-' || sep2 != '-')
        return false;
    if (m < 1 || m > 12)
        return false;
    int mdays[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxd = mdays[m];
    if (m == 2 && isLeapYear(y))
        maxd = 29;
    if (d < 1 || d > maxd)
        return false;
    return true;
}

static bool validTime(const std::string &t) {
    std::regex re("^([01]\\d|2[0-3]):[0-5]\\d$");
    return std::regex_match(t, re);
}

void BarberShop::bookAppointment() {
    if (customers.empty())
        addCustomer();
    string cname, cphone;
    cout << "Enter your name: ";
    getline(cin, cname);
    cout << "Enter your phone number: ";
    getline(cin, cphone);

    customers.emplace_back(cname, cphone);
    Customer cust = customers.back();

    listServices();
    cout << "Choose service: ";
    int sidx;
    cin >> sidx;
    cin.ignore();
    if (sidx <= 0 || sidx >= (int)services.size() + 1) {
        cout << "Invalid service\n";
        return;
    }
    Service srv = services[sidx - 1];

    listBarbers();
    cout << "Choose barber (or 0 for auto-closest): ";
    int bidx;
    cin >> bidx;
    cin.ignore();
    Barber selBarber;
    if (bidx == 0)
    {
        int ux, uy;
        cout << "Enter your location x y: ";
        cin >> ux >> uy;
        cin.ignore();
        double bestDist = 1e18;
        int best = -1;
        for (size_t i = 0; i < barbers.size(); ++i)
        {
            int dx = barbers[i].getX() - ux;
            int dy = barbers[i].getY() - uy;
            double d = sqrt(dx * dx + dy * dy);
            if (d < bestDist)
            {
                bestDist = d;
                best = i;
            }
        }
        if (best == -1)
        {
            cout << "No barbers\n";
            return;
        }
        selBarber = barbers[best];
        cout << "Auto selected: " << selBarber.getName() << "\n";
    }
    else if (bidx > 0 && bidx <= (int)barbers.size())
        selBarber = barbers[bidx - 1];
    else
    {
        cout << "Invalid barber\n";
        return;
    }

    string date, time;
    while (true) {
        cout << "Enter date (YYYY-MM-DD): ";
        std::getline(cin, date);
        if (validDate(date))
            break;
        cout << "Invalid date. Please enter a valid date (YYYY-MM-DD).\n";
    }
    while (true) {
        cout << "Enter time (HH:MM): ";
        std::getline(cin, time);
        if (validTime(time))
            break;
        cout << "Invalid time. Please enter a valid time (HH:MM, 24-hour).\n";
    }

    Appointment ap(nextAppointmentId++, cust, selBarber, srv, date, time);
    appointments.push_back(ap);
    cout << "Appointment booked. ID=" << ap.id << "\n";
}

void BarberShop::listAppointments() const
{
    cout << "\n--Appointments--\n";
    for (const auto &a : appointments)
        a.display();
}

void BarberShop::rateBarber()
{
    listBarbers();
    cout << "Choose barber to rate: ";
    int b;
    cin >> b;
    cin.ignore();
    if (b <= 0 || b > (int)barbers.size())
    {
        cout << "Invalid\n";
        return;
    }
    cout << "Enter rating (1-5): ";
    int r;
    cin >> r;
    cin.ignore();
    barbers[b - 1].updateRating(r);
    cout << "Thanks!\n";
}

void BarberShop::addToWaiting()
{
    if (customers.empty())
        addCustomer();
    cout << "Choose customer (or 0 to add new): ";
    listCustomers();
    int cidx;
    cin >> cidx;
    cin.ignore();
    Customer cust;
    if (cidx == 0)
    {
        addCustomer();
        cust = customers.back();
    }
    else if (cidx > 0 && cidx <= (int)customers.size())
        cust = customers[cidx - 1];
    else
    {
        cout << "Invalid customer\n";
        return;
    }
    waiting.add(cust);
    cout << "Added to waiting list.\n";
}

void BarberShop::serveNextWaiting()
{
    if (waiting.empty())
    {
        cout << "Waiting list empty\n";
        return;
    }
    Customer c = waiting.pop();
    cout << "Serving: ";
    c.display();
    for (auto &b : barbers)
    {
        if (!b.getBusy())
        {
            b.setBusy(true);
            cout << "Assigned to barber: " << b.getName() << "\n";
            return;
        }
    }
    cout << "All barbers busy, re-adding to waiting list\n";
    waiting.add(c);
}

void BarberShop::findClosestBarber()
{
    int ux, uy;
    cout << "Enter your x y: ";
    cin >> ux >> uy;
    cin.ignore();
    double bestDist = 1e18;
    int best = -1;
    for (size_t i = 0; i < barbers.size(); ++i)
    {
        int dx = barbers[i].getX() - ux;
        int dy = barbers[i].getY() - uy;
        double d = sqrt(dx * dx + dy * dy);
        if (d < bestDist)
        {
            bestDist = d;
            best = i;
        }
    }
    if (best == -1)
        cout << "No barbers\n";
    else
    {
        cout << "Closest barber: ";
        barbers[best].display();
    }
}

void BarberShop::showOpeningHours() const
{
    cout << "\n--Barber Hours--\n";
    for (const auto &b : barbers)
        cout << b.getName() << ": " << b.getOpenTime() << " - " << b.getCloseTime() << "\n";
}

void BarberShop::adminMenu()
{
    int ch;
    while (true)
    {
        cout << "\n--- Admin Menu ---\n1. Add Barber\n2. Add Service\n3. List Customers\n4. List Appointments\n5. Back\nChoose: ";
        if (!(cin >> ch))
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (ch == 1)
            addBarber();
        else if (ch == 2)
            addService();
        else if (ch == 3)
            listCustomers();
        else if (ch == 4)
            listAppointments();
        else if (ch == 5)
            break;
        else
            cout << "Invalid\n";
    }
}

void BarberShop::saveToFiles() const
{
    // simple CSV-ish persistence
    std::ofstream fbar("barbers.txt");
    for (const auto &b : barbers)
    {
        fbar << b.getName() << "," << b.getPhone() << "," << b.getX() << "," << b.getY() << "," << b.getOpenTime() << "," << b.getCloseTime() << "," << b.getRating() << "\n";
    }
    fbar.close();

    std::ofstream fsvc("services.txt");
    for (const auto &s : services)
        fsvc << s.name << "," << s.price << "," << s.duration << "\n";
    fsvc.close();

    std::ofstream fcust("customers.txt");
    for (const auto &c : customers)
        fcust << c.getName() << "," << c.getPhone() << "," << c.getPoints() << "\n";
    fcust.close();

    std::ofstream fapp("appointments.txt");
    for (const auto &a : appointments)
        fapp << a.id << "," << a.customer.getName() << "," << a.customer.getPhone() << "," << a.barber.getName() << "," << a.service.name << "," << a.date << "," << a.time << "\n";
    fapp.close();
}


// void BarberShop::loadFromFiles()
// {
// }