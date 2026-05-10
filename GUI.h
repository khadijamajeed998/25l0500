#ifndef GUI_H
#define GUI_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "FileHandler.h"
#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Exception.h"
#include "Validator.h"
using namespace std;

// ─── Screen States ────────────────────────────────────────────────────────────
enum ScreenState {
    SCREEN_LOGIN,
    SCREEN_LOGIN_FORM,
    SCREEN_MESSAGE,

    // Patient
    SCREEN_PATIENT_MENU,
    SCREEN_PATIENT_BOOK,
    SCREEN_PATIENT_BOOK_DOCTOR,
    SCREEN_PATIENT_BOOK_DATE,
    SCREEN_PATIENT_BOOK_SLOT,
    SCREEN_PATIENT_CANCEL,
    SCREEN_PATIENT_VIEW_APPTS,
    SCREEN_PATIENT_VIEW_RECORDS,
    SCREEN_PATIENT_VIEW_BILLS,
    SCREEN_PATIENT_PAY_BILL,
    SCREEN_PATIENT_TOPUP,

    // Doctor
    SCREEN_DOCTOR_MENU,
    SCREEN_DOCTOR_TODAY,
    SCREEN_DOCTOR_COMPLETE,
    SCREEN_DOCTOR_NOSHOW,
    SCREEN_DOCTOR_PRESCRIPTION,
    SCREEN_DOCTOR_HISTORY,

    // Admin
    SCREEN_ADMIN_MENU,
    SCREEN_ADMIN_ADD_DOCTOR,
    SCREEN_ADMIN_REMOVE_DOCTOR,
    SCREEN_ADMIN_VIEW_PATIENTS,
    SCREEN_ADMIN_VIEW_DOCTORS,
    SCREEN_ADMIN_VIEW_APPTS,
    SCREEN_ADMIN_UNPAID_BILLS,
    SCREEN_ADMIN_DISCHARGE,
    SCREEN_ADMIN_SECURITY,
    SCREEN_ADMIN_REPORT
};

enum RoleType { ROLE_NONE, ROLE_PATIENT, ROLE_DOCTOR, ROLE_ADMIN };

// ─── Button ──────────────────────────────────────────────────────────────────
class Button {
public:
    sf::RectangleShape box;
    sf::Text           text;
    void set(sf::Font& font, const char* label, float x, float y,
        float w = 340, float h = 48,
        sf::Color fill = sf::Color(255, 255, 255, 220),
        sf::Color border = sf::Color(30, 80, 160));
    void draw(sf::RenderWindow& win);
    bool isClicked(sf::Vector2f mouse);
};

// ─── InputBox ─────────────────────────────────────────────────────────────────
class InputBox {
public:
    sf::RectangleShape box;
    sf::Text           label;
    sf::Text           content;
    char               buffer[300];
    int                bufLen;
    bool               active;
    bool               isPassword;
    InputBox();
    void set(sf::Font& font, const char* lbl, float x, float y, float w = 340);
    void handleEvent(sf::Event& ev);
    void draw(sf::RenderWindow& win);
    void clear();
};


class ScrollBox {
    int visibleLines = 0;
    sf::RectangleShape bg;
    sf::Text           text;
    sf::Font* font;
    char               lines[100][300];
    int                lineCount = 0;
    int                scrollOffset = 0;
public:
    ScrollBox();
    
    void set(sf::Font& fnt, float x, float y, float w, float h);
   
    void init(sf::Font& fnt, float x, float y, float w, float h);
    void clearLines();
    void addLine(const char* line);
    void handleEvent(sf::Event& ev);
    void draw(sf::RenderWindow& win);
    int getLineCount() const;
};


class GUI {
private:
    sf::RenderWindow   window;
    sf::Font           font;
    sf::SoundBuffer    clickBuffer;
    sf::Sound          clickSound;
    sf::RectangleShape bgRect;
    sf::RectangleShape headerBar;
    sf::Text           headerTitle;
    int topupAttempts;
    ScreenState currentScreen;
    ScreenState returnScreen;
    RoleType    loggedInRole;
    int         loggedInId;
    char        messageText[500];

    RoleType loginRoleSelected;
    InputBox idBox;
    InputBox passBox;
    int      loginFailCount;

    Storage<Patient>      patients;
    Storage<Doctor>       doctors;
    Storage<Appointment>  appointments;
    Storage<Bill>         bills;
    Storage<Prescription> prescriptions;
    Admin                 admin;

   
    int  bookDoctorId;
    char bookDate[15];
    char bookSlot[10];
    char bookSpecBuf[60];
    int  bookDateAttempts;

   
    InputBox inputA, inputB, inputC, inputD, inputE;

    
    InputBox wizInputs[5];

    ScrollBox scrollBox;
    int       selectedId;

    bool wasMousePressed;
    sf::Event currentEvent;
    bool      hasEvent;

  
    void playClick();
    void setMessage(const char* msg, ScreenState ret);
    void drawBackground();
    void drawHeader(const char* title);
    void reloadAll();
    void getTodayStr(char* out);

    int  compareDates(const char* a, const char* b);
    void sortAppointmentsByDate(Appointment* arr, int n, int ascending);
    void sortPrescriptionsByDate(Prescription* arr, int n, int ascending);
    void sortAppointmentsBySlot(Appointment* arr, int n);
    void getSlotAvailability(int doctorId, const char* date, int* avail);

    
    void buildAppointmentLine(char* out, int id, int pid, int did,
        const char* date, const char* slot, const char* status);
    void buildBillLine(char* out, int bid, int pid, int aid,
        float amount, const char* status, const char* date);
    void buildPatientLine(char* out, Patient& p);
    void buildPrescriptionLine(char* out, int id, int aid, int pid, int did,
        const char* date, const char* med, const char* notes);
    void buildDoctorLine(char* out, Doctor& d);

    
    void drawLogin();
    void drawLoginForm();
    void doLogin(int enteredId, const char* enteredPass);
    void drawMessage();

    void drawPatientMenu();
    void drawPatientBook();
    void drawPatientBookDoctor();
    void drawPatientBookDate();
    void drawPatientBookSlot();
    void drawPatientCancel();
    void drawPatientViewAppts();
    void drawPatientViewRecords();
    void drawPatientViewBills();
    void drawPatientPayBill();
    void drawPatientTopUp();

    void drawDoctorMenu();
    void drawDoctorToday();
    void drawDoctorComplete();
    void drawDoctorNoShow();
    void drawDoctorPrescription();
    void drawDoctorHistory();

    void drawAdminMenu();
    void drawAdminAddDoctor();
    void drawAdminRemoveDoctor();
    void drawAdminViewPatients();
    void drawAdminViewDoctors();
    void drawAdminViewAppts();
    void drawAdminUnpaidBills();
    void drawAdminDischarge();
    void drawAdminSecurity();
    void drawAdminReport();


    
public:
    GUI();
    ~GUI();
    void run();
};

#endif 