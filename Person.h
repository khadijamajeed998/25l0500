#ifndef PERSON_H
#define PERSON_H
#include <iostream>
#include "Utils.h"
using namespace std;


class Person {
protected:
    int  id;
    char name[50];
    char password[50];
public:
    Person() { id = 0; name[0] = '\0'; password[0] = '\0'; }
    virtual ~Person() {}

    virtual void input() = 0;
    virtual void display() = 0;

    int         getId()       const { return id; }
    const char* getName()     const { return name; }
    const char* getPassword() const { return password; }

    void setId(int i) { id = i; }
    void setName(const char* n) { strCopy(name, n); }
    void setPassword(const char* p) { strCopy(password, p); }
};

#endif 