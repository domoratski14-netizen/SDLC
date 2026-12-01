// PersonnelRepository.cpp — реализация хранилища и переходов состояний.
#include "PersonnelRepository.h"
#include "MedicalBoard.h"
#include "ServiceAssignment.h"

#include <algorithm>
#include <cwctype>

namespace {
std::wstring lower(std::wstring s) {
    // towlower в локали «C» не обрабатывает кириллицу, поэтому она приводится вручную.
    for (auto& c : s) {
        if (c >= 0x0410 && c <= 0x042F) c = static_cast<wchar_t>(c + 0x20);
        else if (c == 0x0401) c = 0x0451;
        else c = static_cast<wchar_t>(towlower(c));
    }
    return s;
}
}  // namespace

void PersonnelRepository::addListener(IRepositoryListener* l) {
    listeners_.push_back(l);
}

void PersonnelRepository::notify() {
    for (auto* l : listeners_) l->onRepositoryChanged();
}

int PersonnelRepository::add(Conscript c) {
    c.id = nextId_++;
    if (c.results.empty()) c.results = MedicalBoard::emptyResults();
    items_.push_back(c);
    notify();
    return c.id;
}

bool PersonnelRepository::update(const Conscript& c) {
    Conscript* p = findById(c.id);
    if (!p) return false;
    *p = c;
    notify();
    return true;
}

bool PersonnelRepository::remove(int id) {
    auto it = std::find_if(items_.begin(), items_.end(),
                           [id](const Conscript& c) { return c.id == id; });
    if (it == items_.end()) return false;
    items_.erase(it);
    notify();
    return true;
}

Conscript* PersonnelRepository::findById(int id) {
    for (auto& c : items_) {
        if (c.id == id) return &c;
    }
    return nullptr;
}

bool PersonnelRepository::sendToVvk(int id) {
    Conscript* p = findById(id);
    if (!p || p->status == AccountStatus::Removed ||
        p->status == AccountStatus::SentToVvk || p->status == AccountStatus::Examination) {
        return false;
    }
    p->status = AccountStatus::SentToVvk;
    p->category = FitnessCategory::None;
    p->service.clear();
    p->results = MedicalBoard::emptyResults();
    notify();
    return true;
}

bool PersonnelRepository::saveVvkResults(int id, const std::vector<SpecialistResult>& results) {
    Conscript* p = findById(id);
    if (!p || (p->status != AccountStatus::SentToVvk && p->status != AccountStatus::Examination)) {
        return false;
    }
    p->results = results;
    if (MedicalBoard::isComplete(results)) {
        p->category = MedicalBoard::finalCategory(results);
        p->status = AccountStatus::Assessed;
        p->vvkDate = todayString();
    } else {
        p->status = AccountStatus::Examination;
    }
    notify();
    return true;
}

bool PersonnelRepository::assignService(int id, const std::wstring& service) {
    Conscript* p = findById(id);
    if (!p || !ServiceAssignment::canAssign(*p)) return false;
    bool allowed = false;
    for (const auto& o : ServiceAssignment::recommend(*p)) {
        if (o.name == service) allowed = true;
    }
    if (!allowed) return false;
    p->service = service;
    p->status = AccountStatus::Assigned;
    notify();
    return true;
}

bool PersonnelRepository::removeFromRegister(int id) {
    Conscript* p = findById(id);
    if (!p || p->status == AccountStatus::Removed) return false;
    p->status = AccountStatus::Removed;
    notify();
    return true;
}

std::vector<const Conscript*> PersonnelRepository::query(const Filter& f) const {
    std::vector<const Conscript*> out;
    std::wstring needle = lower(f.text);
    for (const auto& c : items_) {
        if (!needle.empty() && lower(c.fullName()).find(needle) == std::wstring::npos) continue;
        if (f.category >= 0 && static_cast<int>(c.category) != f.category) continue;
        if (f.status >= 0 && static_cast<int>(c.status) != f.status) continue;
        out.push_back(&c);
    }
    std::sort(out.begin(), out.end(), [](const Conscript* a, const Conscript* b) {
        return a->fullName() < b->fullName();
    });
    return out;
}

void PersonnelRepository::replaceAll(std::vector<Conscript> items) {
    items_ = std::move(items);
    nextId_ = 1;
    for (const auto& c : items_) nextId_ = std::max(nextId_, c.id + 1);
    notify();
}

std::map<FitnessCategory, int> PersonnelRepository::countByCategory() const {
    std::map<FitnessCategory, int> m;
    for (const auto& c : items_) {
        if (c.status != AccountStatus::Removed) ++m[c.category];
    }
    return m;
}

std::map<AccountStatus, int> PersonnelRepository::countByStatus() const {
    std::map<AccountStatus, int> m;
    for (const auto& c : items_) ++m[c.status];
    return m;
}
