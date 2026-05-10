//#include "GUI.h"
//#include <fstream>
//#include <cstdio>
//#include <ctime>
//using namespace std;
//
//
//static const sf::Color COL_BG(8, 24, 58);
//static const sf::Color COL_HEADER(5, 18, 42);
//static const sf::Color COL_ACCENT(64, 170, 255);
//static const sf::Color COL_PANEL(15, 40, 90, 200);
//static const sf::Color COL_BTN(255, 255, 255, 220);
//static const sf::Color COL_BTN_HV(210, 235, 255, 240);
//static const sf::Color COL_BTN_BD(64, 170, 255, 200);
//static const sf::Color COL_TXT_LG(220, 240, 255);
//static const sf::Color COL_TXT_DK(5, 18, 42);
//static const sf::Color COL_GREEN(40, 200, 120);
//static const sf::Color COL_RED(220, 60, 60);
//static const sf::Color COL_GOLD(255, 200, 0);
//static const sf::Color COL_ORANGE(255, 140, 0);
//
//static const float WIN_W = 900.f;
//static const float WIN_H = 660.f;
//static const float BTN_W = 360.f;
//static const float BTN_H = 46.f;
//static const float MARGIN = 40.f;
//
//void Button::set(sf::Font& font, const char* label,
//    float x, float y, float w, float h,
//    sf::Color fill, sf::Color border)
//{
//    box.setSize({ w, h });
//    box.setPosition(x, y);
//    box.setFillColor(fill);
//    box.setOutlineThickness(2.f);
//    box.setOutlineColor(border);
//    text.setFont(font);
//    text.setString(label);
//    text.setCharacterSize(15);
//    text.setFillColor(COL_TXT_DK);
//    sf::FloatRect tb = text.getLocalBounds();
//    text.setPosition(x + (w - tb.width) / 2.f - tb.left,
//        y + (h - tb.height) / 2.f - tb.top);
//}
//
//void Button::draw(sf::RenderWindow& win) {
//    sf::Vector2f m = win.mapPixelToCoords(sf::Mouse::getPosition(win));
//    box.setFillColor(box.getGlobalBounds().contains(m) ? COL_BTN_HV : COL_BTN);
//    win.draw(box); win.draw(text);
//}
//
//bool Button::isClicked(sf::Vector2f mouse) {
//    return box.getGlobalBounds().contains(mouse);
//}
//
//
//InputBox::InputBox() : bufLen(0), active(false), isPassword(false) { buffer[0] = '\0'; }
//
//void InputBox::set(sf::Font& font, const char* lbl, float x, float y, float w) {
//    box.setSize({ w, 36.f });
//    box.setPosition(x, y);
//    box.setFillColor(sf::Color(255, 255, 255, 230));
//    box.setOutlineThickness(2.f);
//    box.setOutlineColor(COL_BTN_BD);
//    label.setFont(font); label.setString(lbl);
//    label.setCharacterSize(13); label.setFillColor(COL_TXT_LG);
//    label.setPosition(x, y - 18.f);
//    content.setFont(font); content.setCharacterSize(15);
//    content.setFillColor(COL_TXT_DK); content.setPosition(x + 6.f, y + 8.f);
//}
//
//void InputBox::handleEvent(sf::Event& ev) {
//    if (!active) return;
//    if (ev.type == sf::Event::TextEntered) {
//        sf::Uint32 c = ev.text.unicode;
//        if (c == 8) { if (bufLen > 0) buffer[--bufLen] = '\0'; }
//        else if (c >= 32 && c < 127 && bufLen < 299) {
//            buffer[bufLen++] = (char)c; buffer[bufLen] = '\0';
//        }
//        if (isPassword) {
//            char stars[300];
//            for (int i = 0; i < bufLen; i++) stars[i] = '*';
//            stars[bufLen] = '\0'; content.setString(stars);
//        }
//        else { content.setString(buffer); }
//    }
//}
//
//void InputBox::draw(sf::RenderWindow& win) {
//    box.setOutlineColor(active ? COL_ACCENT : COL_BTN_BD);
//    win.draw(box); win.draw(label); win.draw(content);
//}
//
//void InputBox::clear() {
//    bufLen = 0; buffer[0] = '\0'; content.setString("");
//}
//
//
//ScrollBox::ScrollBox() : font(0), lineCount(0), scrollOffset(0), visibleLines(0) {}
//
//void ScrollBox::set(sf::Font& fnt, float x, float y, float w, float h) {
//    font = &fnt;
//    bg.setSize({ w, h }); bg.setPosition(x, y);
//    bg.setFillColor(COL_PANEL);
//    bg.setOutlineThickness(1.f); bg.setOutlineColor(COL_ACCENT);
//    text.setFont(fnt); text.setCharacterSize(13); text.setFillColor(COL_TXT_LG);
//    visibleLines = (int)(h / 16);
//   
//}
//
//void ScrollBox::init(sf::Font& fnt, float x, float y, float w, float h) {
//   
//    font = &fnt;
//    bg.setSize({ w, h }); bg.setPosition(x, y);
//    bg.setFillColor(COL_PANEL);
//    bg.setOutlineThickness(1.f); bg.setOutlineColor(COL_ACCENT);
//    text.setFont(fnt); text.setCharacterSize(13); text.setFillColor(COL_TXT_LG);
//    visibleLines = (int)(h / 16);
//    lineCount = 0; scrollOffset = 0;   
//}
//
//
//void ScrollBox::clearLines() { lineCount = 0; scrollOffset = 0; }
//
//void ScrollBox::addLine(const char* line) {
//    if (lineCount < 100) strCopy(lines[lineCount++], line);
//}
//
//int ScrollBox::getLineCount() const { return lineCount; }
//
//void ScrollBox::handleEvent(sf::Event& ev) {
//    if (ev.type == sf::Event::MouseWheelScrolled) {
//        scrollOffset -= (int)ev.mouseWheelScroll.delta;
//        if (scrollOffset < 0) scrollOffset = 0;
//        int mx = lineCount - visibleLines;
//        if (scrollOffset > mx) scrollOffset = (mx < 0 ? 0 : mx);
//    }
//}
//
//void ScrollBox::draw(sf::RenderWindow& win) {
//    win.draw(bg);
//    if (!font) return;
//    float py = bg.getPosition().y + 6;
//    float maxY = bg.getPosition().y + bg.getSize().y - 6;
//    for (int i = scrollOffset; i < lineCount && py < maxY; i++, py += 16) {
//        text.setString(lines[i]);
//        text.setPosition(bg.getPosition().x + 6, py);
//        win.draw(text);
//    }
//}
//
//
//GUI::GUI() {
//    window.create(sf::VideoMode((int)WIN_W, (int)WIN_H),
//        "MediCore Hospital Management System",
//        sf::Style::Titlebar | sf::Style::Close);
//    window.setFramerateLimit(60);
//
//    currentScreen = SCREEN_LOGIN;
//    returnScreen = SCREEN_LOGIN;
//    loggedInRole = ROLE_NONE;
//    loggedInId = -1;
//    loginRoleSelected = ROLE_NONE;
//    topupAttempts = 0;
//    loginFailCount = 0;
//    wasMousePressed = false;
//    hasEvent = false;
//    messageText[0] = '\0';
//    bookDoctorId = 0;
//    bookDate[0] = '\0';
//    bookSlot[0] = '\0';
//    bookSpecBuf[0] = '\0';
//    bookDateAttempts = 0;
//    selectedId = 0;
//
//    if (!font.loadFromFile("font/arial.ttf"))
//        if (!font.loadFromFile("arial.ttf"))
//            if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
//                if (!font.loadFromFile("/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf"))
//                    cout << "[WARN] Font not loaded\n";
//
//    if (!clickBuffer.loadFromFile("sound/click.wav"))
//        cout << "[INFO] No click sound\n";
//    clickSound.setBuffer(clickBuffer);
//
//    bgRect.setSize({ WIN_W, WIN_H }); bgRect.setPosition(0, 0);
//    bgRect.setFillColor(COL_BG);
//
//    headerBar.setSize({ WIN_W, 54.f }); headerBar.setPosition(0, 0);
//    headerBar.setFillColor(COL_HEADER);
//
//    headerTitle.setFont(font); headerTitle.setCharacterSize(22);
//    headerTitle.setFillColor(COL_ACCENT);
//    headerTitle.setString("MediCore"); headerTitle.setPosition(18, 14);
//
//    reloadAll();
//
//    idBox.set(font, "User ID", (WIN_W - 340) / 2.f, 200);
//    passBox.set(font, "Password", (WIN_W - 340) / 2.f, 270);
//    passBox.isPassword = true;
//
//    inputA.set(font, "Input A", MARGIN, 200, 500);
//    inputB.set(font, "Input B", MARGIN, 270, 500);
//    inputC.set(font, "Input C", MARGIN, 340, 700);
//    inputD.set(font, "Input D", MARGIN, 410, 500);
//    inputE.set(font, "Input E", MARGIN, 480, 500);
//
//    scrollBox.set(font, MARGIN, 120, WIN_W - 2 * MARGIN, WIN_H - 180);
//}
//
//GUI::~GUI() {}
//
//
//void GUI::run() {
//    while (window.isOpen()) {
//        hasEvent = false;
//        sf::Event ev;
//        while (window.pollEvent(ev)) {
//            if (ev.type == sf::Event::Closed) window.close();
//            currentEvent = ev;
//            hasEvent = true;
//        }
//        window.clear(COL_BG);
//        switch (currentScreen) {
//        case SCREEN_LOGIN:                drawLogin();               break;
//        case SCREEN_LOGIN_FORM:           drawLoginForm();           break;
//        case SCREEN_MESSAGE:              drawMessage();             break;
//        case SCREEN_PATIENT_MENU:         drawPatientMenu();         break;
//        case SCREEN_PATIENT_BOOK:         drawPatientBook();         break;
//        case SCREEN_PATIENT_BOOK_DOCTOR:  drawPatientBookDoctor();   break;
//        case SCREEN_PATIENT_BOOK_DATE:    drawPatientBookDate();     break;
//        case SCREEN_PATIENT_BOOK_SLOT:    drawPatientBookSlot();     break;
//        case SCREEN_PATIENT_CANCEL:       drawPatientCancel();       break;
//        case SCREEN_PATIENT_VIEW_APPTS:   drawPatientViewAppts();    break;
//        case SCREEN_PATIENT_VIEW_RECORDS: drawPatientViewRecords();  break;
//        case SCREEN_PATIENT_VIEW_BILLS:   drawPatientViewBills();    break;
//        case SCREEN_PATIENT_PAY_BILL:     drawPatientPayBill();      break;
//        case SCREEN_PATIENT_TOPUP:        drawPatientTopUp();        break;
//        case SCREEN_DOCTOR_MENU:          drawDoctorMenu();          break;
//        case SCREEN_DOCTOR_TODAY:         drawDoctorToday();         break;
//        case SCREEN_DOCTOR_COMPLETE:      drawDoctorComplete();      break;
//        case SCREEN_DOCTOR_NOSHOW:        drawDoctorNoShow();        break;
//        case SCREEN_DOCTOR_PRESCRIPTION:  drawDoctorPrescription();  break;
//        case SCREEN_DOCTOR_HISTORY:       drawDoctorHistory();       break;
//        case SCREEN_ADMIN_MENU:           drawAdminMenu();           break;
//        case SCREEN_ADMIN_ADD_DOCTOR:     drawAdminAddDoctor();      break;
//        case SCREEN_ADMIN_REMOVE_DOCTOR:  drawAdminRemoveDoctor();   break;
//        case SCREEN_ADMIN_VIEW_PATIENTS:  drawAdminViewPatients();   break;
//        case SCREEN_ADMIN_VIEW_DOCTORS:   drawAdminViewDoctors();    break;
//        case SCREEN_ADMIN_VIEW_APPTS:     drawAdminViewAppts();      break;
//        case SCREEN_ADMIN_UNPAID_BILLS:   drawAdminUnpaidBills();    break;
//        case SCREEN_ADMIN_DISCHARGE:      drawAdminDischarge();      break;
//        case SCREEN_ADMIN_SECURITY:       drawAdminSecurity();       break;
//        case SCREEN_ADMIN_REPORT:         drawAdminReport();         break;
//        default: break;
//        }
//        window.display();
//    }
//}
//
//
//void GUI::playClick() { clickSound.play(); }
//
//void GUI::setMessage(const char* msg, ScreenState ret) {
//    strCopy(messageText, msg);
//    returnScreen = ret;
//    currentScreen = SCREEN_MESSAGE;
//}
//
//void GUI::reloadAll() {
//    patients.clear(); doctors.clear();
//    appointments.clear(); bills.clear(); prescriptions.clear();
//    FileHandler::loadPatients(patients);
//    FileHandler::loadDoctors(doctors);
//    FileHandler::loadAdmin(admin);
//    FileHandler::loadAppointments(appointments);
//    FileHandler::loadBills(bills);
//    FileHandler::loadPrescriptions(prescriptions);
//}
//
//void GUI::getTodayStr(char* out) {
//    time_t now = time(0); tm lt;
//    localtime_s(&lt, &now);
//    strftime(out, 11, "%d-%m-%Y", &lt);
//}
//
//void GUI::drawBackground() {
//    window.draw(bgRect);
//    sf::CircleShape c1(180), c2(100);
//    c1.setFillColor(sf::Color(64, 100, 180, 25));
//    c2.setFillColor(sf::Color(64, 170, 255, 15));
//    c1.setPosition(-80, WIN_H - 320);
//    c2.setPosition(WIN_W - 140, -30);
//    window.draw(c1); window.draw(c2);
//}
//
//void GUI::drawHeader(const char* title) {
//    window.draw(headerBar); window.draw(headerTitle);
//    sf::Text pt; pt.setFont(font); pt.setString(title);
//    pt.setCharacterSize(18); pt.setFillColor(sf::Color::White);
//    sf::FloatRect tb = pt.getLocalBounds();
//    pt.setPosition((WIN_W - tb.width) / 2.f - tb.left, 16);
//    window.draw(pt);
//}
//
//int GUI::compareDates(const char* a, const char* b) {
//    if (strLen(a) < 10 || strLen(b) < 10) return 0;
//    int ya = (a[6] - '0') * 1000 + (a[7] - '0') * 100 + (a[8] - '0') * 10 + (a[9] - '0');
//    int yb = (b[6] - '0') * 1000 + (b[7] - '0') * 100 + (b[8] - '0') * 10 + (b[9] - '0');
//    if (ya != yb) return ya - yb;
//    int ma = (a[3] - '0') * 10 + (a[4] - '0'), mb = (b[3] - '0') * 10 + (b[4] - '0');
//    if (ma != mb) return ma - mb;
//    int da = (a[0] - '0') * 10 + (a[1] - '0'), db = (b[0] - '0') * 10 + (b[1] - '0');
//    return da - db;
//}
//
//static int daysBetween(const char* a, const char* b) {
//    int da = (a[0] - '0') * 10 + (a[1] - '0'), ma = (a[3] - '0') * 10 + (a[4] - '0');
//    int ya = (a[6] - '0') * 1000 + (a[7] - '0') * 100 + (a[8] - '0') * 10 + (a[9] - '0');
//    int db = (b[0] - '0') * 10 + (b[1] - '0'), mb = (b[3] - '0') * 10 + (b[4] - '0');
//    int yb = (b[6] - '0') * 1000 + (b[7] - '0') * 100 + (b[8] - '0') * 10 + (b[9] - '0');
//    tm tmA; tmA.tm_year = ya - 1900; tmA.tm_mon = ma - 1; tmA.tm_mday = da;
//    tmA.tm_hour = 0; tmA.tm_min = 0; tmA.tm_sec = 0; tmA.tm_isdst = -1;
//    tm tmB; tmB.tm_year = yb - 1900; tmB.tm_mon = mb - 1; tmB.tm_mday = db;
//    tmB.tm_hour = 0; tmB.tm_min = 0; tmB.tm_sec = 0; tmB.tm_isdst = -1;
//    time_t tA = mktime(&tmA), tB = mktime(&tmB);
//    if (tA == (time_t)-1 || tB == (time_t)-1) return 0;
//    return (int)(difftime(tB, tA) / 86400.0);
//}
//
//void GUI::sortAppointmentsByDate(Appointment* arr, int n, int asc) {
//    for (int i = 0; i < n - 1; i++)
//        for (int j = 0; j < n - i - 1; j++) {
//            int c = compareDates(arr[j].getDate(), arr[j + 1].getDate());
//            if ((asc && c > 0) || (!asc && c < 0)) {
//                Appointment t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
//            }
//        }
//}
//
//void GUI::sortPrescriptionsByDate(Prescription* arr, int n, int asc) {
//    for (int i = 0; i < n - 1; i++)
//        for (int j = 0; j < n - i - 1; j++) {
//            int c = compareDates(arr[j].getDate(), arr[j + 1].getDate());
//            if ((asc && c > 0) || (!asc && c < 0)) {
//                Prescription t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
//            }
//        }
//}
//
//void GUI::sortAppointmentsBySlot(Appointment* arr, int n) {
//    for (int i = 0; i < n - 1; i++)
//        for (int j = 0; j < n - i - 1; j++) {
//            const char* t1 = arr[j].getTimeSlot();
//            const char* t2 = arr[j + 1].getTimeSlot();
//            int k = 0;
//            while (t1[k] && t2[k] && t1[k] == t2[k]) k++;
//            if (t1[k] > t2[k]) { Appointment t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t; }
//        }
//}
//
//void GUI::getSlotAvailability(int doctorId, const char* date, int* avail) {
//    const char* slots[8] = { "09:00","10:00","11:00","12:00","13:00","14:00","15:00","16:00" };
//    for (int i = 0; i < 8; i++) avail[i] = 1;
//    Appointment* all = appointments.getAll();
//    int n = appointments.size();
//    for (int i = 0; i < n; i++) {
//        if (all[i].getDoctorId() == doctorId &&
//            strCompare(all[i].getDate(), date) &&
//            !strCompare(all[i].getStatus(), "cancelled"))
//        {
//            for (int s = 0; s < 8; s++)
//                if (strCompare(all[i].getTimeSlot(), slots[s])) { avail[s] = 0; break; }
//        }
//    }
//}
//
//void GUI::buildAppointmentLine(char* out, int id, int pid, int did,
//    const char* date, const char* slot, const char* status)
//{
//    char tmp[20]; out[0] = '\0';
//    intToStr(id, tmp);  appendStr(out, tmp); appendStr(out, ",");
//    intToStr(pid, tmp); appendStr(out, tmp); appendStr(out, ",");
//    intToStr(did, tmp); appendStr(out, tmp); appendStr(out, ",");
//    appendStr(out, date); appendStr(out, ",");
//    appendStr(out, slot); appendStr(out, ",");
//    appendStr(out, status);
//}
//
//void GUI::buildBillLine(char* out, int bid, int pid, int aid,
//    float amount, const char* status, const char* date)
//{
//    char tmp[30]; out[0] = '\0';
//    intToStr(bid, tmp);      appendStr(out, tmp); appendStr(out, ",");
//    intToStr(pid, tmp);      appendStr(out, tmp); appendStr(out, ",");
//    intToStr(aid, tmp);      appendStr(out, tmp); appendStr(out, ",");
//    floatToStr(amount, tmp); appendStr(out, tmp); appendStr(out, ",");
//    appendStr(out, status);  appendStr(out, ",");
//    appendStr(out, date);
//}
//
//void GUI::buildPatientLine(char* out, Patient& p) {
//    char tmp[30]; out[0] = '\0';
//    intToStr(p.getId(), tmp);        appendStr(out, tmp); appendStr(out, ",");
//    appendStr(out, p.getName());     appendStr(out, ",");
//    intToStr(p.getAge(), tmp);       appendStr(out, tmp); appendStr(out, ",");
//    char g[2] = { (char)p.getGender(),'\0' };
//    appendStr(out, g);               appendStr(out, ",");
//    appendStr(out, p.getContact());  appendStr(out, ",");
//    appendStr(out, p.getPassword()); appendStr(out, ",");
//    floatToStr(p.getBalance(), tmp); appendStr(out, tmp);
//}
//
//void GUI::buildPrescriptionLine(char* out, int id, int aid, int pid, int did,
//    const char* date, const char* med, const char* notes)
//{
//    char tmp[20]; out[0] = '\0';
//    intToStr(id, tmp);  appendStr(out, tmp); appendStr(out, ",");
//    intToStr(aid, tmp); appendStr(out, tmp); appendStr(out, ",");
//    intToStr(pid, tmp); appendStr(out, tmp); appendStr(out, ",");
//    intToStr(did, tmp); appendStr(out, tmp); appendStr(out, ",");
//    appendStr(out, date);  appendStr(out, ",");
//    appendStr(out, med);   appendStr(out, ",");
//    appendStr(out, notes);
//}
//
//void GUI::buildDoctorLine(char* out, Doctor& d) {
//    char tmp[30]; out[0] = '\0';
//    intToStr(d.getId(), tmp);              appendStr(out, tmp); appendStr(out, ",");
//    appendStr(out, d.getName());           appendStr(out, ",");
//    appendStr(out, d.getSpecialization()); appendStr(out, ",");
//    appendStr(out, d.getContact());        appendStr(out, ",");
//    appendStr(out, d.getPassword());       appendStr(out, ",");
//    floatToStr(d.getFee(), tmp);           appendStr(out, tmp);
//}
//
//
//static bool drawMenuRow(sf::RenderWindow& win, sf::Font& font,
//    const char* label, float x, float y, float w, float h,
//    sf::Vector2f mouse, bool click)
//{
//    sf::RectangleShape box;
//    box.setSize({ w,h }); box.setPosition(x, y);
//    bool hov = box.getGlobalBounds().contains(mouse);
//    box.setFillColor(hov ? sf::Color(64, 170, 255, 170) : sf::Color(255, 255, 255, 22));
//    box.setOutlineThickness(1.f);
//    box.setOutlineColor(sf::Color(64, 170, 255, 100));
//    win.draw(box);
//    sf::Text t; t.setFont(font); t.setString(label);
//    t.setCharacterSize(15); t.setFillColor(sf::Color::White);
//    t.setPosition(x + 16, y + h / 2.f - 8.f);
//    win.draw(t);
//    return click && box.getGlobalBounds().contains(mouse);
//}
//
//static void drawBadge(sf::RenderWindow& win, sf::Font& font,
//    const char* txt, float x, float y,
//    sf::Color bg, sf::Color fg = sf::Color::White)
//{
//    sf::Text t; t.setFont(font); t.setString(txt);
//    t.setCharacterSize(12); t.setFillColor(fg);
//    sf::FloatRect tb = t.getLocalBounds();
//    sf::RectangleShape r;
//    r.setSize({ tb.width + 14.f, 20.f });
//    r.setPosition(x, y);
//    r.setFillColor(bg);
//    r.setOutlineThickness(1.f); r.setOutlineColor(sf::Color(255, 255, 255, 60));
//    win.draw(r);
//    t.setPosition(x + 7.f, y + 2.f);
//    win.draw(t);
//}
//
//
//void GUI::drawLogin() {
//    drawBackground();
//    drawHeader("Welcome to MediCore Hospital Management System");
//
//    sf::RectangleShape panel;
//    panel.setSize({ 440.f,370.f }); panel.setPosition((WIN_W - 440) / 2.f, 90.f);
//    panel.setFillColor(COL_PANEL); panel.setOutlineThickness(1.f);
//    panel.setOutlineColor(COL_ACCENT); window.draw(panel);
//
//    sf::Text sub; sub.setFont(font); sub.setString("Login as:");
//    sub.setCharacterSize(17); sub.setFillColor(COL_TXT_LG);
//    sf::FloatRect sb = sub.getLocalBounds();
//    sub.setPosition((WIN_W - sb.width) / 2.f - sb.left, 118.f); window.draw(sub);
//
//    float bx = (WIN_W - BTN_W) / 2.f;
//    Button patBtn, docBtn, admBtn, exitBtn;
//    patBtn.set(font, "1.   Patient Login", bx, 160, BTN_W, BTN_H);
//    docBtn.set(font, "2.   Doctor Login", bx, 220, BTN_W, BTN_H);
//    admBtn.set(font, "3.   Admin Login", bx, 280, BTN_W, BTN_H);
//    exitBtn.set(font, "4.   Exit", bx, 360, BTN_W, BTN_H,
//        sf::Color(200, 60, 60, 200), sf::Color(180, 30, 30));
//    patBtn.draw(window); docBtn.draw(window);
//    admBtn.draw(window); exitBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//
//    if (pressed && !wasMousePressed) {
//        playClick();
//        auto go = [&](RoleType r) {
//            loginRoleSelected = r;
//            idBox.clear(); passBox.clear();
//            loginFailCount = 0;
//            currentScreen = SCREEN_LOGIN_FORM;
//            };
//        if (patBtn.isClicked(mouse))  go(ROLE_PATIENT);
//        else if (docBtn.isClicked(mouse))  go(ROLE_DOCTOR);
//        else if (admBtn.isClicked(mouse))  go(ROLE_ADMIN);
//        else if (exitBtn.isClicked(mouse)) window.close();
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawLoginForm() {
//    drawBackground();
//    const char* roleStr = (loginRoleSelected == ROLE_PATIENT) ? "Patient" :
//        (loginRoleSelected == ROLE_DOCTOR) ? "Doctor" : "Admin";
//    char hdr[60]; hdr[0] = '\0';
//    appendStr(hdr, roleStr); appendStr(hdr, " Login");
//    drawHeader(hdr);
//
//    sf::RectangleShape panel;
//    panel.setSize({ 440.f,350.f }); panel.setPosition((WIN_W - 440) / 2.f, 96.f);
//    panel.setFillColor(COL_PANEL); panel.setOutlineThickness(2.f);
//    panel.setOutlineColor(COL_ACCENT); window.draw(panel);
//
//    float cx = (WIN_W - 360) / 2.f;
//    idBox.set(font, "User ID", cx, 160, 360);
//    passBox.set(font, "Password", cx, 236, 360);
//    passBox.isPassword = true;
//
//    if (hasEvent) { idBox.handleEvent(currentEvent); passBox.handleEvent(currentEvent); }
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//
//    Button loginBtn, backBtn;
//    loginBtn.set(font, "Login", cx, 324, 170, BTN_H, sf::Color(40, 200, 100, 220), sf::Color(20, 160, 80));
//    backBtn.set(font, "Back", cx + 180, 324, 170, BTN_H);
//
//    if (pressed && !wasMousePressed) {
//        if (idBox.box.getGlobalBounds().contains(mouse)) { idBox.active = true;  passBox.active = false; }
//        if (passBox.box.getGlobalBounds().contains(mouse)) { passBox.active = true; idBox.active = false; }
//        if (loginBtn.isClicked(mouse)) { playClick(); doLogin(strToInt(idBox.buffer), passBox.buffer); }
//        else if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_LOGIN; }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//
//    idBox.draw(window); passBox.draw(window);
//    loginBtn.draw(window); backBtn.draw(window);
//
//    
//    if (loginFailCount > 0) {
//        
//        sf::RectangleShape warnBar;
//        warnBar.setSize({ 360.f, 42.f });
//        warnBar.setPosition(cx, 384.f);
//        warnBar.setFillColor(sf::Color(180, 30, 30, 180));
//        warnBar.setOutlineThickness(1.f);
//        warnBar.setOutlineColor(COL_RED);
//        window.draw(warnBar);
//
//        char msg[120]; msg[0] = '\0';
//        appendStr(msg, "Invalid ID or password.  Attempt ");
//        char tmp[4]; intToStr(loginFailCount, tmp);
//        appendStr(msg, tmp); appendStr(msg, " / 3");
//        sf::Text err; err.setFont(font); err.setString(msg);
//        err.setCharacterSize(13); err.setFillColor(sf::Color::White);
//        err.setPosition(cx + 8.f, 395.f); window.draw(err);
//    }
//
//    
//    sf::Text hint; hint.setFont(font);
//    hint.setString("Enter your ID and password, then click Login.");
//    hint.setCharacterSize(12); hint.setFillColor(sf::Color(160, 200, 255, 180));
//    sf::FloatRect hb = hint.getLocalBounds();
//    hint.setPosition((WIN_W - hb.width) / 2.f - hb.left, 436.f);
//    window.draw(hint);
//}
//
//
//void GUI::doLogin(int enteredId, const char* enteredPass) {
//    const char* file = "";
//    int         pwdFld = 0;
//    const char* roleStr = "";
//
//    if (loginRoleSelected == ROLE_PATIENT) { file = "patients.txt"; pwdFld = 5; roleStr = "PATIENT"; }
//    else if (loginRoleSelected == ROLE_DOCTOR) { file = "doctors.txt";  pwdFld = 4; roleStr = "DOCTOR"; }
//    else { file = "admin.txt";    pwdFld = 2; roleStr = "ADMIN"; }
//
//    if (FileHandler::loginCheck(file, enteredId, enteredPass, pwdFld)) {
//      
//        loggedInId = enteredId;
//        loggedInRole = loginRoleSelected;
//        loginFailCount = 0;
//        reloadAll();
//        FileHandler::log(roleStr, enteredId, "SUCCESS");
//
//       
//        ScreenState nextScreen = (loggedInRole == ROLE_PATIENT) ? SCREEN_PATIENT_MENU :
//            (loggedInRole == ROLE_DOCTOR) ? SCREEN_DOCTOR_MENU :
//            SCREEN_ADMIN_MENU;
//
//       
//        char welcomeMsg[160]; welcomeMsg[0] = '\0';
//        appendStr(welcomeMsg, "Login successful! Welcome");
//        if (loggedInRole == ROLE_PATIENT) {
//            Patient* pp = patients.findById(loggedInId);
//            if (pp) { appendStr(welcomeMsg, ", "); appendStr(welcomeMsg, pp->getName()); }
//        }
//        else if (loggedInRole == ROLE_DOCTOR) {
//            Doctor* dd = doctors.findById(loggedInId);
//            if (dd) { appendStr(welcomeMsg, ", Dr. "); appendStr(welcomeMsg, dd->getName()); }
//        }
//        else {
//            appendStr(welcomeMsg, ", Admin");
//        }
//        appendStr(welcomeMsg, "!");
//
//        setMessage(welcomeMsg, nextScreen);   
//    }
//
//    else {
//       
//        loginFailCount++;
//        FileHandler::log(roleStr, enteredId, "FAILED");
//
//        if (loginFailCount >= 3) {
//            FileHandler::log(roleStr, enteredId, "LOCKED");
//            loginFailCount = 0;
//            setMessage("Account locked. Contact admin.", SCREEN_LOGIN);
//        }
//       
//    }
//}
//
//
//void GUI::drawMessage() {
//    drawBackground(); drawHeader("Notice");
//
//    
//    bool isSuccess = false;
//    {
//        const char* kw[] = { "success","booked","cancelled","paid","updated",
//                             "added","removed","discharged","saved","completed","refunded" };
//        for (int i = 0; i < 11; i++) {
//            
//            int ml = strLen(messageText), kl = strLen(kw[i]);
//            for (int j = 0; j <= ml - kl; j++) {
//                int ok = 1;
//                for (int k2 = 0; k2 < kl; k2++)
//                    if (myToLower(messageText[j + k2]) != kw[i][k2]) { ok = 0; break; }
//                if (ok) { isSuccess = true; break; }
//            }
//            if (isSuccess) break;
//        }
//    }
//    sf::Color panelCol = isSuccess ? sf::Color(10, 60, 30, 220) : COL_PANEL;
//    sf::Color borderCol = isSuccess ? COL_GREEN : COL_ACCENT;
//
//    sf::RectangleShape panel;
//    panel.setSize({ 700.f,220.f }); panel.setPosition((WIN_W - 700) / 2.f, 196.f);
//    panel.setFillColor(panelCol); panel.setOutlineThickness(2.f);
//    panel.setOutlineColor(borderCol); window.draw(panel);
//
//    // Icon
//    sf::Text icon; icon.setFont(font);
//    icon.setString(isSuccess ? "✓" : "!");
//    icon.setCharacterSize(28);
//    icon.setFillColor(isSuccess ? COL_GREEN : COL_GOLD);
//    icon.setPosition((WIN_W - 700) / 2.f + 18.f, 210.f);
//    window.draw(icon);
//
//   
//    sf::Text msg; msg.setFont(font); msg.setCharacterSize(15);
//    msg.setFillColor(sf::Color::White);
//    msg.setString(messageText);
//    sf::FloatRect mb = msg.getLocalBounds();
//    msg.setPosition((WIN_W - mb.width) / 2.f - mb.left, 264.f);
//    window.draw(msg);
//
//    Button okBtn;
//    okBtn.set(font, "OK  (Enter)", (WIN_W - 180) / 2.f, 364, 180, BTN_H,
//        isSuccess ? sf::Color(40, 180, 90, 220) : sf::Color(60, 120, 200, 220),
//        isSuccess ? sf::Color(20, 140, 60) : sf::Color(30, 80, 160));
//    okBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//
//    if ((pressed && !wasMousePressed && okBtn.isClicked(mouse)) ||
//        sf::Keyboard::isKeyPressed(sf::Keyboard::Return))
//    {
//        playClick(); currentScreen = returnScreen; wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawPatientMenu() {
//    drawBackground();
//    reloadAll();
//    Patient* p = patients.findById(loggedInId);
//    if (!p) { currentScreen = SCREEN_LOGIN; return; }
//
//    char hdr[80]; hdr[0] = '\0';
//    appendStr(hdr, "Welcome, "); appendStr(hdr, p->getName());
//    drawHeader(hdr);
//
//    
//    sf::RectangleShape bb; bb.setSize({ 820.f,32.f }); bb.setPosition(40.f, 62.f);
//    bb.setFillColor(sf::Color(0, 0, 0, 120)); window.draw(bb);
//    char bs[60]; bs[0] = '\0'; appendStr(bs, "Balance: PKR ");
//    char tmp[20]; floatToStr(p->getBalance(), tmp); appendStr(bs, tmp);
//    sf::Text bt; bt.setFont(font); bt.setString(bs);
//    bt.setCharacterSize(14); bt.setFillColor(COL_GOLD);
//    bt.setPosition(52.f, 70.f); window.draw(bt);
//
//    const char* items[] = {
//        "1.   Book Appointment",    "2.   Cancel Appointment",
//        "3.   View My Appointments","4.   View My Medical Records",
//        "5.   View My Bills",       "6.   Pay Bill",
//        "7.   Top Up Balance",      "8.   Logout"
//    };
//
//    float bx = 40, by = 104, bw = 820, bh = 44, gap = 6;
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    int choice = 0;
//
//    for (int i = 0; i < 8; i++)
//        if (drawMenuRow(window, font, items[i], bx, by + i * (bh + gap), bw, bh, mouse, pressed && !wasMousePressed))
//            choice = i + 1;
//
//    if (pressed && !wasMousePressed && choice > 0) {
//        playClick(); wasMousePressed = true;
//        switch (choice) {
//        case 1:
//            reloadAll();  
//            bookSpecBuf[0] = '\0';
//            inputA.clear();
//            inputA.set(font, "Specialization (e.g. Cardiology):", MARGIN, 100, 440);
//            inputA.active = true;
//            inputB.clear();
//            inputB.set(font, "Enter Doctor ID from results above:", MARGIN, 452, 260);
//            inputB.active = false;
//            scrollBox.init(font, MARGIN, 154, WIN_W - 2 * MARGIN, 280);
//           
//            currentScreen = SCREEN_PATIENT_BOOK;
//            break;
//        case 2:
//            inputA.clear(); inputA.set(font, "Enter Appointment ID to cancel:", MARGIN, 480, 300);
//            inputA.active = true;
//            currentScreen = SCREEN_PATIENT_CANCEL;
//            break;
//        case 3:
//            reloadAll();
//            currentScreen = SCREEN_PATIENT_VIEW_APPTS;
//            break;
//        case 4:
//            reloadAll();
//            currentScreen = SCREEN_PATIENT_VIEW_RECORDS;
//            break;
//        case 5:
//            reloadAll();
//            currentScreen = SCREEN_PATIENT_VIEW_BILLS;
//            break;
//        case 6:
//            inputA.clear(); inputA.set(font, "Enter Bill ID to pay:", MARGIN, 490, 280);
//            inputA.active = true;
//            currentScreen = SCREEN_PATIENT_PAY_BILL;
//            break;
//        case 7:
//            topupAttempts = 0;
//            inputA.clear(); inputA.set(font, "Enter amount to add (PKR):", MARGIN, 170, 280);
//            inputA.active = true;
//            currentScreen = SCREEN_PATIENT_TOPUP;
//            break;
//        case 8:
//            loggedInId = -1; loggedInRole = ROLE_NONE;
//            currentScreen = SCREEN_LOGIN;
//            break;
//        }
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawPatientBook() {
//    drawBackground();
//    drawHeader("Book Appointment \xe2\x80\x94 Step 1: Find a Doctor");
//
//    
//    sf::Text info; info.setFont(font);
//    info.setString("Type specialization and click Search. Then enter a Doctor ID and click Next.");
//    info.setCharacterSize(13); info.setFillColor(COL_TXT_LG);
//    info.setPosition(MARGIN, 62); window.draw(info);
//
//   
//    inputA.set(font, "Specialization (e.g. Cardiology):", MARGIN, 100, 440);
//    inputB.set(font, "Enter Doctor ID from results above:", MARGIN, 452, 260);
//
//    if (hasEvent) { inputA.handleEvent(currentEvent); inputB.handleEvent(currentEvent); }
//    inputA.draw(window);
//    inputB.draw(window);
//
//   
//    Button searchBtn, nextBtn, backBtn;
//    searchBtn.set(font, "Search", MARGIN + 450, 100, 130, 36,
//        sf::Color(40, 140, 255, 220), sf::Color(20, 100, 200));
//    nextBtn.set(font, "Next: Pick Date ->", MARGIN + 270, 452, 210, 36,
//        sf::Color(40, 200, 100, 220), sf::Color(20, 160, 80));
//    backBtn.set(font, "< Back to Menu", MARGIN, 610, 160, 38);
//    searchBtn.draw(window);
//    nextBtn.draw(window);
//    backBtn.draw(window);
//
//   
//    scrollBox.set(font, MARGIN, 154, WIN_W - 2 * MARGIN, 280);
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//
//    if (pressed && !wasMousePressed) {
//
//       
//        if (inputA.box.getGlobalBounds().contains(mouse)) { inputA.active = true;  inputB.active = false; }
//        if (inputB.box.getGlobalBounds().contains(mouse)) { inputB.active = true;  inputA.active = false; }
//
//       
//        if (backBtn.isClicked(mouse)) {
//            playClick();
//            currentScreen = SCREEN_PATIENT_MENU;
//        }
//
//       
//        else if (searchBtn.isClicked(mouse)) {
//            playClick();
//            scrollBox.clearLines();
//
//            if (strLen(inputA.buffer) == 0) {
//                scrollBox.addLine("  Please enter a specialization first.");
//            }
//            else {
//                reloadAll();   
//
//                int found = 0;
//                Doctor* all = doctors.getAll();
//                int n = doctors.size();
//
//                for (int i = 0; i < n; i++) {
//                    
//                    if (strCompareCI(all[i].getSpecialization(), inputA.buffer)) {
//                        if (found == 0) {
//                            
//                            char hdr[120]; hdr[0] = '\0';
//                            appendStr(hdr, "  Results for: ");
//                            appendStr(hdr, inputA.buffer);
//                            scrollBox.addLine(hdr);
//                            scrollBox.addLine("  ID  |  Name  |  Specialization  |  Fee (PKR)");
//                            scrollBox.addLine("  -----------------------------------------------");
//                        }
//                        found++;
//                        char line[400]; line[0] = '\0'; char tmp[30];
//                        appendStr(line, "  ");
//                        intToStr(all[i].getId(), tmp);           appendStr(line, tmp); appendStr(line, "  |  ");
//                        appendStr(line, all[i].getName());       appendStr(line, "  |  ");
//                        appendStr(line, all[i].getSpecialization()); appendStr(line, "  |  PKR ");
//                        floatToStr(all[i].getFee(), tmp);        appendStr(line, tmp);
//                        scrollBox.addLine(line);
//                    }
//                }
//
//                if (found == 0) {
//                    char msg[200]; msg[0] = '\0';
//                    appendStr(msg, "  No doctor with specialization '");
//                    appendStr(msg, inputA.buffer);
//                    appendStr(msg, "' found. Try again or go Back.");
//                    scrollBox.addLine(msg);
//                }
//            }
//        }
//
//       
//        else if (nextBtn.isClicked(mouse)) {
//            playClick();
//            int did = strToInt(inputB.buffer);
//            Doctor* d = doctors.findById(did);
//            if (!d) {
//                setMessage(
//                    "Doctor not found. Please enter a valid Doctor ID shown in the results.",
//                    SCREEN_PATIENT_BOOK);
//                wasMousePressed = true;
//                return;
//            }
//            bookDoctorId = did;
//            bookDateAttempts = 0;
//            inputA.clear();
//            inputA.set(font, "Enter date (DD-MM-YYYY):", MARGIN, 170, 260);
//            inputA.active = true;
//            currentScreen = SCREEN_PATIENT_BOOK_DATE;
//        }
//
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//void GUI::drawPatientBookDoctor() {
//    currentScreen = SCREEN_PATIENT_BOOK;
//}
//
//
//void GUI::drawPatientBookDate() {
//    drawBackground();
//    drawHeader("Book Appointment — Step 2: Choose Date");
//
//   
//    Doctor* d = doctors.findById(bookDoctorId);
//    if (d) {
//        sf::RectangleShape infoBg;
//        infoBg.setSize({ 820.f,28.f }); infoBg.setPosition(MARGIN, 62.f);
//        infoBg.setFillColor(sf::Color(0, 0, 0, 120)); window.draw(infoBg);
//
//        char info2[200]; info2[0] = '\0';
//        appendStr(info2, "Doctor: "); appendStr(info2, d->getName());
//        appendStr(info2, "  |  Spec: "); appendStr(info2, d->getSpecialization());
//        appendStr(info2, "  |  Fee: PKR ");
//        char tmp[20]; floatToStr(d->getFee(), tmp); appendStr(info2, tmp);
//        sf::Text ti; ti.setFont(font); ti.setString(info2);
//        ti.setCharacterSize(13); ti.setFillColor(COL_GOLD);
//        ti.setPosition(MARGIN + 6.f, 68.f); window.draw(ti);
//    }
//
//    sf::Text hint; hint.setFont(font);
//    hint.setString("Format: DD-MM-YYYY   (Must be today or a future date)");
//    hint.setCharacterSize(13); hint.setFillColor(COL_TXT_LG);
//    hint.setPosition(MARGIN, 100.f); window.draw(hint);
//
//    inputA.set(font, "Date (DD-MM-YYYY):", MARGIN, 144, 260);
//    if (hasEvent) inputA.handleEvent(currentEvent);
//    inputA.draw(window);
//
//   
//    if (bookDateAttempts > 0) {
//        char atMsg[80]; atMsg[0] = '\0';
//        appendStr(atMsg, "Invalid attempts: ");
//        char t[4]; intToStr(bookDateAttempts, t); appendStr(atMsg, t);
//        appendStr(atMsg, " / 3");
//        sf::Text at; at.setFont(font); at.setString(atMsg);
//        at.setCharacterSize(13); at.setFillColor(COL_RED);
//        at.setPosition(MARGIN, 188.f); window.draw(at);
//    }
//
//    Button nextBtn, backBtn;
//    nextBtn.set(font, "Check Slots ->", MARGIN, 220, 180, BTN_H,
//        sf::Color(40, 140, 255, 220), sf::Color(20, 100, 200));
//    backBtn.set(font, "< Back", MARGIN + 190, 220, 120, BTN_H);
//    nextBtn.draw(window); backBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//
//    if (pressed && !wasMousePressed) {
//        if (inputA.box.getGlobalBounds().contains(mouse)) inputA.active = true;
//
//        if (backBtn.isClicked(mouse)) {
//            playClick(); currentScreen = SCREEN_PATIENT_BOOK;
//        }
//        else if (nextBtn.isClicked(mouse)) {
//            playClick();
//            if (!Validator::validDate(inputA.buffer)) {
//                bookDateAttempts++;
//                if (bookDateAttempts >= 3) {
//                    bookDateAttempts = 0;
//                    setMessage("Too many invalid dates. Returning to menu.", SCREEN_PATIENT_MENU);
//                    wasMousePressed = true; return;
//                }
//                char errMsg[140]; errMsg[0] = '\0';
//                appendStr(errMsg, "Invalid date. Use format DD-MM-YYYY and ensure it is today or future. Attempt ");
//                char t[4]; intToStr(bookDateAttempts, t);
//                appendStr(errMsg, t); appendStr(errMsg, " / 3");
//                setMessage(errMsg, SCREEN_PATIENT_BOOK_DATE);
//                wasMousePressed = true; return;
//            }
//            strCopy(bookDate, inputA.buffer);
//            inputA.clear();
//            inputA.set(font, "Time Slot (e.g. 09:00):", MARGIN, 236, 220);
//            inputA.active = false;
//            currentScreen = SCREEN_PATIENT_BOOK_SLOT;
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//void GUI::drawPatientBookSlot() {
//    drawBackground();
//    drawHeader("Book Appointment — Step 3: Choose Time Slot");
//
//    reloadAll();
//
//    int avail[8];
//    getSlotAvailability(bookDoctorId, bookDate, avail);
//    const char* slots[8] = { "09:00","10:00","11:00","12:00","13:00","14:00","15:00","16:00" };
//
//   
//    char subHdr[100]; subHdr[0] = '\0';
//    appendStr(subHdr, "Date: "); appendStr(subHdr, bookDate);
//    Doctor* doc = doctors.findById(bookDoctorId);
//    if (doc) { appendStr(subHdr, "   Doctor: Dr. "); appendStr(subHdr, doc->getName()); }
//    sf::Text info; info.setFont(font); info.setString(subHdr);
//    info.setCharacterSize(13); info.setFillColor(COL_GOLD);
//    info.setPosition(MARGIN, 62); window.draw(info);
//
//    sf::Text legend; legend.setFont(font);
//    legend.setString("Green = Available   Red = Taken   Click a green slot or type below and confirm.");
//    legend.setCharacterSize(12); legend.setFillColor(COL_TXT_LG);
//    legend.setPosition(MARGIN, 82); window.draw(legend);
//
//   
//    float sx = MARGIN, sy = 104, sw = 192, sh = 48, gap = 8;
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    int chosenSlotIdx = -1;
//
//    for (int i = 0; i < 8; i++) {
//        float cx2 = sx + (i % 4) * (sw + 10);
//        float cy2 = sy + (i / 4) * (sh + gap);
//        sf::RectangleShape sbox;
//        sbox.setSize({ sw,sh }); sbox.setPosition(cx2, cy2);
//        bool hov = sbox.getGlobalBounds().contains(mouse);
//        if (avail[i])
//            sbox.setFillColor(hov ? sf::Color(55, 200, 110, 240) : sf::Color(35, 150, 80, 210));
//        else
//            sbox.setFillColor(sf::Color(150, 35, 35, 190));
//        sbox.setOutlineThickness(1.f);
//        sbox.setOutlineColor(sf::Color(255, 255, 255, 120));
//        window.draw(sbox);
//
//        sf::Text st; st.setFont(font); st.setString(slots[i]);
//        st.setCharacterSize(16); st.setFillColor(sf::Color::White);
//        st.setPosition(cx2 + 8, cy2 + 6); window.draw(st);
//
//        sf::Text av2; av2.setFont(font);
//        av2.setString(avail[i] ? "Free" : "Taken");
//        av2.setCharacterSize(11);
//        av2.setFillColor(avail[i] ? sf::Color(180, 255, 200) : sf::Color(255, 160, 160));
//        av2.setPosition(cx2 + 8, cy2 + 28); window.draw(av2);
//
//        if (pressed && !wasMousePressed && avail[i] && sbox.getGlobalBounds().contains(mouse))
//            chosenSlotIdx = i;
//    }
//
//    sf::Text manHint; manHint.setFont(font);
//    manHint.setString("Or type slot manually:");
//    manHint.setCharacterSize(12); manHint.setFillColor(COL_TXT_LG);
//    manHint.setPosition(MARGIN, 218); window.draw(manHint);
//
//    inputA.set(font, "Time Slot (e.g. 09:00):", MARGIN, 252, 220);
//    if (hasEvent) inputA.handleEvent(currentEvent);
//    inputA.draw(window);
//
//    Button confirmBtn, backBtn;
//    confirmBtn.set(font, "Confirm Slot", MARGIN, 322, 180, BTN_H,
//        sf::Color(40, 200, 100, 220), sf::Color(20, 160, 80));
//    backBtn.set(font, "< Back", MARGIN + 190, 322, 120, BTN_H);
//    confirmBtn.draw(window); backBtn.draw(window);
//
//    
//    if (doc) {
//        char feeInfo[120]; feeInfo[0] = '\0';
//        appendStr(feeInfo, "Consultation Fee: PKR ");
//        char tmp[20]; floatToStr(doc->getFee(), tmp); appendStr(feeInfo, tmp);
//        Patient* pp = patients.findById(loggedInId);
//        if (pp) {
//            appendStr(feeInfo, "   |   Your Balance: PKR ");
//            floatToStr(pp->getBalance(), tmp); appendStr(feeInfo, tmp);
//        }
//        sf::Text fi; fi.setFont(font); fi.setString(feeInfo);
//        fi.setCharacterSize(13); fi.setFillColor(COL_GOLD);
//        fi.setPosition(MARGIN, 384); window.draw(fi);
//    }
//
//    
//    int doBook = 0;
//    char chosenSlot[10]; chosenSlot[0] = '\0';
//
//    if (pressed && !wasMousePressed) {
//        if (inputA.box.getGlobalBounds().contains(mouse)) inputA.active = true;
//
//        if (backBtn.isClicked(mouse)) {
//            playClick(); currentScreen = SCREEN_PATIENT_BOOK_DATE;
//            wasMousePressed = true; return;
//        }
//
//        if (chosenSlotIdx >= 0) {
//            strCopy(chosenSlot, slots[chosenSlotIdx]);
//            doBook = 1;
//        }
//        else if (confirmBtn.isClicked(mouse)) {
//            playClick();
//            strCopy(chosenSlot, inputA.buffer);
//            if (!Validator::validTimeSlot(chosenSlot)) {
//                setMessage("Invalid time slot. Choose from 09:00 to 16:00.", SCREEN_PATIENT_BOOK_SLOT);
//                wasMousePressed = true; return;
//            }
//            bool taken = false;
//            Appointment* all = appointments.getAll();
//            for (int i = 0; i < appointments.size(); i++) {
//                if (all[i].getDoctorId() == bookDoctorId &&
//                    strCompare(all[i].getDate(), bookDate) &&
//                    strCompare(all[i].getTimeSlot(), chosenSlot) &&
//                    !strCompare(all[i].getStatus(), "cancelled"))
//                {
//                    taken = true; break;
//                }
//            }
//            if (taken) {
//                try { throw SlotUnavailableException("That slot is already taken. Please choose another."); }
//                catch (SlotUnavailableException& e) {
//                    setMessage(e.what(), SCREEN_PATIENT_BOOK_SLOT);
//                    wasMousePressed = true; return;
//                }
//            }
//            doBook = 1;
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//
//    if (doBook) {
//        strCopy(bookSlot, chosenSlot);
//        Doctor* d2 = doctors.findById(bookDoctorId);
//        Patient* p = patients.findById(loggedInId);
//        if (!d2 || !p) { setMessage("Data error. Please try again.", SCREEN_PATIENT_MENU); return; }
//
//        float fee = d2->getFee();
//
//        try {
//            Appointment* all2 = appointments.getAll();
//            for (int i = 0; i < appointments.size(); i++) {
//                if (all2[i].getDoctorId() == bookDoctorId &&
//                    strCompare(all2[i].getDate(), bookDate) &&
//                    strCompare(all2[i].getTimeSlot(), bookSlot) &&
//                    !strCompare(all2[i].getStatus(), "cancelled"))
//                {
//                    throw SlotUnavailableException("Time slot is no longer available.");
//                }
//            }
//
//            if (!((*p) >= fee)) {
//                char msg[240]; msg[0] = '\0';
//                appendStr(msg, "Insufficient balance. Required: PKR ");
//                char tmp[20]; floatToStr(fee, tmp); appendStr(msg, tmp);
//                appendStr(msg, "  |  Available: PKR ");
//                floatToStr(p->getBalance(), tmp); appendStr(msg, tmp);
//                throw InsufficientFundsException(msg);
//            }
//
//            *p -= fee;
//
//            int apptId = FileHandler::generateId("appointments.txt");
//            int billId = FileHandler::generateId("bills.txt");
//
//            char apptLine[300];
//            buildAppointmentLine(apptLine, apptId, loggedInId, bookDoctorId, bookDate, bookSlot, "pending");
//            FileHandler::append("appointments.txt", apptLine);
//
//            char today[11]; getTodayStr(today);
//            char billLine[300];
//            buildBillLine(billLine, billId, loggedInId, apptId, fee, "unpaid", today);
//            FileHandler::append("bills.txt", billLine);
//
//            char patLine[300]; buildPatientLine(patLine, *p);
//            FileHandler::updateById("patients.txt", loggedInId, patLine);
//
//            reloadAll();
//
//            char msg2[160]; msg2[0] = '\0';
//            appendStr(msg2, "Appointment booked successfully!  Appointment ID: ");
//            char tmp2[10]; intToStr(apptId, tmp2); appendStr(msg2, tmp2);
//            appendStr(msg2, "   Fee deducted: PKR ");
//            char tmp3[20]; floatToStr(fee, tmp3); appendStr(msg2, tmp3);
//            setMessage(msg2, SCREEN_PATIENT_MENU);
//        }
//        catch (SlotUnavailableException& e) { setMessage(e.what(), SCREEN_PATIENT_BOOK_SLOT); }
//        catch (InsufficientFundsException& e) { setMessage(e.what(), SCREEN_PATIENT_MENU); }
//    }
//}
//
//void GUI::drawPatientCancel() {
//    drawBackground(); drawHeader("Cancel Appointment");
//
//    reloadAll();
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 340);
//    scrollBox.clearLines();
//    scrollBox.addLine("Appt ID  |  Doctor Name  |  Specialization  |  Date  |  Time Slot");
//    scrollBox.addLine("-------------------------------------------------------------------");
//
//    Appointment* all = appointments.getAll();
//    int n = appointments.size(); int pendCount = 0;
//    for (int i = 0; i < n; i++) {
//        if (all[i].getPatientId() == loggedInId && strCompare(all[i].getStatus(), "pending")) {
//            char line[300]; line[0] = '\0'; char tmp[20];
//            intToStr(all[i].getId(), tmp);     appendStr(line, tmp); appendStr(line, "  |  ");
//            Doctor* d = doctors.findById(all[i].getDoctorId());
//            appendStr(line, d ? d->getName() : "?"); appendStr(line, "  |  ");
//            appendStr(line, d ? d->getSpecialization() : "?"); appendStr(line, "  |  ");
//            appendStr(line, all[i].getDate());  appendStr(line, "  |  ");
//            appendStr(line, all[i].getTimeSlot());
//            scrollBox.addLine(line); pendCount++;
//        }
//    }
//    if (pendCount == 0) scrollBox.addLine("You have no pending appointments.");
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    inputA.set(font, "Enter Appointment ID to cancel:", MARGIN, 430, 300);
//    if (hasEvent) inputA.handleEvent(currentEvent);
//    inputA.draw(window);
//
//    Button cancelBtn, backBtn;
//    cancelBtn.set(font, "Cancel Appointment", MARGIN, 510, 220, BTN_H,
//        sf::Color(220, 60, 60, 220), sf::Color(200, 20, 20));
//    backBtn.set(font, "< Back to Menu", MARGIN + 230, 510, 150, BTN_H);
//    cancelBtn.draw(window); backBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//
//    if (pressed && !wasMousePressed) {
//        if (inputA.box.getGlobalBounds().contains(mouse)) inputA.active = true;
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_PATIENT_MENU; }
//        else if (cancelBtn.isClicked(mouse)) {
//            playClick();
//            int aid = strToInt(inputA.buffer);
//            Appointment* appt = appointments.findById(aid);
//            try {
//                if (!appt || appt->getPatientId() != loggedInId)
//                    throw InvalidInputException("Invalid appointment ID. It does not belong to you.");
//                if (!strCompare(appt->getStatus(), "pending"))
//                    throw InvalidInputException("Appointment is not pending and cannot be cancelled.");
//
//                Doctor* d = doctors.findById(appt->getDoctorId());
//                Patient* p = patients.findById(loggedInId);
//                float fee = d ? d->getFee() : 0.f;
//
//                if (p) *p += fee;
//
//                char aline[300];
//                buildAppointmentLine(aline, appt->getId(), appt->getPatientId(),
//                    appt->getDoctorId(), appt->getDate(), appt->getTimeSlot(), "cancelled");
//                FileHandler::updateById("appointments.txt", aid, aline);
//
//                Bill* bAll = bills.getAll(); int bn = bills.size();
//                for (int i = 0; i < bn; i++) {
//                    if (bAll[i].getAppointmentId() == aid) {
//                        char bline[300];
//                        buildBillLine(bline, bAll[i].getId(), bAll[i].getPatientId(),
//                            bAll[i].getAppointmentId(), bAll[i].getAmount(),
//                            "cancelled", bAll[i].getDate());
//                        FileHandler::updateById("bills.txt", bAll[i].getId(), bline);
//                        break;
//                    }
//                }
//
//                if (p) {
//                    char pline[300]; buildPatientLine(pline, *p);
//                    FileHandler::updateById("patients.txt", loggedInId, pline);
//                }
//
//                reloadAll();
//
//                char msg[160]; msg[0] = '\0';
//                appendStr(msg, "Appointment cancelled successfully!  PKR ");
//                char tmp[20]; floatToStr(fee, tmp); appendStr(msg, tmp);
//                appendStr(msg, " refunded to your balance.");
//                setMessage(msg, SCREEN_PATIENT_MENU);
//            }
//            catch (InvalidInputException& e) {
//                setMessage(e.what(), SCREEN_PATIENT_CANCEL);
//            }
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawPatientViewAppts() {
//    drawBackground(); drawHeader("My Appointments (sorted by date ascending)");
//
//    reloadAll();
//    Appointment* all = appointments.getAll(); int n = appointments.size();
//    int cnt = 0;
//    for (int i = 0; i < n; i++) if (all[i].getPatientId() == loggedInId) cnt++;
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 530);
//    scrollBox.clearLines();
//
//    if (cnt == 0) {
//        scrollBox.addLine("No appointments found.");
//    }
//    else {
//        Appointment* mine = new Appointment[cnt + 1];
//        int k = 0;
//        for (int i = 0; i < n; i++) if (all[i].getPatientId() == loggedInId) mine[k++] = all[i];
//        sortAppointmentsByDate(mine, k, 1);
//
//        scrollBox.addLine("ID  |  Doctor  |  Specialization  |  Date  |  Time  |  Status");
//        scrollBox.addLine("---------------------------------------------------------------");
//        for (int i = 0; i < k; i++) {
//            Doctor* d = doctors.findById(mine[i].getDoctorId());
//            char line[400]; line[0] = '\0'; char tmp[20];
//            intToStr(mine[i].getId(), tmp);         appendStr(line, tmp); appendStr(line, "  |  ");
//            appendStr(line, d ? d->getName() : "?");    appendStr(line, "  |  ");
//            appendStr(line, d ? d->getSpecialization() : "?"); appendStr(line, "  |  ");
//            appendStr(line, mine[i].getDate());     appendStr(line, "  |  ");
//            appendStr(line, mine[i].getTimeSlot()); appendStr(line, "  |  ");
//            appendStr(line, mine[i].getStatus());
//            scrollBox.addLine(line);
//        }
//        delete[] mine;
//    }
//
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    Button backBtn; backBtn.set(font, "< Back to Menu", MARGIN, 614, 160, BTN_H);
//    backBtn.draw(window);
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_PATIENT_MENU; }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawPatientViewRecords() {
//    drawBackground(); drawHeader("My Medical Records (most recent first)");
//
//    reloadAll();
//    Prescription* all = prescriptions.getAll(); int n = prescriptions.size();
//    int cnt = 0;
//    for (int i = 0; i < n; i++) if (all[i].getPatientId() == loggedInId) cnt++;
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 530);
//    scrollBox.clearLines();
//
//    if (cnt == 0) {
//        scrollBox.addLine("No medical records found.");
//    }
//    else {
//        Prescription* mine = new Prescription[cnt + 1];
//        int k = 0;
//        for (int i = 0; i < n; i++) if (all[i].getPatientId() == loggedInId) mine[k++] = all[i];
//        sortPrescriptionsByDate(mine, k, 0);
//
//        for (int i = 0; i < k; i++) {
//            char l1[300]; l1[0] = '\0';
//            appendStr(l1, "Date: "); appendStr(l1, mine[i].getDate());
//            Doctor* d = doctors.findById(mine[i].getDoctorId());
//            appendStr(l1, "  |  Dr: "); appendStr(l1, d ? d->getName() : "?");
//            scrollBox.addLine(l1);
//            char l2[600]; l2[0] = '\0';
//            appendStr(l2, "  Medicines: "); appendStr(l2, mine[i].getMedicines());
//            scrollBox.addLine(l2);
//            char l3[400]; l3[0] = '\0';
//            appendStr(l3, "  Notes: "); appendStr(l3, mine[i].getNotes());
//            scrollBox.addLine(l3);
//            scrollBox.addLine("  -----------------------------------------------");
//        }
//        delete[] mine;
//    }
//
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    Button backBtn; backBtn.set(font, "< Back to Menu", MARGIN, 614, 160, BTN_H);
//    backBtn.draw(window);
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_PATIENT_MENU; }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//void GUI::drawPatientViewBills() {
//    drawBackground(); drawHeader("My Bills");
//
//    reloadAll();
//    Bill* all = bills.getAll(); int n = bills.size();
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 490);
//    scrollBox.clearLines();
//    scrollBox.addLine("Bill ID  |  Appt ID  |  Amount (PKR)  |  Status  |  Date");
//    scrollBox.addLine("------------------------------------------------------------");
//
//    float total = 0.f; bool any = false;
//    for (int i = 0; i < n; i++) {
//        if (all[i].getPatientId() != loggedInId) continue;
//        any = true;
//        if (strCompare(all[i].getStatus(), "unpaid")) total += all[i].getAmount();
//        char line[300]; line[0] = '\0'; char tmp[20];
//        intToStr(all[i].getId(), tmp);             appendStr(line, tmp); appendStr(line, "  |  ");
//        intToStr(all[i].getAppointmentId(), tmp);  appendStr(line, tmp); appendStr(line, "  |  PKR ");
//        floatToStr(all[i].getAmount(), tmp);        appendStr(line, tmp); appendStr(line, "  |  ");
//        appendStr(line, all[i].getStatus());        appendStr(line, "  |  ");
//        appendStr(line, all[i].getDate());
//        scrollBox.addLine(line);
//    }
//    if (!any) scrollBox.addLine("No bills found.");
//    scrollBox.addLine("------------------------------------------------------------");
//    char tl[100]; tl[0] = '\0';
//    appendStr(tl, "Total Outstanding (Unpaid): PKR ");
//    char tmp[20]; floatToStr(total, tmp); appendStr(tl, tmp);
//    scrollBox.addLine(tl);
//
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    Button backBtn; backBtn.set(font, "< Back to Menu", MARGIN, 578, 160, BTN_H);
//    backBtn.draw(window);
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_PATIENT_MENU; }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawPatientPayBill() {
//    drawBackground(); drawHeader("Pay Bill");
//
//    reloadAll();
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 350);
//    scrollBox.clearLines();
//    scrollBox.addLine("Bill ID  |  Amount (PKR)  |  Date");
//    scrollBox.addLine("------------------------------------");
//    Bill* all = bills.getAll(); int n = bills.size(); bool any = false;
//    for (int i = 0; i < n; i++) {
//        if (all[i].getPatientId() == loggedInId && strCompare(all[i].getStatus(), "unpaid")) {
//            char line[200]; line[0] = '\0'; char tmp[20];
//            intToStr(all[i].getId(), tmp);           appendStr(line, tmp); appendStr(line, "  |  PKR ");
//            floatToStr(all[i].getAmount(), tmp);      appendStr(line, tmp); appendStr(line, "  |  ");
//            appendStr(line, all[i].getDate());
//            scrollBox.addLine(line); any = true;
//        }
//    }
//    if (!any) scrollBox.addLine("No unpaid bills.");
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    inputA.set(font, "Enter Bill ID to pay:", MARGIN, 440, 260);
//    if (hasEvent) inputA.handleEvent(currentEvent);
//    inputA.draw(window);
//
//    Button payBtn, backBtn;
//    payBtn.set(font, "Pay Bill", MARGIN, 518, 160, BTN_H,
//        sf::Color(40, 200, 100, 220), sf::Color(20, 160, 80));
//    backBtn.set(font, "< Back to Menu", MARGIN + 170, 518, 160, BTN_H);
//    payBtn.draw(window); backBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (inputA.box.getGlobalBounds().contains(mouse)) inputA.active = true;
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_PATIENT_MENU; }
//        else if (payBtn.isClicked(mouse)) {
//            playClick();
//            int bid = strToInt(inputA.buffer);
//            Bill* bill = bills.findById(bid);
//            Patient* p = patients.findById(loggedInId);
//            try {
//                if (!bill || bill->getPatientId() != loggedInId)
//                    throw InvalidInputException("Bill not found or does not belong to you.");
//                if (!strCompare(bill->getStatus(), "unpaid"))
//                    throw InvalidInputException("This bill is not unpaid.");
//                if (!p)
//                    throw InvalidInputException("Patient record error.");
//
//                if (!((*p) >= bill->getAmount())) {
//                    char msg[200]; msg[0] = '\0';
//                    appendStr(msg, "Insufficient balance. Bill: PKR ");
//                    char tmp[20]; floatToStr(bill->getAmount(), tmp); appendStr(msg, tmp);
//                    appendStr(msg, "  |  Available: PKR ");
//                    floatToStr(p->getBalance(), tmp); appendStr(msg, tmp);
//                    throw InsufficientFundsException(msg);
//                }
//
//                *p -= bill->getAmount();
//
//                char bline[300];
//                buildBillLine(bline, bill->getId(), bill->getPatientId(),
//                    bill->getAppointmentId(), bill->getAmount(), "paid", bill->getDate());
//                FileHandler::updateById("bills.txt", bill->getId(), bline);
//
//                char pline[300]; buildPatientLine(pline, *p);
//                FileHandler::updateById("patients.txt", loggedInId, pline);
//
//                reloadAll();
//
//                char msg[200]; msg[0] = '\0';
//                appendStr(msg, "Bill paid successfully!  Remaining balance: PKR ");
//                char tmp[20]; floatToStr(p->getBalance(), tmp); appendStr(msg, tmp);
//                setMessage(msg, SCREEN_PATIENT_MENU);
//            }
//            catch (InvalidInputException& e) { setMessage(e.what(), SCREEN_PATIENT_PAY_BILL); }
//            catch (InsufficientFundsException& e) { setMessage(e.what(), SCREEN_PATIENT_PAY_BILL); }
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//void GUI::drawPatientTopUp() {
//    drawBackground(); drawHeader("Top Up Balance");
//    reloadAll();
//    Patient* p = patients.findById(loggedInId);
//    if (p) {
//        char cur[80]; cur[0] = '\0'; appendStr(cur, "Current balance: PKR ");
//        char tmp[20]; floatToStr(p->getBalance(), tmp); appendStr(cur, tmp);
//        sf::Text ct; ct.setFont(font); ct.setString(cur);
//        ct.setCharacterSize(15); ct.setFillColor(COL_GOLD);
//        ct.setPosition(MARGIN, 76); window.draw(ct);
//    }
//
//    if (topupAttempts > 0) {
//        char at[80]; at[0] = '\0'; appendStr(at, "Invalid attempts: ");
//        char t[4]; intToStr(topupAttempts, t); appendStr(at, t); appendStr(at, " / 3");
//        sf::Text atxt; atxt.setFont(font); atxt.setString(at);
//        atxt.setCharacterSize(13); atxt.setFillColor(COL_RED);
//        atxt.setPosition(MARGIN, 106); window.draw(atxt);
//    }
//
//    inputA.set(font, "Enter amount to add (PKR):", MARGIN, 142, 300);
//    if (hasEvent) inputA.handleEvent(currentEvent);
//    inputA.draw(window);
//
//    Button addBtn, backBtn;
//    addBtn.set(font, "Add Balance", MARGIN, 220, 160, BTN_H,
//        sf::Color(40, 200, 100, 220), sf::Color(20, 160, 80));
//    backBtn.set(font, "< Back to Menu", MARGIN + 170, 220, 160, BTN_H);
//    addBtn.draw(window); backBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (inputA.box.getGlobalBounds().contains(mouse)) inputA.active = true;
//        if (backBtn.isClicked(mouse)) {
//            playClick(); topupAttempts = 0; currentScreen = SCREEN_PATIENT_MENU;
//        }
//        else if (addBtn.isClicked(mouse)) {
//            playClick();
//            float amt = strToFloat(inputA.buffer);
//            if (amt <= 0.f) {
//                topupAttempts++;
//                try {
//                    if (topupAttempts >= 3) {
//                        topupAttempts = 0;
//                        throw InvalidInputException("Too many invalid attempts. Returning to menu.");
//                    }
//                    char errMsg[140]; errMsg[0] = '\0';
//                    appendStr(errMsg, "Invalid amount. Must be greater than 0. Attempt ");
//                    char t[4]; intToStr(topupAttempts, t);
//                    appendStr(errMsg, t); appendStr(errMsg, " / 3");
//                    throw InvalidInputException(errMsg);
//                }
//                catch (InvalidInputException& e) {
//                    if (topupAttempts == 0) setMessage(e.what(), SCREEN_PATIENT_MENU);
//                    else                  setMessage(e.what(), SCREEN_PATIENT_TOPUP);
//                }
//            }
//            else {
//                Patient* p2 = patients.findById(loggedInId);
//                if (!p2) { setMessage("Patient record error.", SCREEN_PATIENT_MENU); }
//                else {
//                    *p2 += amt;
//                    char pline[300]; buildPatientLine(pline, *p2);
//                    FileHandler::updateById("patients.txt", loggedInId, pline);
//                    reloadAll(); topupAttempts = 0;
//
//                    char msg[140]; msg[0] = '\0';
//                    appendStr(msg, "Balance updated successfully!  New balance: PKR ");
//                    char tmp[20]; floatToStr(p2->getBalance(), tmp); appendStr(msg, tmp);
//                    setMessage(msg, SCREEN_PATIENT_MENU);
//                }
//            }
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawDoctorMenu() {
//    drawBackground();
//    Doctor* d = doctors.findById(loggedInId);
//    if (!d) { currentScreen = SCREEN_LOGIN; return; }
//    char hdr[120]; hdr[0] = '\0';
//    appendStr(hdr, "Dr. "); appendStr(hdr, d->getName());
//    appendStr(hdr, "  |  "); appendStr(hdr, d->getSpecialization());
//    drawHeader(hdr);
//
//    const char* items[] = {
//        "1.   View Today's Appointments",
//        "2.   Mark Appointment Complete",
//        "3.   Mark Appointment No-Show",
//        "4.   Write Prescription",
//        "5.   View Patient Medical History",
//        "6.   Logout"
//    };
//
//    float bx = 40, by = 70, bw = 820, bh = 46, gap = 6;
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    int choice = 0;
//    for (int i = 0; i < 6; i++)
//        if (drawMenuRow(window, font, items[i], bx, by + i * (bh + gap), bw, bh, mouse, pressed && !wasMousePressed))
//            choice = i + 1;
//
//    if (pressed && !wasMousePressed && choice > 0) {
//        wasMousePressed = true; playClick();
//        switch (choice) {
//        case 1: reloadAll(); currentScreen = SCREEN_DOCTOR_TODAY; break;
//        case 2:
//            reloadAll();
//            inputA.clear(); inputA.set(font, "Enter Appointment ID:", MARGIN, 392, 280); inputA.active = true;
//            currentScreen = SCREEN_DOCTOR_COMPLETE; break;
//        case 3:
//            reloadAll();
//            inputA.clear(); inputA.set(font, "Enter Appointment ID:", MARGIN, 392, 280); inputA.active = true;
//            currentScreen = SCREEN_DOCTOR_NOSHOW; break;
//        case 4:
//            reloadAll();
//            inputA.clear(); inputA.set(font, "Appointment ID (completed):", MARGIN, 162, 360); inputA.active = true;
//            inputB.clear(); inputB.set(font, "Medicines (e.g. Paracetamol 500mg;Amoxicillin 250mg):", MARGIN, 236, 800); inputB.active = false;
//            inputC.clear(); inputC.set(font, "Notes (max 300 chars):", MARGIN, 312, 800); inputC.active = false;
//            currentScreen = SCREEN_DOCTOR_PRESCRIPTION; break;
//        case 5:
//            reloadAll();
//            inputA.clear(); inputA.set(font, "Patient ID:", MARGIN, 200, 260); inputA.active = true;
//            scrollBox.clearLines();
//            currentScreen = SCREEN_DOCTOR_HISTORY; break;
//        case 6:
//            loggedInId = -1; loggedInRole = ROLE_NONE; currentScreen = SCREEN_LOGIN; break;
//        }
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawDoctorToday() {
//    drawBackground(); drawHeader("Today's Appointments");
//    char today[11]; getTodayStr(today);
//
//    Appointment* all = appointments.getAll(); int n = appointments.size(); int cnt = 0;
//    for (int i = 0; i < n; i++) if (all[i].getDoctorId() == loggedInId && strCompare(all[i].getDate(), today)) cnt++;
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 530);
//    scrollBox.clearLines();
//    char tl[50]; tl[0] = '\0'; appendStr(tl, "Today: "); appendStr(tl, today);
//    scrollBox.addLine(tl);
//
//    if (cnt == 0) {
//        scrollBox.addLine("No appointments scheduled for today.");
//    }
//    else {
//        Appointment* mine = new Appointment[cnt + 1]; int k = 0;
//        for (int i = 0; i < n; i++) if (all[i].getDoctorId() == loggedInId && strCompare(all[i].getDate(), today)) mine[k++] = all[i];
//        sortAppointmentsBySlot(mine, k);
//        scrollBox.addLine("Appt ID  |  Patient Name  |  Time Slot  |  Status");
//        scrollBox.addLine("----------------------------------------------------");
//        for (int i = 0; i < k; i++) {
//            Patient* p = patients.findById(mine[i].getPatientId());
//            char line[300]; line[0] = '\0'; char tmp[20];
//            intToStr(mine[i].getId(), tmp);   appendStr(line, tmp); appendStr(line, "  |  ");
//            appendStr(line, p ? p->getName() : "?"); appendStr(line, "  |  ");
//            appendStr(line, mine[i].getTimeSlot()); appendStr(line, "  |  ");
//            appendStr(line, mine[i].getStatus());
//            scrollBox.addLine(line);
//        }
//        delete[] mine;
//    }
//
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    Button backBtn; backBtn.set(font, "< Back", MARGIN, 614, 120, BTN_H);
//    backBtn.draw(window);
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_DOCTOR_MENU; }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawDoctorComplete() {
//    drawBackground(); drawHeader("Mark Appointment Complete");
//    char today[11]; getTodayStr(today);
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 300);
//    scrollBox.clearLines();
//    scrollBox.addLine("Today's Pending — ID  |  Patient  |  Time");
//    scrollBox.addLine("------------------------------------------");
//    Appointment* all = appointments.getAll(); int n = appointments.size(); bool any = false;
//    for (int i = 0; i < n; i++) {
//        if (all[i].getDoctorId() == loggedInId && strCompare(all[i].getDate(), today) && strCompare(all[i].getStatus(), "pending")) {
//            Patient* p = patients.findById(all[i].getPatientId());
//            char line[200]; line[0] = '\0'; char tmp[20];
//            intToStr(all[i].getId(), tmp); appendStr(line, tmp); appendStr(line, "  |  ");
//            appendStr(line, p ? p->getName() : "?"); appendStr(line, "  |  ");
//            appendStr(line, all[i].getTimeSlot());
//            scrollBox.addLine(line); any = true;
//        }
//    }
//    if (!any) scrollBox.addLine("No pending appointments today.");
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    inputA.set(font, "Enter Appointment ID:", MARGIN, 392, 280);
//    if (hasEvent) inputA.handleEvent(currentEvent);
//    inputA.draw(window);
//
//    Button markBtn, backBtn;
//    markBtn.set(font, "Mark Complete", MARGIN, 470, 200, BTN_H, sf::Color(40, 200, 100, 220), sf::Color(20, 160, 80));
//    backBtn.set(font, "< Back", MARGIN + 210, 470, 110, BTN_H);
//    markBtn.draw(window); backBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (inputA.box.getGlobalBounds().contains(mouse)) inputA.active = true;
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_DOCTOR_MENU; }
//        else if (markBtn.isClicked(mouse)) {
//            playClick();
//            int aid = strToInt(inputA.buffer);
//            Appointment* appt = appointments.findById(aid);
//            char tc[11]; getTodayStr(tc);
//            if (!appt || appt->getDoctorId() != loggedInId ||
//                !strCompare(appt->getStatus(), "pending") ||
//                !strCompare(appt->getDate(), tc))
//            {
//                setMessage("Invalid: must be your pending appointment dated today.", SCREEN_DOCTOR_COMPLETE);
//                wasMousePressed = true; return;
//            }
//            char line[300];
//            buildAppointmentLine(line, appt->getId(), appt->getPatientId(),
//                appt->getDoctorId(), appt->getDate(), appt->getTimeSlot(), "completed");
//            FileHandler::updateById("appointments.txt", aid, line);
//            reloadAll();
//            setMessage("Appointment marked as completed.", SCREEN_DOCTOR_MENU);
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//void GUI::drawDoctorNoShow() {
//    drawBackground(); drawHeader("Mark Appointment No-Show");
//    char today[11]; getTodayStr(today);
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 300);
//    scrollBox.clearLines();
//    scrollBox.addLine("Today's Pending — ID  |  Patient  |  Time");
//    scrollBox.addLine("------------------------------------------");
//    Appointment* all = appointments.getAll(); int n = appointments.size(); bool any = false;
//    for (int i = 0; i < n; i++) {
//        if (all[i].getDoctorId() == loggedInId && strCompare(all[i].getDate(), today) && strCompare(all[i].getStatus(), "pending")) {
//            Patient* p = patients.findById(all[i].getPatientId());
//            char line[200]; line[0] = '\0'; char tmp[20];
//            intToStr(all[i].getId(), tmp); appendStr(line, tmp); appendStr(line, "  |  ");
//            appendStr(line, p ? p->getName() : "?"); appendStr(line, "  |  ");
//            appendStr(line, all[i].getTimeSlot());
//            scrollBox.addLine(line); any = true;
//        }
//    }
//    if (!any) scrollBox.addLine("No pending appointments today.");
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    inputA.set(font, "Enter Appointment ID:", MARGIN, 392, 280);
//    if (hasEvent) inputA.handleEvent(currentEvent);
//    inputA.draw(window);
//
//    Button markBtn, backBtn;
//    markBtn.set(font, "Mark No-Show", MARGIN, 470, 200, BTN_H, sf::Color(220, 100, 40, 220), sf::Color(180, 60, 10));
//    backBtn.set(font, "< Back", MARGIN + 210, 470, 110, BTN_H);
//    markBtn.draw(window); backBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (inputA.box.getGlobalBounds().contains(mouse)) inputA.active = true;
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_DOCTOR_MENU; }
//        else if (markBtn.isClicked(mouse)) {
//            playClick();
//            int aid = strToInt(inputA.buffer);
//            Appointment* appt = appointments.findById(aid);
//            char tc[11]; getTodayStr(tc);
//            if (!appt || appt->getDoctorId() != loggedInId ||
//                !strCompare(appt->getStatus(), "pending") ||
//                !strCompare(appt->getDate(), tc))
//            {
//                setMessage("Invalid: must be your pending appointment dated today.", SCREEN_DOCTOR_NOSHOW);
//                wasMousePressed = true; return;
//            }
//            char aline[300];
//            buildAppointmentLine(aline, appt->getId(), appt->getPatientId(),
//                appt->getDoctorId(), appt->getDate(), appt->getTimeSlot(), "no-show");
//            FileHandler::updateById("appointments.txt", aid, aline);
//
//            Bill* bAll = bills.getAll(); int bn = bills.size();
//            for (int i = 0; i < bn; i++) {
//                if (bAll[i].getAppointmentId() == aid) {
//                    char bline[300];
//                    buildBillLine(bline, bAll[i].getId(), bAll[i].getPatientId(),
//                        bAll[i].getAppointmentId(), bAll[i].getAmount(), "cancelled", bAll[i].getDate());
//                    FileHandler::updateById("bills.txt", bAll[i].getId(), bline);
//                    break;
//                }
//            }
//            reloadAll();
//            setMessage("Appointment marked as no-show.", SCREEN_DOCTOR_MENU);
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawDoctorPrescription() {
//    drawBackground(); drawHeader("Write Prescription");
//
//    if (hasEvent) {
//        inputA.handleEvent(currentEvent);
//        inputB.handleEvent(currentEvent);
//        inputC.handleEvent(currentEvent);
//    }
//    inputA.draw(window);
//    inputB.draw(window);
//    inputC.draw(window);
//
//    Button saveBtn, backBtn;
//    saveBtn.set(font, "Save Prescription", MARGIN, 402, 200, BTN_H, sf::Color(40, 200, 100, 220), sf::Color(20, 160, 80));
//    backBtn.set(font, "< Back", MARGIN + 210, 402, 110, BTN_H);
//    saveBtn.draw(window); backBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (inputA.box.getGlobalBounds().contains(mouse)) { inputA.active = true;  inputB.active = false; inputC.active = false; }
//        if (inputB.box.getGlobalBounds().contains(mouse)) { inputA.active = false; inputB.active = true;  inputC.active = false; }
//        if (inputC.box.getGlobalBounds().contains(mouse)) { inputA.active = false; inputB.active = false; inputC.active = true; }
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_DOCTOR_MENU; }
//        else if (saveBtn.isClicked(mouse)) {
//            playClick();
//            int aid = strToInt(inputA.buffer);
//            Appointment* appt = appointments.findById(aid);
//            if (!appt || appt->getDoctorId() != loggedInId || !strCompare(appt->getStatus(), "completed")) {
//                setMessage("Invalid: must be your completed appointment.", SCREEN_DOCTOR_PRESCRIPTION);
//                wasMousePressed = true; return;
//            }
//            Prescription* pAll = prescriptions.getAll(); int pn = prescriptions.size();
//            for (int i = 0; i < pn; i++) {
//                if (pAll[i].getAppointmentId() == aid) {
//                    setMessage("Prescription already written for this appointment.", SCREEN_DOCTOR_MENU);
//                    wasMousePressed = true; return;
//                }
//            }
//            char med[500]; strCopy(med, inputB.buffer);
//            if (strLen(med) > 499) med[499] = '\0';
//            char notes[300]; strCopy(notes, inputC.buffer);
//            if (strLen(notes) > 299) notes[299] = '\0';
//
//            int pid2 = FileHandler::generateId("prescriptions.txt");
//            char today[11]; getTodayStr(today);
//            char line[900];
//            buildPrescriptionLine(line, pid2, aid, appt->getPatientId(), loggedInId, today, med, notes);
//            FileHandler::append("prescriptions.txt", line);
//            reloadAll();
//            setMessage("Prescription saved.", SCREEN_DOCTOR_MENU);
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawDoctorHistory() {
//    drawBackground(); drawHeader("Patient Medical History");
//
//    inputA.draw(window);
//    if (hasEvent) inputA.handleEvent(currentEvent);
//
//    Button viewBtn, backBtn;
//    viewBtn.set(font, "View History", MARGIN, 272, 160, BTN_H);
//    backBtn.set(font, "< Back", MARGIN + 170, 272, 120, BTN_H);
//    viewBtn.draw(window); backBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (inputA.box.getGlobalBounds().contains(mouse)) inputA.active = true;
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_DOCTOR_MENU; }
//        else if (viewBtn.isClicked(mouse)) {
//            playClick();
//            int pid2 = strToInt(inputA.buffer);
//            if (!patients.findById(pid2)) {
//                setMessage("Access denied. Patient not found.", SCREEN_DOCTOR_HISTORY);
//                wasMousePressed = true; return;
//            }
//            Appointment* aAll = appointments.getAll(); int an = appointments.size(); bool hasC = false;
//            for (int i = 0; i < an; i++) {
//                if (aAll[i].getPatientId() == pid2 && aAll[i].getDoctorId() == loggedInId &&
//                    strCompare(aAll[i].getStatus(), "completed"))
//                {
//                    hasC = true; break;
//                }
//            }
//            if (!hasC) {
//                setMessage("Access denied. You can only view records of your own patients.", SCREEN_DOCTOR_HISTORY);
//                wasMousePressed = true; return;
//            }
//            Prescription* pAll = prescriptions.getAll(); int pn = prescriptions.size();
//            int cnt = 0;
//            for (int i = 0; i < pn; i++) if (pAll[i].getPatientId() == pid2 && pAll[i].getDoctorId() == loggedInId) cnt++;
//            Prescription* mine = new Prescription[cnt + 1]; int k = 0;
//            for (int i = 0; i < pn; i++) if (pAll[i].getPatientId() == pid2 && pAll[i].getDoctorId() == loggedInId) mine[k++] = pAll[i];
//            sortPrescriptionsByDate(mine, k, 0);
//
//            scrollBox.set(font, MARGIN, 330, WIN_W - 2 * MARGIN, 290);
//            scrollBox.clearLines();
//            if (k == 0) { scrollBox.addLine("No prescriptions found for this patient."); }
//            else {
//                for (int i = 0; i < k; i++) {
//                    char l1[300]; l1[0] = '\0'; appendStr(l1, "Date: "); appendStr(l1, mine[i].getDate());
//                    scrollBox.addLine(l1);
//                    char l2[600]; l2[0] = '\0'; appendStr(l2, "  Medicines: "); appendStr(l2, mine[i].getMedicines());
//                    scrollBox.addLine(l2);
//                    char l3[400]; l3[0] = '\0'; appendStr(l3, "  Notes: "); appendStr(l3, mine[i].getNotes());
//                    scrollBox.addLine(l3);
//                    scrollBox.addLine("  ----------------------------");
//                }
//            }
//            delete[] mine;
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//
//    if (scrollBox.getLineCount() > 0) {
//        if (hasEvent) scrollBox.handleEvent(currentEvent);
//        scrollBox.draw(window);
//    }
//}
//
//
//void GUI::drawAdminMenu() {
//    drawBackground(); drawHeader("Admin Panel — MediCore");
//
//    const char* items[] = {
//        "1.    Add Doctor",          "2.    Remove Doctor",
//        "3.    View All Patients",   "4.    View All Doctors",
//        "5.    View All Appointments","6.    View Unpaid Bills",
//        "7.    Discharge Patient",   "8.    View Security Log",
//        "9.    Generate Daily Report","10.   Logout"
//    };
//
//    float bx = 40, by = 62, bw = 820, bh = 44, gap = 4;
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    int choice = 0;
//    for (int i = 0; i < 10; i++)
//        if (drawMenuRow(window, font, items[i], bx, by + i * (bh + gap), bw, bh, mouse, pressed && !wasMousePressed))
//            choice = i + 1;
//
//    if (pressed && !wasMousePressed && choice > 0) {
//        wasMousePressed = true; playClick();
//        switch (choice) {
//        case 1:
//            for (int i = 0; i < 5; i++) wizInputs[i].clear();
//            wizInputs[0].set(font, "Doctor Name (max 50 chars):", MARGIN, 158, 500); wizInputs[0].active = true;
//            wizInputs[1].set(font, "Specialization (max 50 chars):", MARGIN, 228, 500); wizInputs[1].active = false;
//            wizInputs[2].set(font, "Contact (11 numeric digits):", MARGIN, 298, 340); wizInputs[2].active = false;
//            wizInputs[3].set(font, "Password (min 6 chars):", MARGIN, 368, 340); wizInputs[3].isPassword = true; wizInputs[3].active = false;
//            wizInputs[4].set(font, "Consultation Fee (PKR, >0):", MARGIN, 438, 340); wizInputs[4].active = false;
//            currentScreen = SCREEN_ADMIN_ADD_DOCTOR; break;
//        case 2:
//            inputA.clear(); inputA.set(font, "Doctor ID to remove:", MARGIN, 200, 280); inputA.active = true;
//            currentScreen = SCREEN_ADMIN_REMOVE_DOCTOR; break;
//        case 3: reloadAll(); currentScreen = SCREEN_ADMIN_VIEW_PATIENTS; break;
//        case 4: reloadAll(); currentScreen = SCREEN_ADMIN_VIEW_DOCTORS;  break;
//        case 5: reloadAll(); currentScreen = SCREEN_ADMIN_VIEW_APPTS;    break;
//        case 6: reloadAll(); currentScreen = SCREEN_ADMIN_UNPAID_BILLS;  break;
//        case 7:
//            inputA.clear(); inputA.set(font, "Patient ID to discharge:", MARGIN, 200, 280); inputA.active = true;
//            currentScreen = SCREEN_ADMIN_DISCHARGE; break;
//        case 8: currentScreen = SCREEN_ADMIN_SECURITY; break;
//        case 9: reloadAll(); currentScreen = SCREEN_ADMIN_REPORT; break;
//        case 10: loggedInId = -1; loggedInRole = ROLE_NONE; currentScreen = SCREEN_LOGIN; break;
//        }
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawAdminAddDoctor() {
//    drawBackground(); drawHeader("Add Doctor");
//
//    if (hasEvent) for (int i = 0; i < 5; i++) wizInputs[i].handleEvent(currentEvent);
//    for (int i = 0; i < 5; i++) wizInputs[i].draw(window);
//
//    Button addBtn, backBtn;
//    addBtn.set(font, "Add Doctor", MARGIN, 516, 160, BTN_H, sf::Color(40, 200, 100, 220), sf::Color(20, 160, 80));
//    backBtn.set(font, "< Back", MARGIN + 170, 516, 120, BTN_H);
//    addBtn.draw(window); backBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        for (int i = 0; i < 5; i++)
//            if (wizInputs[i].box.getGlobalBounds().contains(mouse))
//                for (int j = 0; j < 5; j++) wizInputs[j].active = (i == j);
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_ADMIN_MENU; }
//        else if (addBtn.isClicked(mouse)) {
//            playClick();
//            if (!Validator::validName(wizInputs[0].buffer)) { setMessage("Invalid doctor name (2-50 alpha chars).", SCREEN_ADMIN_ADD_DOCTOR); wasMousePressed = true; return; }
//            if (!Validator::validSpecialization(wizInputs[1].buffer)) { setMessage("Specialization cannot be empty (2-50 chars).", SCREEN_ADMIN_ADD_DOCTOR); wasMousePressed = true; return; }
//            if (!Validator::validContact(wizInputs[2].buffer)) { setMessage("Contact must be exactly 11 numeric digits.", SCREEN_ADMIN_ADD_DOCTOR); wasMousePressed = true; return; }
//            if (!Validator::validPassword(wizInputs[3].buffer)) { setMessage("Password must be at least 6 characters.", SCREEN_ADMIN_ADD_DOCTOR); wasMousePressed = true; return; }
//            float fee = strToFloat(wizInputs[4].buffer);
//            if (!Validator::validPositiveFloat(fee)) { setMessage("Consultation fee must be a positive number.", SCREEN_ADMIN_ADD_DOCTOR); wasMousePressed = true; return; }
//
//            Doctor d;
//            int newId = FileHandler::generateId("doctors.txt");
//            d.setId(newId); d.setName(wizInputs[0].buffer);
//            d.setSpecialization(wizInputs[1].buffer); d.setContact(wizInputs[2].buffer);
//            d.setPassword(wizInputs[3].buffer); d.setFee(fee);
//
//            char line[300]; buildDoctorLine(line, d);
//            FileHandler::append("doctors.txt", line);
//            reloadAll();
//            char msg[100]; msg[0] = '\0';
//            appendStr(msg, "Doctor added successfully. ID: ");
//            char tmp[20]; intToStr(newId, tmp); appendStr(msg, tmp);
//            setMessage(msg, SCREEN_ADMIN_MENU);
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawAdminRemoveDoctor() {
//    drawBackground(); drawHeader("Remove Doctor");
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 330);
//    scrollBox.clearLines();
//    scrollBox.addLine("ID  |  Name  |  Specialization  |  Fee (PKR)");
//    scrollBox.addLine("----------------------------------------------");
//    Doctor* all = doctors.getAll();
//    for (int i = 0; i < doctors.size(); i++) {
//        char line[300]; line[0] = '\0'; char tmp[20];
//        intToStr(all[i].getId(), tmp);              appendStr(line, tmp); appendStr(line, "  |  ");
//        appendStr(line, all[i].getName());          appendStr(line, "  |  ");
//        appendStr(line, all[i].getSpecialization()); appendStr(line, "  |  PKR ");
//        floatToStr(all[i].getFee(), tmp);            appendStr(line, tmp);
//        scrollBox.addLine(line);
//    }
//    if (doctors.size() == 0) scrollBox.addLine("No doctors in system.");
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    inputA.set(font, "Enter Doctor ID to remove:", MARGIN, 420, 280);
//    if (hasEvent) inputA.handleEvent(currentEvent);
//    inputA.draw(window);
//
//    Button removeBtn, backBtn;
//    removeBtn.set(font, "Remove Doctor", MARGIN, 498, 200, BTN_H, sf::Color(220, 60, 60, 220), sf::Color(200, 20, 20));
//    backBtn.set(font, "< Back", MARGIN + 210, 498, 110, BTN_H);
//    removeBtn.draw(window); backBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (inputA.box.getGlobalBounds().contains(mouse)) inputA.active = true;
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_ADMIN_MENU; }
//        else if (removeBtn.isClicked(mouse)) {
//            playClick();
//            int did = strToInt(inputA.buffer);
//            Doctor* d = doctors.findById(did);
//            if (!d) { setMessage("Doctor not found.", SCREEN_ADMIN_REMOVE_DOCTOR); wasMousePressed = true; return; }
//            Appointment* aAll = appointments.getAll(); int an = appointments.size();
//            for (int i = 0; i < an; i++) {
//                if (aAll[i].getDoctorId() == did && strCompare(aAll[i].getStatus(), "pending")) {
//                    setMessage("Cannot remove doctor with pending appointments. Cancel or reassign them first.", SCREEN_ADMIN_REMOVE_DOCTOR);
//                    wasMousePressed = true; return;
//                }
//            }
//            FileHandler::deleteById("doctors.txt", did);
//            reloadAll(); setMessage("Doctor removed.", SCREEN_ADMIN_MENU);
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawAdminViewPatients() {
//    drawBackground(); drawHeader("All Patients");
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 550);
//    scrollBox.clearLines();
//    scrollBox.addLine("ID  |  Name  |  Age  |  G  |  Contact  |  Balance (PKR)  |  Unpaid Bills");
//    scrollBox.addLine("-------------------------------------------------------------------------");
//
//    Patient* all = patients.getAll();
//    for (int i = 0; i < patients.size(); i++) {
//        char line[400]; line[0] = '\0'; char tmp[30];
//        intToStr(all[i].getId(), tmp);        appendStr(line, tmp); appendStr(line, "  |  ");
//        appendStr(line, all[i].getName());    appendStr(line, "  |  ");
//        intToStr(all[i].getAge(), tmp);       appendStr(line, tmp); appendStr(line, "  |  ");
//        char g[2] = { (char)all[i].getGender(),'\0' }; appendStr(line, g); appendStr(line, "  |  ");
//        appendStr(line, all[i].getContact()); appendStr(line, "  |  PKR ");
//        floatToStr(all[i].getBalance(), tmp); appendStr(line, tmp); appendStr(line, "  |  ");
//        int unpaid = 0;
//        Bill* bAll = bills.getAll();
//        for (int j = 0; j < bills.size(); j++)
//            if (bAll[j].getPatientId() == all[i].getId() && strCompare(bAll[j].getStatus(), "unpaid")) unpaid++;
//        intToStr(unpaid, tmp); appendStr(line, tmp);
//        scrollBox.addLine(line);
//    }
//    if (patients.size() == 0) scrollBox.addLine("No patients in system.");
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    Button backBtn; backBtn.set(font, "< Back", MARGIN, 630, 120, BTN_H);
//    backBtn.draw(window);
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) { if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_ADMIN_MENU; } wasMousePressed = true; }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawAdminViewDoctors() {
//    drawBackground(); drawHeader("All Doctors");
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 550);
//    scrollBox.clearLines();
//    scrollBox.addLine("ID  |  Name  |  Specialization  |  Contact  |  Fee (PKR)");
//    scrollBox.addLine("----------------------------------------------------------");
//    Doctor* all = doctors.getAll();
//    for (int i = 0; i < doctors.size(); i++) {
//        char line[400]; line[0] = '\0'; char tmp[30];
//        intToStr(all[i].getId(), tmp);              appendStr(line, tmp); appendStr(line, "  |  ");
//        appendStr(line, all[i].getName());          appendStr(line, "  |  ");
//        appendStr(line, all[i].getSpecialization()); appendStr(line, "  |  ");
//        appendStr(line, all[i].getContact());        appendStr(line, "  |  PKR ");
//        floatToStr(all[i].getFee(), tmp);            appendStr(line, tmp);
//        scrollBox.addLine(line);
//    }
//    if (doctors.size() == 0) scrollBox.addLine("No doctors in system.");
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    Button backBtn; backBtn.set(font, "< Back", MARGIN, 630, 120, BTN_H);
//    backBtn.draw(window);
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) { if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_ADMIN_MENU; } wasMousePressed = true; }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawAdminViewAppts() {
//    drawBackground(); drawHeader("All Appointments (Date Descending)");
//
//    Appointment* all = appointments.getAll(); int n = appointments.size();
//    Appointment* sorted = new Appointment[n + 1];
//    for (int i = 0; i < n; i++) sorted[i] = all[i];
//    sortAppointmentsByDate(sorted, n, 0);
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 550);
//    scrollBox.clearLines();
//    scrollBox.addLine("ID  |  Patient  |  Doctor  |  Date  |  Time  |  Status");
//    scrollBox.addLine("---------------------------------------------------------");
//    for (int i = 0; i < n; i++) {
//        char line[400]; line[0] = '\0'; char tmp[20];
//        intToStr(sorted[i].getId(), tmp); appendStr(line, tmp); appendStr(line, "  |  ");
//        Patient* p = patients.findById(sorted[i].getPatientId());
//        appendStr(line, p ? p->getName() : "?"); appendStr(line, "  |  ");
//        Doctor* d = doctors.findById(sorted[i].getDoctorId());
//        appendStr(line, d ? d->getName() : "?"); appendStr(line, "  |  ");
//        appendStr(line, sorted[i].getDate()); appendStr(line, "  |  ");
//        appendStr(line, sorted[i].getTimeSlot()); appendStr(line, "  |  ");
//        appendStr(line, sorted[i].getStatus());
//        scrollBox.addLine(line);
//    }
//    if (n == 0) scrollBox.addLine("No appointments in system.");
//    delete[] sorted;
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    Button backBtn; backBtn.set(font, "< Back", MARGIN, 630, 120, BTN_H);
//    backBtn.draw(window);
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) { if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_ADMIN_MENU; } wasMousePressed = true; }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawAdminUnpaidBills() {
//    drawBackground(); drawHeader("Unpaid Bills (All Patients)");
//    char today[11]; getTodayStr(today);
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 550);
//    scrollBox.clearLines();
//    scrollBox.addLine("Bill ID  |  Patient Name  |  Amount (PKR)  |  Date");
//    scrollBox.addLine("------------------------------------------------------");
//    Bill* all = bills.getAll(); bool found = false;
//    for (int i = 0; i < bills.size(); i++) {
//        if (!strCompare(all[i].getStatus(), "unpaid")) continue;
//        found = true;
//        char line[400]; line[0] = '\0'; char tmp[30];
//        intToStr(all[i].getId(), tmp); appendStr(line, tmp); appendStr(line, "  |  ");
//        Patient* p = patients.findById(all[i].getPatientId());
//        appendStr(line, p ? p->getName() : "?"); appendStr(line, "  |  PKR ");
//        floatToStr(all[i].getAmount(), tmp); appendStr(line, tmp); appendStr(line, "  |  ");
//        appendStr(line, all[i].getDate());
//        int daysOld = daysBetween(all[i].getDate(), today);
//        if (daysOld > 7) appendStr(line, "  [OVERDUE]");
//        scrollBox.addLine(line);
//    }
//    if (!found) scrollBox.addLine("No unpaid bills.");
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    Button backBtn; backBtn.set(font, "< Back", MARGIN, 630, 120, BTN_H);
//    backBtn.draw(window);
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) { if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_ADMIN_MENU; } wasMousePressed = true; }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawAdminDischarge() {
//    drawBackground(); drawHeader("Discharge Patient");
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 320);
//    scrollBox.clearLines();
//    scrollBox.addLine("ID  |  Name  |  Balance (PKR)");
//    scrollBox.addLine("--------------------------------");
//    Patient* all = patients.getAll();
//    for (int i = 0; i < patients.size(); i++) {
//        char line[200]; line[0] = '\0'; char tmp[20];
//        intToStr(all[i].getId(), tmp);        appendStr(line, tmp); appendStr(line, "  |  ");
//        appendStr(line, all[i].getName());    appendStr(line, "  |  PKR ");
//        floatToStr(all[i].getBalance(), tmp); appendStr(line, tmp);
//        scrollBox.addLine(line);
//    }
//    if (patients.size() == 0) scrollBox.addLine("No patients in system.");
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    inputA.set(font, "Enter Patient ID to discharge:", MARGIN, 412, 300);
//    if (hasEvent) inputA.handleEvent(currentEvent);
//    inputA.draw(window);
//
//    Button disBtn, backBtn;
//    disBtn.set(font, "Discharge Patient", MARGIN, 490, 220, BTN_H, sf::Color(220, 100, 40, 220), sf::Color(180, 60, 10));
//    backBtn.set(font, "< Back", MARGIN + 230, 490, 110, BTN_H);
//    disBtn.draw(window); backBtn.draw(window);
//
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) {
//        if (inputA.box.getGlobalBounds().contains(mouse)) inputA.active = true;
//        if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_ADMIN_MENU; }
//        else if (disBtn.isClicked(mouse)) {
//            playClick();
//            int pid2 = strToInt(inputA.buffer);
//            Patient* p = patients.findById(pid2);
//            if (!p) { setMessage("Patient not found.", SCREEN_ADMIN_DISCHARGE); wasMousePressed = true; return; }
//
//            Bill* bAll = bills.getAll(); int bn = bills.size();
//            for (int i = 0; i < bn; i++) {
//                if (bAll[i].getPatientId() == pid2 && strCompare(bAll[i].getStatus(), "unpaid")) {
//                    setMessage("Cannot discharge patient with unpaid bills.", SCREEN_ADMIN_DISCHARGE);
//                    wasMousePressed = true; return;
//                }
//            }
//            Appointment* aAll = appointments.getAll(); int an = appointments.size();
//            for (int i = 0; i < an; i++) {
//                if (aAll[i].getPatientId() == pid2 && strCompare(aAll[i].getStatus(), "pending")) {
//                    setMessage("Cannot discharge patient with pending appointments.", SCREEN_ADMIN_DISCHARGE);
//                    wasMousePressed = true; return;
//                }
//            }
//
//            char patLine[300]; buildPatientLine(patLine, *p);
//            FileHandler::append("discharged.txt", patLine);
//            for (int i = 0; i < an; i++) {
//                if (aAll[i].getPatientId() == pid2) {
//                    char aline[300];
//                    buildAppointmentLine(aline, aAll[i].getId(), aAll[i].getPatientId(),
//                        aAll[i].getDoctorId(), aAll[i].getDate(), aAll[i].getTimeSlot(), aAll[i].getStatus());
//                    FileHandler::append("discharged.txt", aline);
//                }
//            }
//            for (int i = 0; i < bn; i++) {
//                if (bAll[i].getPatientId() == pid2) {
//                    char bline[300];
//                    buildBillLine(bline, bAll[i].getId(), bAll[i].getPatientId(),
//                        bAll[i].getAppointmentId(), bAll[i].getAmount(), bAll[i].getStatus(), bAll[i].getDate());
//                    FileHandler::append("discharged.txt", bline);
//                }
//            }
//            Prescription* pAll = prescriptions.getAll(); int pn = prescriptions.size();
//            for (int i = 0; i < pn; i++) {
//                if (pAll[i].getPatientId() == pid2) {
//                    char prline[900];
//                    buildPrescriptionLine(prline, pAll[i].getId(), pAll[i].getAppointmentId(),
//                        pAll[i].getPatientId(), pAll[i].getDoctorId(), pAll[i].getDate(),
//                        pAll[i].getMedicines(), pAll[i].getNotes());
//                    FileHandler::append("discharged.txt", prline);
//                }
//            }
//            FileHandler::deleteById("patients.txt", pid2);
//            for (int i = 0; i < an; i++) if (aAll[i].getPatientId() == pid2) FileHandler::deleteById("appointments.txt", aAll[i].getId());
//            for (int i = 0; i < bn; i++) if (bAll[i].getPatientId() == pid2) FileHandler::deleteById("bills.txt", bAll[i].getId());
//            for (int i = 0; i < pn; i++) if (pAll[i].getPatientId() == pid2) FileHandler::deleteById("prescriptions.txt", pAll[i].getId());
//
//            reloadAll();
//            setMessage("Patient discharged and archived successfully.", SCREEN_ADMIN_MENU);
//        }
//        wasMousePressed = true;
//    }
//    else if (!pressed) wasMousePressed = false;
//}
//
//
//void GUI::drawAdminSecurity() {
//    drawBackground(); drawHeader("Security Log");
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 550);
//    scrollBox.clearLines();
//
//    ifstream fin("security_log.txt");
//    if (!fin) { scrollBox.addLine("security_log.txt not found."); }
//    else {
//        char line[300];
//        while (fin.getline(line, 300)) if (line[0] != '\0') scrollBox.addLine(line);
//        fin.close();
//    }
//    if (scrollBox.getLineCount() == 0) scrollBox.addLine("No security events logged.");
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    Button backBtn; backBtn.set(font, "< Back", MARGIN, 630, 120, BTN_H);
//    backBtn.draw(window);
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) { if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_ADMIN_MENU; } wasMousePressed = true; }
//    else if (!pressed) wasMousePressed = false;
//}
//
//void GUI::drawAdminReport() {
//    drawBackground(); drawHeader("Daily Report");
//    char today[11]; getTodayStr(today);
//
//    reloadAll();
//    Appointment* aAll = appointments.getAll(); int an = appointments.size();
//    int totalToday = 0, pendingToday = 0, completedToday = 0, noshowToday = 0, cancelledToday = 0;
//    for (int i = 0; i < an; i++) {
//        if (!strCompare(aAll[i].getDate(), today)) continue;
//        totalToday++;
//        if (strCompare(aAll[i].getStatus(), "pending"))   pendingToday++;
//        else if (strCompare(aAll[i].getStatus(), "completed")) completedToday++;
//        else if (strCompare(aAll[i].getStatus(), "no-show"))   noshowToday++;
//        else if (strCompare(aAll[i].getStatus(), "cancelled")) cancelledToday++;
//    }
//
//    Bill* bAll = bills.getAll(); int bn = bills.size();
//    float revenueToday = 0.f;
//    for (int i = 0; i < bn; i++)
//        if (strCompare(bAll[i].getStatus(), "paid") && strCompare(bAll[i].getDate(), today))
//            revenueToday += bAll[i].getAmount();
//
//    int   upPid[100]; float upAmt[100]; int upCnt = 0;
//    for (int i = 0; i < bn; i++) {
//        if (!strCompare(bAll[i].getStatus(), "unpaid")) continue;
//        bool found2 = false;
//        for (int j = 0; j < upCnt; j++) {
//            if (upPid[j] == bAll[i].getPatientId()) { upAmt[j] += bAll[i].getAmount(); found2 = true; break; }
//        }
//        if (!found2 && upCnt < 100) { upPid[upCnt] = bAll[i].getPatientId(); upAmt[upCnt] = bAll[i].getAmount(); upCnt++; }
//    }
//
//    Doctor* dAll = doctors.getAll(); int dn = doctors.size();
//    int dComp[100] = {}, dPend[100] = {}, dNosh[100] = {};
//    for (int i = 0; i < an; i++) {
//        if (!strCompare(aAll[i].getDate(), today)) continue;
//        for (int j = 0; j < dn; j++) {
//            if (dAll[j].getId() == aAll[i].getDoctorId()) {
//                if (strCompare(aAll[i].getStatus(), "completed")) dComp[j]++;
//                else if (strCompare(aAll[i].getStatus(), "pending"))   dPend[j]++;
//                else if (strCompare(aAll[i].getStatus(), "no-show"))   dNosh[j]++;
//                break;
//            }
//        }
//    }
//
//    scrollBox.set(font, MARGIN, 68, WIN_W - 2 * MARGIN, 540);
//    scrollBox.clearLines();
//    char tmp[60];
//
//    char dateLine[60]; dateLine[0] = '\0';
//    appendStr(dateLine, "Report Date: "); appendStr(dateLine, today);
//    scrollBox.addLine(dateLine);
//    scrollBox.addLine("=======================================================");
//
//    {
//        char line[300]; line[0] = '\0';
//        appendStr(line, "Total appointments today: ");
//        intToStr(totalToday, tmp); appendStr(line, tmp);
//        appendStr(line, "  (Pending: "); intToStr(pendingToday, tmp);   appendStr(line, tmp);
//        appendStr(line, "  Completed: "); intToStr(completedToday, tmp); appendStr(line, tmp);
//        appendStr(line, "  No-show: ");   intToStr(noshowToday, tmp);    appendStr(line, tmp);
//        appendStr(line, "  Cancelled: "); intToStr(cancelledToday, tmp); appendStr(line, tmp);
//        appendStr(line, ")");
//        scrollBox.addLine(line);
//    }
//    {
//        char line[120]; line[0] = '\0';
//        appendStr(line, "Revenue collected today (paid bills): PKR ");
//        floatToStr(revenueToday, tmp); appendStr(line, tmp);
//        scrollBox.addLine(line);
//    }
//
//    scrollBox.addLine("-------------------------------------------------------");
//    scrollBox.addLine("Patients with outstanding unpaid bills:");
//    if (upCnt == 0) { scrollBox.addLine("  None"); }
//    else {
//        for (int i = 0; i < upCnt; i++) {
//            Patient* pt = patients.findById(upPid[i]);
//            char line[200]; line[0] = '\0';
//            appendStr(line, "  "); appendStr(line, pt ? pt->getName() : "?");
//            appendStr(line, "  |  PKR "); floatToStr(upAmt[i], tmp); appendStr(line, tmp);
//            scrollBox.addLine(line);
//        }
//    }
//
//    scrollBox.addLine("-------------------------------------------------------");
//    scrollBox.addLine("Doctor-wise summary for today:");
//    bool anyDoc = false;
//    for (int j = 0; j < dn; j++) {
//        if (dComp[j] + dPend[j] + dNosh[j] == 0) continue;
//        anyDoc = true;
//        char line[200]; line[0] = '\0';
//        appendStr(line, "  "); appendStr(line, dAll[j].getName());
//        appendStr(line, "  |  Completed: "); intToStr(dComp[j], tmp); appendStr(line, tmp);
//        appendStr(line, "  Pending: ");      intToStr(dPend[j], tmp); appendStr(line, tmp);
//        appendStr(line, "  No-show: ");      intToStr(dNosh[j], tmp); appendStr(line, tmp);
//        scrollBox.addLine(line);
//    }
//    if (!anyDoc) scrollBox.addLine("  No doctor activity today.");
//    scrollBox.addLine("=======================================================");
//    scrollBox.addLine("(Live data — no separate report file created)");
//
//    if (hasEvent) scrollBox.handleEvent(currentEvent);
//    scrollBox.draw(window);
//
//    Button backBtn; backBtn.set(font, "< Back to Admin Menu", MARGIN, 622, 220, BTN_H);
//    backBtn.draw(window);
//    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
//    bool pressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);
//    if (pressed && !wasMousePressed) { if (backBtn.isClicked(mouse)) { playClick(); currentScreen = SCREEN_ADMIN_MENU; } wasMousePressed = true; }
//    else if (!pressed) wasMousePressed = false;
//}