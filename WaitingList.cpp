#include <iostream>
#include "headers/WaitingList.h"
using std::cout;
using std::endl;

void WaitingList::display() const
{
    cout << "Waiting list size: " << (int)q.size() << endl;
}