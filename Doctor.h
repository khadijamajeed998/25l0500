#ifndef DOCTOR_H
#define DOCTOR_H
#include <iostream>
#include "Person.h"
using namespace std;

class Doctor : public Person {
    char  specialization[50];
    char  contact[20];
    float fee;
public:
    Doctor() : fee(0.0f) { specialization[0] = '\0'; contact[0] = '\0'; }

    void input()   override {}
    void display() override {}

   
    int operator==(const Doctor& d) const { return id == d.id; }
    int operator!=(const Doctor& d) const { return id != d.id; }

   
    int operator>=(float amount) const { return fee >= amount; }
    int operator<=(float amount) const { return fee <= amount; }

    friend ostream& operator<<(ostream& out, const Doctor& d);

    
    int         getId()             const { return id; }
    const char* getName()           const { return name; }
    const char* getSpecialization() const { return specialization; }
    const char* getContact()        const { return contact; }
    float       getFee()            const { return fee; }

   
    void setId(int i) { id = i; }
    void setName(const char* n) { strCopy(name, n); }
    void setPassword(const char* p) { strCopy(password, p); }
    void setSpecialization(const char* s) { strCopy(specialization, s); }
    void setContact(const char* c) { strCopy(contact, c); }
    void setFee(float f) { fee = f; }
};

inline ostream& operator<<(ostream& out, const Doctor& d) {
    out << "Doctor ID: " << d.id
        << " | Name: " << d.name
        << " | Spec: " << d.specialization
        << " | Contact: " << d.contact
        << " | Fee: PKR " << d.fee;
    return out;
}

#endif 