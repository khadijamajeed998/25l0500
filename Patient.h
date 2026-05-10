#ifndef PATIENT_H
#define PATIENT_H
#include <iostream>
#include "Person.h"
using namespace std;

class Patient : public Person {
    int   age;
    char  gender;      
    char  contact[20];
    float balance;
public:
    Patient() : age(0), gender('M'), balance(0.0f) { contact[0] = '\0'; }

    void input()   override {}
    void display() override {}

   
    Patient& operator+=(float amount) { balance += amount; return *this; }
    Patient& operator-=(float amount) { balance -= amount; return *this; }
    int      operator==(const Patient& p) const { return id == p.id; }
    int      operator>=(float amount) const { return balance >= amount; }
    int      operator<(float amount) const { return balance < amount; }

    friend ostream& operator<<(ostream& out, const Patient& p);

   
    int         getId()       const { return id; }
    const char* getName()     const { return name; }
    const char* getPassword() const { return password; }
    float       getBalance()  const { return balance; }
    int         getAge()      const { return age; }
    char        getGender()   const { return gender; }
    const char* getContact()  const { return contact; }

    
    void setId(int i) { id = i; }
    void setName(const char* n) { strCopy(name, n); }
    void setPassword(const char* p) { strCopy(password, p); }
    void setAge(int a) { age = a; }
    void setGender(char g) { gender = g; }
    void setContact(const char* c) { strCopy(contact, c); }
    void setBalance(float b) { balance = b; }
};

inline ostream& operator<<(ostream& out, const Patient& p) {
    out << "Patient ID: " << p.id
        << " | Name: " << p.name
        << " | Age: " << p.age
        << " | Gender: " << p.gender
        << " | Balance: PKR " << p.balance;
    return out;
}

#endif 