#ifndef ADMIN_H
#define ADMIN_H
#include <iostream>
#include "Person.h"
using namespace std;

class Admin : public Person {
public:
    Admin() {}

    void input()   override {}
    void display() override {}

   
    int operator==(const Admin& a) const { return id == a.id; }
    int operator!=(const Admin& a) const { return id != a.id; }

    
    int         getId()       const { return id; }
    const char* getName()     const { return name; }
    const char* getPassword() const { return password; }

    
    void setId(int i) { id = i; }
    void setName(const char* n) { strCopy(name, n); }
    void setPassword(const char* p) { strCopy(password, p); }

    friend ostream& operator<<(ostream& out, const Admin& a);
};

inline ostream& operator<<(ostream& out, const Admin& a) {
    out << "Admin ID: " << a.id
        << " | Name: " << a.name;
    return out;
}

#endif 