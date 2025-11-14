#ifndef WAITINGLIST_H
#define WAITINGLIST_H

#include <queue>
#include "Customer.h"

class WaitingList
{
private:
    std::queue<Customer> q;

public:
    void add(const Customer &c) { q.push(c); }
    bool empty() const { return q.empty(); }
    Customer pop()
    {
        Customer c = q.front();
        q.pop();
        return c;
    }
    void display() const;
};

#endif // WAITINGLIST_H