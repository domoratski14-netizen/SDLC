// PersonnelRepository.h — хранилище учётных карточек (активная модель MVC).
#pragma once

#include "Models.h"

#include <map>

// Наблюдатель: представление подписывается на изменения модели.
class IRepositoryListener {
public:
    virtual ~IRepositoryListener() = default;
    virtual void onRepositoryChanged() = 0;
};

// Условия отбора записей для списка.
struct Filter {
    std::wstring text;                         // Подстрока ФИО
    int category = -1;                         // -1 — любая, иначе FitnessCategory
    int status = -1;                           // -1 — любой, иначе AccountStatus
};

class PersonnelRepository {
public:
    void addListener(IRepositoryListener* l);

    int add(Conscript c);                      // Возвращает присвоенный идентификатор
    bool update(const Conscript& c);
    bool remove(int id);
    Conscript* findById(int id);

    // Переходы состояний учётной записи.
    bool sendToVvk(int id);
    bool saveVvkResults(int id, const std::vector<SpecialistResult>& results);
    bool assignService(int id, const std::wstring& service);
    bool removeFromRegister(int id);

    std::vector<const Conscript*> query(const Filter& f) const;
    const std::vector<Conscript>& all() const { return items_; }
    void replaceAll(std::vector<Conscript> items);

    std::map<FitnessCategory, int> countByCategory() const;
    std::map<AccountStatus, int> countByStatus() const;

private:
    void notify();

    std::vector<Conscript> items_;
    std::vector<IRepositoryListener*> listeners_;
    int nextId_ = 1;
};
