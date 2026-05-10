#ifndef VALIDATOR_H
#define VALIDATOR_H
#include "Utils.h"
#include <ctime>

class Validator {
public:
    
    static int validPassword(const char* pass) {
        return strLen(pass) >= 6;
    }

    static int validContact(const char* c) {
        if (strLen(c) != 11) return 0;
        for (int i = 0; i < 11; i++)
            if (c[i] < '0' || c[i] > '9') return 0;
        return 1;
    }

    static int validName(const char* name) {
        int len = strLen(name);
        if (len < 2 || len > 50) return 0;
        for (int i = 0; i < len; i++) {
            char c = name[i];
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == ' '))
                return 0;
        }
        return 1;
    }

    static int validAge(int age) {
        return age >= 18 && age <= 120;
    }

    static int validGender(char g) {
        return g == 'M' || g == 'F';
    }

    static int validSpecialization(const char* spec) {
        int len = strLen(spec);
        return len >= 2 && len <= 50;
    }

    // ─── Date/Time Helpers ──────────────────────────────────────────────────
    static int isLeapYear(int year) {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    static int maxDaysInMonth(int month, int year) {
        if (month == 2) return isLeapYear(year) ? 29 : 28;
        if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
        return 31;
    }

    static int validDate(const char* d) {
        if (strLen(d) != 10) return 0;
        if (d[2] != '-' || d[5] != '-') return 0;
        for (int i = 0; i < 10; i++) {
            if (i == 2 || i == 5) continue;
            if (d[i] < '0' || d[i] > '9') return 0;
        }
        int day = (d[0] - '0') * 10 + (d[1] - '0');
        int month = (d[3] - '0') * 10 + (d[4] - '0');
        int year = (d[6] - '0') * 1000 + (d[7] - '0') * 100 + (d[8] - '0') * 10 + (d[9] - '0');

        if (month < 1 || month > 12) return 0;
        if (day < 1 || day > maxDaysInMonth(month, year)) return 0;

        time_t t = time(0);

        tm lt;

        localtime_s(&lt, &t);

        int currentYear = lt.tm_year + 1900;

        if (year < currentYear)
            return 0;

        if (year == currentYear) {

            int currentMonth =
                lt.tm_mon + 1;

            int currentDay =
                lt.tm_mday;

            if (month < currentMonth)
                return 0;

            if (
                month == currentMonth &&
                day < currentDay
                )
                return 0;
        }
        return 1;
    }

    static int validTimeSlot(const char* t) {
        const char slots[8][6] = {
            "09:00","10:00","11:00","12:00",
            "13:00","14:00","15:00","16:00"
        };
        for (int i = 0; i < 8; i++)
            if (strCompare(t, slots[i])) return 1;
        return 0;
    }

    static int validPositiveFloat(float x) {
        return x > 0.0f;
    }

    static int validMenuChoice(int c, int lo, int hi) {
        return c >= lo && c <= hi;
    }

    static int validId(int id) {
        return id > 0;
    }
};

#endif 