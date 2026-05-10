#ifndef UTILS_H
#define UTILS_H


inline void strCopy(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') { dest[i] = src[i]; i++; }
    dest[i] = '\0';
}

inline int strCompare(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') { if (a[i] != b[i]) return 0; i++; }
    return a[i] == b[i];
}

inline int strLen(const char* s) {
    int i = 0; while (s[i] != '\0') i++; return i;
}


inline char myToLower(char c) {
    if (c >= 'A' && c <= 'Z') return (char)(c + 32);
    return c;
}

inline int strCompareCI(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (myToLower(a[i]) != myToLower(b[i])) return 0;
        i++;
    }
    return myToLower(a[i]) == myToLower(b[i]);
}

inline void appendStr(char* dest, const char* src) {
    int dl = strLen(dest), i = 0;
    while (src[i]) dest[dl + i] = src[i++];
    dest[dl + i] = '\0';
}

inline void intToStr(int n, char* buf) {
    if (n == 0) { buf[0] = '0'; buf[1] = '\0'; return; }
    int neg = 0;
    if (n < 0) { neg = 1; n = -n; }
    char tmp[20]; int i = 0;
    while (n > 0) { tmp[i++] = '0' + (n % 10); n /= 10; }
    int start = 0;
    if (neg) buf[start++] = '-';
    for (int j = i - 1; j >= 0; j--) buf[start++] = tmp[j];
    buf[start] = '\0';
}

inline void floatToStr(float f, char* buf) {
    if (f < 0) { buf[0] = '-'; f = -f; buf++; }
    int whole = (int)f;
    int frac = (int)((f - whole) * 100 + 0.5f);
    intToStr(whole, buf);
    int len = strLen(buf);
    buf[len] = '.';
    if (frac < 10) { buf[len + 1] = '0'; buf[len + 2] = (char)('0' + frac); buf[len + 3] = '\0'; }
    else { buf[len + 1] = (char)('0' + frac / 10); buf[len + 2] = (char)('0' + frac % 10); buf[len + 3] = '\0'; }
}

inline int strToInt(const char* s) {
    int res = 0, neg = 0, i = 0;
    if (s[i] == '-') { neg = 1; i++; }
    while (s[i] >= '0' && s[i] <= '9') res = res * 10 + (s[i++] - '0');
    return neg ? -res : res;
}

inline float strToFloat(const char* s) {
    float res = 0; int i = 0;
    while (s[i] >= '0' && s[i] <= '9') res = res * 10 + (s[i++] - '0');
    if (s[i] == '.') {
        i++; float frac = 0.1f;
        while (s[i] >= '0' && s[i] <= '9') { res += (s[i++] - '0') * frac; frac *= 0.1f; }
    }
    return res;
}

inline void appendInt(char* dest, int n) {
    char tmp[20]; intToStr(n, tmp); appendStr(dest, tmp);
}


inline void getFieldU(const char* line, int fieldIdx, char* out, int maxLen = 600) {
    int i = 0, f = 0;
    while (line[i] != '\0') {
        if (f == fieldIdx) {
            int j = 0;
            while (line[i] != ',' && line[i] != '\0' && j < maxLen - 1)
                out[j++] = line[i++];
            out[j] = '\0';
            return;
        }
        if (line[i] == ',') f++;
        i++;
    }
    out[0] = '\0';
}

inline int strContainsCI(const char* haystack, const char* needle) {
    if (!haystack || !needle) return 0;
    int nl = strLen(needle);
    if (nl == 0) return 1;           
    int hl = strLen(haystack);
    for (int i = 0; i <= hl - nl; i++) {
        int match = 1;
        for (int j = 0; j < nl; j++) {
            if (myToLower(haystack[i + j]) != myToLower(needle[j])) {
                match = 0; break;
            }
        }
        if (match) return 1;
    }
    return 0;
}
#endif 