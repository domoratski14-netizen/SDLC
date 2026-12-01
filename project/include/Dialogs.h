// Dialogs.h — диалоговые окна: карточка, ВВК, распределение по направлениям службы.
#pragma once

#include "Models.h"
#include "ServiceAssignment.h"
#include "Theme.h"

// Добавление и редактирование учётной карточки.
class PersonDialog : public ModalDialog {
public:
    explicit PersonDialog(Conscript& c) : c_(c) {}
    bool show(HWND owner, bool isNew);

protected:
    void onCreate() override;
    void onCommand(int id, int code) override;

private:
    bool validateAndSave();
    Conscript& c_;
    HWND fields_[7] = {};
};

// Ввод заключений врачей-специалистов ВВК.
class VvkDialog : public ModalDialog {
public:
    explicit VvkDialog(Conscript& c) : c_(c) {}
    bool show(HWND owner);
    const std::vector<SpecialistResult>& results() const { return results_; }

protected:
    void onCreate() override;
    void onCommand(int id, int code) override;

private:
    void collect();
    void updateSummary();
    Conscript& c_;
    std::vector<SpecialistResult> results_;
    std::vector<HWND> combos_;
    HWND summary_ = nullptr;
};

// Выбор направления службы из предложенных по итогам ВВК.
class ServiceDialog : public ModalDialog {
public:
    explicit ServiceDialog(const Conscript& c) : c_(c) {}
    bool show(HWND owner);
    const std::wstring& selected() const { return selected_; }

protected:
    void onCreate() override;
    void onCommand(int id, int code) override;

private:
    void updateHint();
    const Conscript& c_;
    std::vector<ServiceOption> options_;
    std::wstring selected_;
    HWND list_ = nullptr;
    HWND hint_ = nullptr;
};
