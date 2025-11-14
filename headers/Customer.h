#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "Person.h"

class Customer : public Person
{
private:
    int loyaltyPoints;

public:
    Customer() : Person(), loyaltyPoints(0) {}
    Customer(const string &n, const string &p, int lp = 0) : Person(n, p), loyaltyPoints(lp) {}
    void addPoints(int p) { loyaltyPoints += p; }
    int getPoints() const { return loyaltyPoints; }
    void display() const override;
};

#endif // CUSTOMER_H