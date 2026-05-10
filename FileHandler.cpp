
#include "FileHandler.h"
#include <fstream>
#include <ctime>
#include <cstdio>
using namespace std;

void FileHandler::append(const char* file, const char* record) {
    ofstream fout(file, ios::app);
    if (!fout) return;
    fout << record << "\n";
    fout.close();
}

void FileHandler::readAll(const char* file) {
    ifstream fin(file);
    if (!fin) { cout << "File not found: " << file << "\n"; return; }
    char line[800];
    while (fin.getline(line, 800))
        if (line[0] != '\0') cout << line << "\n";
    fin.close();
}


int FileHandler::generateId(const char* file) {
    ifstream fin(file);
    if (!fin) return 1;
    int maxId = 0;
    char line[800];
    while (fin.getline(line, 800)) {
        if (line[0] == '\0') continue;
       
        char idBuf[20]; int i = 0;
        while (line[i] && line[i] != ',' && i < 19) { idBuf[i] = line[i]; i++; }
        idBuf[i] = '\0';
        int id = strToInt(idBuf);
        if (id > maxId) maxId = id;
    }
    fin.close();
    return maxId + 1;
}


void FileHandler::deleteById(const char* file, int id) {
    ifstream fin(file);
    if (!fin) return;

    char lines[200][800];
    int count = 0;

    char line[800];
    while (fin.getline(line, 800)) {
        if (line[0] == '\0') continue;
       
        char idBuf[20]; int i = 0;
        while (line[i] && line[i] != ',' && i < 19) { idBuf[i] = line[i]; i++; }
        idBuf[i] = '\0';
        int lineId = strToInt(idBuf);
        if (lineId != id && count < 200) {
            strCopy(lines[count++], line);
        }
    }
    fin.close();

    ofstream fout(file);
    if (!fout) return;
    for (int i = 0; i < count; i++)
        fout << lines[i] << "\n";
    fout.close();
}


void FileHandler::updateById(const char* file, int id, const char* newLine) {
    ifstream fin(file);
    if (!fin) {
       
        ofstream fout(file);
        if (fout) fout << newLine << "\n";
        return;
    }

    char lines[200][800];
    int count = 0;

    char line[800];
    while (fin.getline(line, 800)) {
        if (line[0] == '\0') continue;
       
        char idBuf[20]; int i = 0;
        while (line[i] && line[i] != ',' && i < 19) { idBuf[i] = line[i]; i++; }
        idBuf[i] = '\0';
        int lineId = strToInt(idBuf);
        if (lineId == id) {
            if (count < 200) strCopy(lines[count++], newLine);
        }
        else {
            if (count < 200) strCopy(lines[count++], line);
        }
    }
    fin.close();

    ofstream fout(file);
    if (!fout) return;
    for (int i = 0; i < count; i++)
        fout << lines[i] << "\n";
    fout.close();
}


int FileHandler::exists(const char* file, int id) {
    ifstream fin(file);
    if (!fin) return 0;
    char line[800];
    while (fin.getline(line, 800)) {
        if (line[0] == '\0') continue;
        char idBuf[20]; int i = 0;
        while (line[i] && line[i] != ',' && i < 19) { idBuf[i] = line[i]; i++; }
        idBuf[i] = '\0';
        if (strToInt(idBuf) == id) { fin.close(); return 1; }
    }
    fin.close();
    return 0;
}


void FileHandler::log(const char* role, int id, const char* result) {
    ofstream fout("security_log.txt", ios::app);
    if (!fout) return;

    time_t now = time(0);
    tm lt;
    localtime_s(&lt, &now);

    char timeBuf[30];
    strftime(timeBuf, 30, "%d-%m-%Y %H:%M:%S", &lt);

    char idBuf[20];
    intToStr(id, idBuf);

    fout << timeBuf << "," << role << "," << idBuf << "," << result << "\n";
    fout.close();
}


int FileHandler::loginCheck(const char* file, int enteredId,
    const char* enteredPass, int passwordFieldIndex)
{
    ifstream fin(file);
    if (!fin) return 0;

    char line[800];
    while (fin.getline(line, 800)) {
        if (line[0] == '\0') continue;

        
        char idBuf[20];
        getFieldU(line, 0, idBuf);
        if (strToInt(idBuf) != enteredId) continue;

        
        char passBuf[100];
        getFieldU(line, passwordFieldIndex, passBuf);

        if (strCompare(passBuf, enteredPass)) {
            fin.close();
            return 1;
        }
    }
    fin.close();
    return 0;
}


void FileHandler::loadPatients(Storage<Patient>& store) {
    ifstream fin("patients.txt");
    if (!fin) return;

    char line[800];
    while (fin.getline(line, 800)) {
        if (line[0] == '\0') continue;

        Patient p;
        char buf[600];

        getFieldU(line, 0, buf); p.setId(strToInt(buf));
        getFieldU(line, 1, buf); p.setName(buf);
        getFieldU(line, 2, buf); p.setAge(strToInt(buf));
        getFieldU(line, 3, buf); p.setGender(buf[0]);
        getFieldU(line, 4, buf); p.setContact(buf);
        getFieldU(line, 5, buf); p.setPassword(buf);
        getFieldU(line, 6, buf); p.setBalance(strToFloat(buf));

        store.add(p);
    }
    fin.close();
}


void FileHandler::loadDoctors(Storage<Doctor>& store) {
    ifstream fin("doctors.txt");
    if (!fin) return;

    char line[800];
    while (fin.getline(line, 800)) {
        if (line[0] == '\0') continue;

        Doctor d;
        char buf[600];

        getFieldU(line, 0, buf); d.setId(strToInt(buf));
        getFieldU(line, 1, buf); d.setName(buf);
        getFieldU(line, 2, buf); d.setSpecialization(buf);
        getFieldU(line, 3, buf); d.setContact(buf);
        getFieldU(line, 4, buf); d.setPassword(buf);
        getFieldU(line, 5, buf); d.setFee(strToFloat(buf));

        store.add(d);
    }
    fin.close();
}


void FileHandler::loadAdmin(Admin& a) {
    ifstream fin("admin.txt");
    if (!fin) return;

    char line[800];
    if (fin.getline(line, 800) && line[0] != '\0') {
        char buf[200];
        getFieldU(line, 0, buf); a.setId(strToInt(buf));
        getFieldU(line, 1, buf); a.setName(buf);
        getFieldU(line, 2, buf); a.setPassword(buf);
    }
    fin.close();
}


void FileHandler::loadAppointments(Storage<Appointment>& store) {
    ifstream fin("appointments.txt");
    if (!fin) return;

    char line[800];
    while (fin.getline(line, 800)) {
        if (line[0] == '\0') continue;

        Appointment a;
        char buf[600];

        getFieldU(line, 0, buf); a.setId(strToInt(buf));
        getFieldU(line, 1, buf); a.setPatientId(strToInt(buf));
        getFieldU(line, 2, buf); a.setDoctorId(strToInt(buf));
        getFieldU(line, 3, buf); a.setDate(buf);
        getFieldU(line, 4, buf); a.setTimeSlot(buf);
        getFieldU(line, 5, buf); a.setStatus(buf);

        store.add(a);
    }
    fin.close();
}


void FileHandler::loadBills(Storage<Bill>& store) {
    ifstream fin("bills.txt");
    if (!fin) return;

    char line[800];
    while (fin.getline(line, 800)) {
        if (line[0] == '\0') continue;

        Bill b;
        char buf[600];

        getFieldU(line, 0, buf); b.setId(strToInt(buf));
        getFieldU(line, 1, buf); b.setPatientId(strToInt(buf));
        getFieldU(line, 2, buf); b.setAppointmentId(strToInt(buf));
        getFieldU(line, 3, buf); b.setAmount(strToFloat(buf));
        getFieldU(line, 4, buf); b.setStatus(buf);
        getFieldU(line, 5, buf); b.setDate(buf);

        store.add(b);
    }
    fin.close();
}


void FileHandler::loadPrescriptions(Storage<Prescription>& store) {
    ifstream fin("prescriptions.txt");
    if (!fin) return;

    char line[800];
    while (fin.getline(line, 800)) {
        if (line[0] == '\0') continue;

        Prescription p;
        char buf[600];

        getFieldU(line, 0, buf); p.setId(strToInt(buf));
        getFieldU(line, 1, buf); p.setAppointmentId(strToInt(buf));
        getFieldU(line, 2, buf); p.setPatientId(strToInt(buf));
        getFieldU(line, 3, buf); p.setDoctorId(strToInt(buf));
        getFieldU(line, 4, buf); p.setDate(buf);
        getFieldU(line, 5, buf); p.setMedicines(buf);
        getFieldU(line, 6, buf); p.setNotes(buf);

        store.add(p);
    }
    fin.close();
}


void FileHandler::savePatientsBalance(const char* file, int id, float newBalance) {
    ifstream fin(file);
    if (!fin) return;

    char lines[200][800];
    int count = 0;
    char line[800];

    while (fin.getline(line, 800)) {
        if (line[0] == '\0') continue;
        char idBuf[20];
        getFieldU(line, 0, idBuf);
        if (strToInt(idBuf) == id) {
          
            char fields[7][600];
            for (int f = 0; f < 7; f++) getFieldU(line, f, fields[f]);
            floatToStr(newBalance, fields[6]);
            char newLine[800]; newLine[0] = '\0';
            for (int f = 0; f < 7; f++) {
                appendStr(newLine, fields[f]);
                if (f < 6) appendStr(newLine, ",");
            }
            if (count < 200) strCopy(lines[count++], newLine);
        }
        else {
            if (count < 200) strCopy(lines[count++], line);
        }
    }
    fin.close();

    ofstream fout(file);
    if (!fout) return;
    for (int i = 0; i < count; i++)
        fout << lines[i] << "\n";
    fout.close();
}