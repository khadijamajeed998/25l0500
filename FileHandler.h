#ifndef FILEHANDLER_H
#define FILEHANDLER_H
#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"


class FileHandler {
public:
    static void append(const char* file, const char* record);
    static void readAll(const char* file);
    static int  generateId(const char* file);
    static void deleteById(const char* file, int id);
    static void updateById(const char* file, int id, const char* newLine);
    static int  exists(const char* file, int id);
    static void log(const char* role, int id, const char* result);

    static void loadPatients(Storage<Patient>& store);
    static void loadDoctors(Storage<Doctor>& store);
    static void loadAdmin(Admin& admin);
    static void loadAppointments(Storage<Appointment>& store);
    static void loadBills(Storage<Bill>& store);
    static void loadPrescriptions(Storage<Prescription>& store);

    
    static int  loginCheck(const char* file, int enteredId,
        const char* enteredPass, int passwordFieldIndex);

   
    static void savePatientsBalance(const char* file, int id, float newBalance);
};

#endif 