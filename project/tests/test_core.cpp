// test_core.cpp — модульные тесты логики (без графического интерфейса).
// Сборка: g++ -std=c++17 -Iinclude tests/test_core.cpp src/Models.cpp src/MedicalBoard.cpp
//         src/ServiceAssignment.cpp src/PersonnelRepository.cpp src/CsvStorage.cpp -o build/tests.exe
#include "CsvStorage.h"
#include "MedicalBoard.h"
#include "PersonnelRepository.h"
#include "ServiceAssignment.h"

#include <cstdio>

static int failed = 0, passed = 0;
#define CHECK(cond) do { if (cond) ++passed; else { ++failed; std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); } } while (0)

static std::vector<SpecialistResult> results(const char* digits) {
    auto r = MedicalBoard::emptyResults();
    for (size_t i = 0; i < r.size(); ++i) r[i].category = static_cast<FitnessCategory>(digits[i] - '0');
    return r;
}

int main() {
    int d, m, y;
    // TC-01: проверка дат
    CHECK(Validator::isValidDate(L"29.02.2008", d, m, y));
    CHECK(!Validator::isValidDate(L"29.02.2007", d, m, y));
    CHECK(!Validator::isValidDate(L"2007-01-01", d, m, y));
    CHECK(!Validator::isValidDate(L"32.01.2007", d, m, y));
    // TC-02: проверка ФИО
    CHECK(Validator::isValidName(L"Иванов"));
    CHECK(Validator::isValidName(L"Римский-Корсаков"));
    CHECK(!Validator::isValidName(L"И"));
    CHECK(!Validator::isValidName(L"Иванов1"));
    // TC-03: итоговая категория — наиболее строгая
    CHECK(MedicalBoard::finalCategory(results("1111111")) == FitnessCategory::A);
    CHECK(MedicalBoard::finalCategory(results("1121131")) == FitnessCategory::V);
    CHECK(MedicalBoard::finalCategory(results("1110111")) == FitnessCategory::None);
    // TC-04: возраст
    Conscript c;
    c.birthDate = L"14.03.2007";
    CHECK(c.age(13, 3, 2025) == 17);
    CHECK(c.age(14, 3, 2025) == 18);
    // TC-05: переходы состояний и распределение
    PersonnelRepository repo;
    Conscript p; p.lastName = L"Петров"; p.firstName = L"Иван"; p.birthDate = L"01.01.2007";
    int id = repo.add(p);
    CHECK(repo.findById(id)->status == AccountStatus::Registered);
    CHECK(!repo.saveVvkResults(id, results("1111111")));          // без направления нельзя
    CHECK(repo.sendToVvk(id));
    CHECK(repo.saveVvkResults(id, results("1111000")));
    CHECK(repo.findById(id)->status == AccountStatus::Examination);
    CHECK(repo.saveVvkResults(id, results("1121111")));
    CHECK(repo.findById(id)->status == AccountStatus::Assessed);
    CHECK(repo.findById(id)->category == FitnessCategory::B);
    auto opts = ServiceAssignment::recommend(*repo.findById(id));
    bool hasSpecOps = false, hasBorder = false;
    for (auto& o : opts) {
        if (o.name.find(L"спецназ") != std::wstring::npos) hasSpecOps = true;
        if (o.name == L"Пограничная служба") hasBorder = true;
    }
    CHECK(!hasSpecOps);      // категория Б — спецназ не предлагается
    CHECK(hasBorder);        // офтальмолог «А» — пограничная служба доступна
    CHECK(!repo.assignService(id, L"Воздушно-десантные войска (ВДВ)"));
    CHECK(repo.assignService(id, L"Пограничная служба"));
    CHECK(repo.findById(id)->status == AccountStatus::Assigned);
    CHECK(repo.removeFromRegister(id));
    CHECK(!repo.sendToVvk(id));
    // TC-06: категории В, Г, Д не распределяются
    Conscript g; g.category = FitnessCategory::G; g.status = AccountStatus::Assessed;
    CHECK(ServiceAssignment::recommend(g).empty());
    CHECK(!ServiceAssignment::canAssign(g));
    // TC-07: поиск без учёта регистра
    Filter f; f.text = L"петр";
    CHECK(repo.query(f).size() == 1);
    // TC-08: сохранение и загрузка CSV
    CsvStorage st(L"build/test_personnel.csv");
    auto demo = CsvStorage::demoData();
    CHECK(st.save(demo));
    std::vector<Conscript> loaded;
    CHECK(st.load(loaded));
    CHECK(loaded.size() == demo.size());
    CHECK(loaded[1].lastName == demo[1].lastName && loaded[0].service == demo[0].service);
    CHECK(loaded[4].category == FitnessCategory::V);

    std::printf("passed: %d, failed: %d\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
