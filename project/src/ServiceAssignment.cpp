// ServiceAssignment.cpp — правила подбора направлений службы.
//
// Правила (согласованы с Заказчиком, см. SRS, REQ-FUNC-010):
//  - категория А: доступны все направления, включая спецназ и ВДВ;
//  - категория Б: войска Министерства обороны, внутренние войска МВД, войска
//    ПВО; пограничная служба — только при заключении офтальмолога «А»;
//  - категории В, Г, Д: распределение не выполняется (запас, отсрочка,
//    освобождение).
#include "ServiceAssignment.h"
#include "MedicalBoard.h"

namespace {
FitnessCategory resultOf(const Conscript& c, const std::wstring& specialist) {
    for (const auto& r : c.results) {
        if (r.specialist == specialist) return r.category;
    }
    return FitnessCategory::None;
}
}  // namespace

const std::vector<std::wstring>& ServiceAssignment::allServices() {
    static const std::vector<std::wstring> list = {
        L"Силы специальных операций (спецназ)",
        L"Воздушно-десантные войска (ВДВ)",
        L"Пограничная служба",
        L"Внутренние войска МВД",
        L"Сухопутные войска (Министерство обороны)",
        L"Войска ПВО и ВВС (Министерство обороны)",
    };
    return list;
}

std::vector<ServiceOption> ServiceAssignment::recommend(const Conscript& c) {
    const auto& s = allServices();
    std::vector<ServiceOption> out;
    if (c.category == FitnessCategory::A) {
        out.push_back({s[0], L"категория А, все специалисты — «А»"});
        out.push_back({s[1], L"категория А, все специалисты — «А»"});
        out.push_back({s[2], L"категория А"});
        out.push_back({s[3], L"категория А"});
        out.push_back({s[4], L"категория А"});
        out.push_back({s[5], L"категория А"});
    } else if (c.category == FitnessCategory::B) {
        if (resultOf(c, L"Офтальмолог") == FitnessCategory::A) {
            out.push_back({s[2], L"категория Б, зрение без ограничений"});
        }
        out.push_back({s[3], L"категория Б"});
        out.push_back({s[4], L"категория Б"});
        out.push_back({s[5], L"категория Б"});
    }
    return out;
}

std::wstring ServiceAssignment::decisionText(FitnessCategory c) {
    switch (c) {
        case FitnessCategory::V: return L"В мирное время не призывается, зачисляется в запас";
        case FitnessCategory::G: return L"Отсрочка по состоянию здоровья, повторная ВВК через 6–12 месяцев";
        case FitnessCategory::D: return L"Освобождается от воинской обязанности, снимается с учёта";
        case FitnessCategory::None: return L"ВВК не завершена";
        default: return L"Подлежит распределению";
    }
}

bool ServiceAssignment::canAssign(const Conscript& c) {
    return c.status == AccountStatus::Assessed &&
           (c.category == FitnessCategory::A || c.category == FitnessCategory::B);
}
