#ifndef BILL_H
#define BILL_H
#include "Utils.h"
#include <iostream>
using namespace std;

class Bill {
    int   billId;
    int   patientId;
    int   appointmentId;
    float amount;
    char  status[20];
    char  date[15];
public:
    Bill() {
        billId = patientId = appointmentId = 0;
        amount = 0.0f;
        status[0] = date[0] = '\0';
    }

    int         getId()            const { return billId; }
    int         getPatientId()     const { return patientId; }
    int         getAppointmentId() const { return appointmentId; }
    float       getAmount()        const { return amount; }
    const char* getStatus()        const { return status; }
    const char* getDate()          const { return date; }

    void setId(int i) { billId = i; }
    void setPatientId(int p) { patientId = p; }
    void setAppointmentId(int a) { appointmentId = a; }
    void setAmount(float a) { amount = a; }
    void setStatus(const char* s) { strCopy(status, s); }
    void setDate(const char* d) { strCopy(date, d); }

    int operator==(const Bill& b) const { return billId == b.billId; }
    friend ostream& operator<<(ostream& out, const Bill& b);
};

inline ostream& operator<<(ostream& out, const Bill& b) {
    out << "Bill ID: " << b.billId
        << " | Patient: " << b.patientId
        << " | Appointment: " << b.appointmentId
        << " | Amount: PKR " << b.amount
        << " | Status: " << b.status
        << " | Date: " << b.date;
    return out;
}

#endif 