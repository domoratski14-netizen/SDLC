// Models.cpp — реализация предметной модели и проверки данных.
#include "Models.h"

#include <cwctype>
#include <ctime>
#include <cstdio>

std::wstring Conscript::fullName() const {
    std::wstring s = lastName + L" " + firstName;
    if (!middleName.empty()) s += L" " + middleName;
    return s;
}

int Conscript::age(int day, int month, int year) const {
    int d, m, y;
    if (!Validator::isValidDate(birthDate, d, m, y)) return -1;
    int a = year - y;
    if (month < m || (month == m && day < d)) --a;
    return a;
}

std::wstring Validator::trim(const std::wstring& text) {
    size_t b = 0, e = text.size();
    while (b < e && iswspace(text[b])) ++b;
    while (e > b && iswspace(text[e - 1])) --e;
    return text.substr(b, e - b);
}

bool Validator::isValidName(const std::wstring& text) {
    std::wstring t = trim(text);
    if (t.size() < 2 || t.size() > 40) return false;
    for (wchar_t c : t) {
        if (!(iswalpha(c) || c == L'-' || c == L' ')) return false;
    }
    return true;
}

bool Validator::isValidDate(const std::wstring& text, int& d, int& m, int& y) {
    std::wstring t = trim(text);
    if (t.size() != 10 || t[2] != L'.' || t[5] != L'.') return false;
    for (size_t i = 0; i < t.size(); ++i) {
        if (i == 2 || i == 5) continue;
        if (!iswdigit(t[i])) return false;
    }
    d = std::stoi(t.substr(0, 2));
    m = std::stoi(t.substr(3, 2));
    y = std::stoi(t.substr(6, 4));
    if (y < 1900 || y > 2100 || m < 1 || m > 12 || d < 1) return false;
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = days[m - 1];
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (m == 2 && leap) maxDay = 29;
    return d <= maxDay;
}

std::wstring statusName(AccountStatus s) {
    switch (s) {
        case AccountStatus::Registered:  return L"Состоит на учёте";
        case AccountStatus::SentToVvk:   return L"Направлен на ВВК";
        case AccountStatus::Examination: return L"Проходит ВВК";
        case AccountStatus::Assessed:    return L"Категория определена";
        case AccountStatus::Removed:     return L"Снят с учёта";
        case AccountStatus::Assigned:    return L"Распределён";
    }
    return L"";
}

void today(int& d, int& m, int& y) {
    std::time_t t = std::time(nullptr);
    std::tm* lt = std::localtime(&t);
    d = lt->tm_mday;
    m = lt->tm_mon + 1;
    y = lt->tm_year + 1900;
}

std::wstring todayString() {
    int d, m, y;
    today(d, m, y);
    wchar_t buf[16];
    std::swprintf(buf, 16, L"%02d.%02d.%04d", d, m, y);
    return buf;
}
