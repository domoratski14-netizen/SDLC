// CsvStorage.cpp — формат файла: одна строка на карточку, поля через «;».
// Заключения специалистов хранятся в одном поле как последовательность цифр
// категорий в порядке MedicalBoard::specialists() (0 — нет заключения).
#include "CsvStorage.h"
#include "MedicalBoard.h"

#include <windows.h>

#include <fstream>
#include <sstream>

namespace {

std::string toUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &s[0], n, nullptr, nullptr);
    return s;
}

std::wstring fromUtf8(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}

// Символ «;» внутри значения заменяется на «,», перевод строки — на пробел.
std::wstring clean(std::wstring v) {
    for (auto& c : v) {
        if (c == L';') c = L',';
        if (c == L'\n' || c == L'\r') c = L' ';
    }
    return v;
}

std::vector<std::wstring> split(const std::wstring& line) {
    std::vector<std::wstring> parts;
    std::wstring cur;
    for (wchar_t c : line) {
        if (c == L';') { parts.push_back(cur); cur.clear(); }
        else cur += c;
    }
    parts.push_back(cur);
    return parts;
}

const int kFieldCount = 14;

}  // namespace

bool CsvStorage::load(std::vector<Conscript>& out) const {
    std::ifstream in(path_.c_str(), std::ios::binary);
    if (!in) return false;
    std::string line;
    bool header = true;
    out.clear();
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (header) { header = false; continue; }     // строка заголовков
        if (line.empty()) continue;
        auto f = split(fromUtf8(line));
        if ((int)f.size() != kFieldCount) return false;
        Conscript c;
        c.id = std::stoi(f[0]);
        c.lastName = f[1]; c.firstName = f[2]; c.middleName = f[3];
        c.birthDate = f[4]; c.address = f[5]; c.phone = f[6];
        c.status = static_cast<AccountStatus>(std::stoi(f[7]));
        c.category = static_cast<FitnessCategory>(std::stoi(f[8]));
        c.vvkDate = f[9];
        c.results = MedicalBoard::emptyResults();
        const std::wstring& r = f[10];
        for (size_t i = 0; i < r.size() && i < c.results.size(); ++i) {
            c.results[i].category = static_cast<FitnessCategory>(r[i] - L'0');
        }
        c.notes = f[11];
        c.service = f[12];
        out.push_back(c);
    }
    return true;
}

bool CsvStorage::save(const std::vector<Conscript>& items) const {
    std::ofstream o(path_.c_str(), std::ios::binary | std::ios::trunc);
    if (!o) return false;
    o << "\xEF\xBB\xBF";  // BOM: файл корректно открывается в Excel
    o << toUtf8(L"id;Фамилия;Имя;Отчество;Дата рождения;Адрес;Телефон;Статус;"
                L"Категория;Дата ВВК;Заключения;Примечание;Направление службы;v1") << "\r\n";
    for (const auto& c : items) {
        std::wstring res;
        for (const auto& r : c.results) res += static_cast<wchar_t>(L'0' + static_cast<int>(r.category));
        std::wstringstream ss;
        ss << c.id << L';' << clean(c.lastName) << L';' << clean(c.firstName) << L';'
           << clean(c.middleName) << L';' << clean(c.birthDate) << L';' << clean(c.address) << L';'
           << clean(c.phone) << L';' << static_cast<int>(c.status) << L';'
           << static_cast<int>(c.category) << L';' << clean(c.vvkDate) << L';' << res << L';'
           << clean(c.notes) << L';' << clean(c.service) << L";v1";
        o << toUtf8(ss.str()) << "\r\n";
    }
    return static_cast<bool>(o);
}

std::vector<Conscript> CsvStorage::demoData() {
    struct Row { const wchar_t *l, *f, *m, *b, *a, *p; AccountStatus s; const char* res; const wchar_t* d; };
    const Row rows[] = {
        {L"Иванов", L"Сергей", L"Петрович", L"14.03.2007", L"г. Минск, ул. Гикало, 9-14", L"+375291112233",
         AccountStatus::Assessed, "1111111", L"12.11.2026"},
        {L"Ковалёв", L"Дмитрий", L"Андреевич", L"02.07.2006", L"г. Минск, пр-т Независимости, 120-5", L"+375297654321",
         AccountStatus::Assessed, "1121112", L"12.11.2026"},
        {L"Петров", L"Алексей", L"Игоревич", L"21.01.2008", L"г. Минск, ул. Сурганова, 37-81", L"+375331234567",
         AccountStatus::Examination, "1210000", L""},
        {L"Сидоренко", L"Максим", L"Олегович", L"30.09.2007", L"г. Минск, ул. Кальварийская, 25-3", L"+375445556677",
         AccountStatus::SentToVvk, "0000000", L""},
        {L"Новик", L"Артём", L"Васильевич", L"11.05.2005", L"г. Минск, ул. Притыцкого, 62-40", L"+375256667788",
         AccountStatus::Assessed, "1131111", L"15.11.2026"},
        {L"Жуков", L"Павел", L"Николаевич", L"08.12.2007", L"г. Минск, ул. Якуба Коласа, 15-2", L"+375298889900",
         AccountStatus::Registered, "0000000", L""},
        {L"Лукашевич", L"Егор", L"Михайлович", L"19.04.2006", L"г. Минск, ул. Казинца, 4-77", L"+375293332211",
         AccountStatus::Assessed, "1411111", L"20.11.2026"},
        {L"Шевчук", L"Никита", L"Александрович", L"27.02.1998", L"г. Минск, ул. Брестская, 70-12", L"+375447778899",
         AccountStatus::Removed, "0000000", L""},
    };
    std::vector<Conscript> v;
    int id = 1;
    for (const auto& r : rows) {
        Conscript c;
        c.id = id++;
        c.lastName = r.l; c.firstName = r.f; c.middleName = r.m;
        c.birthDate = r.b; c.address = r.a; c.phone = r.p;
        c.status = r.s; c.vvkDate = r.d;
        c.results = MedicalBoard::emptyResults();
        for (size_t i = 0; i < c.results.size(); ++i) {
            c.results[i].category = static_cast<FitnessCategory>(r.res[i] - '0');
        }
        c.category = MedicalBoard::finalCategory(c.results);
        if (c.status == AccountStatus::Removed) c.notes = L"Достиг предельного возраста";
        if (c.id == 1) {
            c.status = AccountStatus::Assigned;
            c.service = L"Пограничная служба";
        }
        v.push_back(c);
    }
    return v;
}
