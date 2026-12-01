// MedicalBoard.h — правила военно-врачебной комиссии (ВВК).
#pragma once

#include "Models.h"

class MedicalBoard {
public:
    // Перечень врачей-специалистов, обязательных для прохождения ВВК.
    static const std::vector<std::wstring>& specialists();

    // Итоговая категория — наиболее строгая из заключений специалистов.
    // Если хотя бы один специалист не дал заключения, возвращается None.
    static FitnessCategory finalCategory(const std::vector<SpecialistResult>& results);

    // Все ли специалисты дали заключение.
    static bool isComplete(const std::vector<SpecialistResult>& results);

    // Буквенное обозначение категории: «А», «Б», «В», «Г», «Д» или «—».
    static std::wstring categoryLetter(FitnessCategory c);

    // Полное наименование категории.
    static std::wstring categoryName(FitnessCategory c);

    // Заполняет пустой список заключений по перечню специалистов.
    static std::vector<SpecialistResult> emptyResults();
};
