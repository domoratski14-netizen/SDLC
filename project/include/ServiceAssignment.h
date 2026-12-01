// ServiceAssignment.h — подбор направлений службы по результатам ВВК.
#pragma once

#include "Models.h"

// Вариант направления службы, предлагаемый по итогам ВВК.
struct ServiceOption {
    std::wstring name;         // Наименование (например, «Пограничная служба»)
    std::wstring requirement;  // Почему вариант предложен
};

class ServiceAssignment {
public:
    // Перечень всех направлений службы, известных системе.
    static const std::vector<std::wstring>& allServices();

    // Направления, на которые может быть распределён военнообязанный.
    // Для категорий В, Г, Д список пуст — распределение не выполняется.
    static std::vector<ServiceOption> recommend(const Conscript& c);

    // Решение по военнообязанному, который не подлежит распределению.
    static std::wstring decisionText(FitnessCategory c);

    // Допускается ли распределение (категория А или Б, статус «Категория определена»).
    static bool canAssign(const Conscript& c);
};
