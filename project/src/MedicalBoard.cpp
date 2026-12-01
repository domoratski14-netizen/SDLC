// MedicalBoard.cpp — реализация правил ВВК.
#include "MedicalBoard.h"

const std::vector<std::wstring>& MedicalBoard::specialists() {
    static const std::vector<std::wstring> list = {
        L"Терапевт", L"Хирург", L"Невролог", L"Психиатр",
        L"Офтальмолог", L"Оториноларинголог", L"Стоматолог"
    };
    return list;
}

bool MedicalBoard::isComplete(const std::vector<SpecialistResult>& results) {
    if (results.size() < specialists().size()) return false;
    for (const auto& r : results) {
        if (r.category == FitnessCategory::None) return false;
    }
    return true;
}

FitnessCategory MedicalBoard::finalCategory(const std::vector<SpecialistResult>& results) {
    if (!isComplete(results)) return FitnessCategory::None;
    FitnessCategory worst = FitnessCategory::A;
    for (const auto& r : results) {
        if (static_cast<int>(r.category) > static_cast<int>(worst)) worst = r.category;
    }
    return worst;
}

std::wstring MedicalBoard::categoryLetter(FitnessCategory c) {
    switch (c) {
        case FitnessCategory::A: return L"А";
        case FitnessCategory::B: return L"Б";
        case FitnessCategory::V: return L"В";
        case FitnessCategory::G: return L"Г";
        case FitnessCategory::D: return L"Д";
        default: return L"—";
    }
}

std::wstring MedicalBoard::categoryName(FitnessCategory c) {
    switch (c) {
        case FitnessCategory::A: return L"А — годен к военной службе";
        case FitnessCategory::B: return L"Б — годен с незначительными ограничениями";
        case FitnessCategory::V: return L"В — ограниченно годен";
        case FitnessCategory::G: return L"Г — временно не годен";
        case FitnessCategory::D: return L"Д — не годен к военной службе";
        default: return L"не определена";
    }
}

std::vector<SpecialistResult> MedicalBoard::emptyResults() {
    std::vector<SpecialistResult> v;
    for (const auto& s : specialists()) v.push_back({s, FitnessCategory::None});
    return v;
}
