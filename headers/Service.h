#ifndef SERVICE_H
#define SERVICE_H

#include <string>
using std::string;

class Service
{
public:
    string name;
    int price;    // cents/rupees
    int duration; // estimated minutes
    Service() : name(""), price(0), duration(0) {}
    Service(const string &n, int p, int d) : name(n), price(p), duration(d) {}
    void display() const;
};

#endif // SERVICE_H