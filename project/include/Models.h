// Models.h — предметная модель приложения «Военкомат: учёт личного состава и ВВК».
#pragma once

#include <string>
#include <vector>

// Состояние учётной записи военнообязанного (жизненный цикл записи).
enum class AccountStatus {
    Registered = 0,   // Состоит на учёте
    SentToVvk  = 1,   // Направлен на ВВК
    Examination = 2,  // Проходит ВВК (обследованы не все специалисты)
    Assessed   = 3,   // Категория годности определена
    Removed    = 4,   // Снят с учёта
    Assigned   = 5    // Распределён (определено направление службы)
};

// Категория годности к военной службе.
enum class FitnessCategory {
    None = 0,  // Не определена
    A = 1,     // Годен к военной службе
    B = 2,     // Годен с незначительными ограничениями
    V = 3,     // Ограниченно годен
    G = 4,     // Временно не годен
    D = 5      // Не годен
};

// Заключение одного врача-специалиста ВВК.
struct SpecialistResult {
    std::wstring specialist;                       // Название специальности врача
    FitnessCategory category = FitnessCategory::None;
};

// Учётная карточка военнообязанного (призывника).
class Conscript {
public:
    int id = 0;
    std::wstring lastName;
    std::wstring firstName;
    std::wstring middleName;
    std::wstring birthDate;    // ДД.ММ.ГГГГ
    std::wstring address;
    std::wstring phone;
    std::wstring notes;
    AccountStatus status = AccountStatus::Registered;
    FitnessCategory category = FitnessCategory::None;
    std::wstring vvkDate;      // Дата заключения ВВК, ДД.ММ.ГГГГ
    std::wstring service;      // Назначенное направление службы
    std::vector<SpecialistResult> results;

    std::wstring fullName() const;
    int age(int day, int month, int year) const;   // Возраст на заданную дату
};

// Проверка вводимых данных.
class Validator {
public:
    static bool isValidDate(const std::wstring& text, int& d, int& m, int& y);
    static bool isValidName(const std::wstring& text);
    static std::wstring trim(const std::wstring& text);
};

std::wstring statusName(AccountStatus s);
std::wstring todayString();
void today(int& d, int& m, int& y);
