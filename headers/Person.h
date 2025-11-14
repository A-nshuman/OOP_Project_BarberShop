#ifndef PERSON_H
#define PERSON_H

#include <string>
using std::string;

class Person
{
protected:
    string name;
    string phone;

public:
    Person() : name(""), phone("") {}
    Person(const string &n, const string &p) : name(n), phone(p) {}
    virtual ~Person() {}
    string getName() const { return name; }
    string getPhone() const { return phone; }
    virtual void display() const;
};

#endif // PERSON_H