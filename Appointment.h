#ifndef APPOINTMENT_H
#define APPOINTMENT_H
#include <iostream>
#include "Utils.h"
using namespace std;

class Appointment {
    int  id;
    int  patientId;
    int  doctorId;
    char date[15];
    char timeSlot[10];
    char status[20];
public:
    Appointment() {
        id = patientId = doctorId = 0;
        date[0] = timeSlot[0] = status[0] = '\0';
    }

    
    int operator==(const Appointment& a) const {
        return (doctorId == a.doctorId &&
            strCompare(date, a.date) &&
            strCompare(timeSlot, a.timeSlot) &&
            !strCompare(status, "cancelled") &&
            !strCompare(a.status, "cancelled"));
    }

    
    int operator!=(const Appointment& a) const {
        return !(*this == a);
    }

    
    int operator==(int aid) const { return id == aid; }

    friend ostream& operator<<(ostream& out, const Appointment& a);

    
    int         getId()        const { return id; }
    int         getPatientId() const { return patientId; }
    int         getDoctorId()  const { return doctorId; }
    const char* getDate()      const { return date; }
    const char* getTimeSlot()  const { return timeSlot; }
    const char* getStatus()    const { return status; }

   
    void setId(int i) { id = i; }
    void setPatientId(int p) { patientId = p; }
    void setDoctorId(int d) { doctorId = d; }
    void setDate(const char* d) { strCopy(date, d); }
    void setTimeSlot(const char* t) { strCopy(timeSlot, t); }
    void setStatus(const char* s) { strCopy(status, s); }
};

inline ostream& operator<<(ostream& out, const Appointment& a) {
    out << "ID: " << a.id
        << " | Patient:" << a.patientId
        << " | Doctor:" << a.doctorId
        << " | Date:" << a.date
        << " | Time:" << a.timeSlot
        << " | Status:" << a.status;
    return out;
}

#endif 