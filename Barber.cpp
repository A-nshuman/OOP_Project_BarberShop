#include <iostream>
#include "headers/Barber.h"
using std::cout;
using std::endl;

void Barber::updateRating(int newRating)
{
    if (newRating < 1)
        newRating = 1;
    if (newRating > 5)
        newRating = 5;
    double total = rating * ratingCount + newRating;
    ratingCount++;
    rating = total / ratingCount;
}

void Barber::display() const
{
    cout << "Barber - ";
    Person::display();
    cout << "Rating: " << rating << " (" << ratingCount << " votes)" << ", Busy: " << (isBusy ? "Yes" : "No") << ", Loc: (" << x << "," << y << ")"
         << ", Hours: " << openTime << "-" << closeTime << endl;
}