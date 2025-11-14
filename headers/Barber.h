#ifndef BARBER_H
#define BARBER_H

#include "Person.h"
#include <vector>

class Barber : public Person
{
private:
    double rating; // average
    int ratingCount;
    bool isBusy;
    int x, y;         // location coordinates (simple)
    string openTime;  // e.g., "09:00"
    string closeTime; // e.g., "19:00"
public:
    Barber() : Person(), rating(0.0), ratingCount(0), isBusy(false), x(0), y(0), openTime("09:00"), closeTime("18:00") {}
    Barber(const string &n, const string &p, int xx, int yy, const string &o, const string &c)
        : Person(n, p), rating(0.0), ratingCount(0), isBusy(false), x(xx), y(yy), openTime(o), closeTime(c) {}
    void updateRating(int newRating);
    double getRating() const { return rating; }
    bool getBusy() const { return isBusy; }
    void setBusy(bool b) { isBusy = b; }
    int getX() const { return x; }
    int getY() const { return y; }
    string getOpenTime() const { return openTime; }
    string getCloseTime() const { return closeTime; }
    void display() const override;
};

#endif // BARBER_H