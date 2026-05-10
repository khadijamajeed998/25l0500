#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H
#include "Utils.h"
#include <iostream>
using namespace std;

class Prescription {
    int  id;
    int  appointmentId;
    int  patientId;
    int  doctorId;
    char date[15];
    char medicines[500];
    char notes[300];
public:
    Prescription() {
        id = appointmentId = patientId = doctorId = 0;
        date[0] = medicines[0] = notes[0] = '\0';
    }

    int         getId()            const { return id; }
    int         getAppointmentId() const { return appointmentId; }
    int         getPatientId()     const { return patientId; }
    int         getDoctorId()      const { return doctorId; }
    const char* getDate()          const { return date; }
    const char* getMedicines()     const { return medicines; }
    const char* getNotes()         const { return notes; }

    void setId(int i) { id = i; }
    void setAppointmentId(int a) { appointmentId = a; }
    void setPatientId(int p) { patientId = p; }
    void setDoctorId(int d) { doctorId = d; }
    void setDate(const char* d) { strCopy(date, d); }
    void setMedicines(const char* m) { strCopy(medicines, m); }
    void setNotes(const char* n) { strCopy(notes, n); }

    int operator==(const Prescription& p) const { return id == p.id; }
    friend ostream& operator<<(ostream& out, const Prescription& p);
};

inline ostream& operator<<(ostream& out, const Prescription& p) {
    out << "Prescription ID: " << p.id
        << " | Appointment: " << p.appointmentId
        << " | Patient: " << p.patientId
        << " | Doctor: " << p.doctorId
        << " | Date: " << p.date
        << " | Medicines: " << p.medicines
        << " | Notes: " << p.notes;
    return out;
}

#endif 