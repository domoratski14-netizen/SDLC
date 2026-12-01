// Dialogs.cpp — реализация диалоговых окон.
#include "Dialogs.h"
#include "MedicalBoard.h"

#include <commctrl.h>

namespace {
enum { IDC_OK = 1, IDC_CANCEL = 2, IDC_FIELD = 100, IDC_COMBO = 200, IDC_LIST = 300 };

void error(HWND owner, const wchar_t* text) {
    MessageBoxW(owner, text, L"Проверка данных", MB_OK | MB_ICONWARNING);
}
}  // namespace

// ---------------------------------------------------------------------------
// PersonDialog

bool PersonDialog::show(HWND owner, bool isNew) {
    return run(owner, isNew ? L"Новая учётная карточка" : L"Редактирование карточки", 470, 380);
}

void PersonDialog::onCreate() {
    const wchar_t* captions[] = {L"Фамилия *", L"Имя *", L"Отчество", L"Дата рождения *",
                                 L"Адрес", L"Телефон", L"Примечание"};
    const std::wstring* values[] = {&c_.lastName, &c_.firstName, &c_.middleName, &c_.birthDate,
                                    &c_.address, &c_.phone, &c_.notes};
    int y = 16;
    for (int i = 0; i < 7; ++i) {
        Theme::label(hwnd_, captions[i], 16, y + 3, 140, 22);
        fields_[i] = Theme::edit(hwnd_, IDC_FIELD + i, 160, y, 290, 26);
        SetWindowTextW(fields_[i], values[i]->c_str());
        y += 36;
    }
    SendMessageW(fields_[3], EM_SETCUEBANNER, TRUE, reinterpret_cast<LPARAM>(L"ДД.ММ.ГГГГ"));
    std::wstring st = L"Статус: " + statusName(c_.status);
    Theme::label(hwnd_, st.c_str(), 16, y + 4, 300, 22);
    Theme::button(hwnd_, L"Сохранить", IDC_OK, 220, y + 40, 110, 34);
    Theme::button(hwnd_, L"Отмена", IDC_CANCEL, 340, y + 40, 110, 34);
    SetFocus(fields_[0]);
}

void PersonDialog::onCommand(int id, int) {
    if (id == IDC_OK || id == IDOK) {
        if (validateAndSave()) close(true);
    } else if (id == IDC_CANCEL || id == IDCANCEL) {
        close(false);
    }
}

bool PersonDialog::validateAndSave() {
    std::wstring v[7];
    for (int i = 0; i < 7; ++i) v[i] = Validator::trim(Theme::getText(fields_[i]));
    if (!Validator::isValidName(v[0])) { error(hwnd_, L"Фамилия: от 2 до 40 букв."); return false; }
    if (!Validator::isValidName(v[1])) { error(hwnd_, L"Имя: от 2 до 40 букв."); return false; }
    if (!v[2].empty() && !Validator::isValidName(v[2])) { error(hwnd_, L"Отчество указано неверно."); return false; }
    int d, m, y;
    if (!Validator::isValidDate(v[3], d, m, y)) {
        error(hwnd_, L"Дата рождения должна быть в формате ДД.ММ.ГГГГ.");
        return false;
    }
    Conscript probe;
    probe.birthDate = v[3];
    int td, tm, ty;
    today(td, tm, ty);
    int age = probe.age(td, tm, ty);
    if (age < 16 || age > 60) {
        error(hwnd_, L"Возраст должен быть от 16 до 60 лет.");
        return false;
    }
    c_.lastName = v[0]; c_.firstName = v[1]; c_.middleName = v[2]; c_.birthDate = v[3];
    c_.address = v[4]; c_.phone = v[5]; c_.notes = v[6];
    return true;
}

// ---------------------------------------------------------------------------
// VvkDialog

bool VvkDialog::show(HWND owner) {
    results_ = c_.results;
    if (results_.size() != MedicalBoard::specialists().size()) results_ = MedicalBoard::emptyResults();
    int h = 120 + 36 * static_cast<int>(results_.size()) + 60;
    std::wstring title = L"Прохождение ВВК — " + c_.fullName();
    return run(owner, title.c_str(), 560, h);
}

void VvkDialog::onCreate() {
    HWND head = Theme::label(hwnd_, L"Заключения врачей-специалистов", 16, 12, 400, 24);
    SendMessageW(head, WM_SETFONT, reinterpret_cast<WPARAM>(Theme::boldFont()), TRUE);
    int y = 48;
    const FitnessCategory cats[] = {FitnessCategory::None, FitnessCategory::A, FitnessCategory::B,
                                    FitnessCategory::V, FitnessCategory::G, FitnessCategory::D};
    for (size_t i = 0; i < results_.size(); ++i) {
        Theme::label(hwnd_, results_[i].specialist.c_str(), 16, y + 4, 180, 22);
        HWND cb = Theme::combo(hwnd_, IDC_COMBO + static_cast<int>(i), 200, y, 340, 300);
        for (auto cat : cats) {
            std::wstring item = cat == FitnessCategory::None ? L"— нет заключения" : MedicalBoard::categoryName(cat);
            SendMessageW(cb, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(item.c_str()));
        }
        SendMessageW(cb, CB_SETCURSEL, static_cast<int>(results_[i].category), 0);
        combos_.push_back(cb);
        y += 36;
    }
    summary_ = Theme::label(hwnd_, L"", 16, y + 8, 530, 44);
    SendMessageW(summary_, WM_SETFONT, reinterpret_cast<WPARAM>(Theme::boldFont()), TRUE);
    Theme::button(hwnd_, L"Сохранить", IDC_OK, 310, y + 60, 110, 34);
    Theme::button(hwnd_, L"Отмена", IDC_CANCEL, 430, y + 60, 110, 34);
    updateSummary();
}

void VvkDialog::collect() {
    for (size_t i = 0; i < combos_.size(); ++i) {
        int sel = static_cast<int>(SendMessageW(combos_[i], CB_GETCURSEL, 0, 0));
        results_[i].category = static_cast<FitnessCategory>(sel < 0 ? 0 : sel);
    }
}

void VvkDialog::updateSummary() {
    collect();
    std::wstring text;
    if (MedicalBoard::isComplete(results_)) {
        FitnessCategory f = MedicalBoard::finalCategory(results_);
        text = L"Итоговая категория: " + MedicalBoard::categoryName(f) + L"\n" +
               ServiceAssignment::decisionText(f);
    } else {
        text = L"Итоговая категория: не определена (не все специалисты)";
    }
    SetWindowTextW(summary_, text.c_str());
}

void VvkDialog::onCommand(int id, int code) {
    if (id >= IDC_COMBO && id < IDC_COMBO + 50 && code == CBN_SELCHANGE) {
        updateSummary();
    } else if (id == IDC_OK || id == IDOK) {
        collect();
        close(true);
    } else if (id == IDC_CANCEL || id == IDCANCEL) {
        close(false);
    }
}

// ---------------------------------------------------------------------------
// ServiceDialog

bool ServiceDialog::show(HWND owner) {
    options_ = ServiceAssignment::recommend(c_);
    std::wstring title = L"Распределение — " + c_.fullName();
    return run(owner, title.c_str(), 560, 360);
}

void ServiceDialog::onCreate() {
    std::wstring head = L"Категория годности: " + MedicalBoard::categoryName(c_.category);
    HWND h = Theme::label(hwnd_, head.c_str(), 16, 12, 530, 24);
    SendMessageW(h, WM_SETFONT, reinterpret_cast<WPARAM>(Theme::boldFont()), TRUE);
    Theme::label(hwnd_, L"Предлагаемые направления службы:", 16, 42, 440, 22);
    list_ = CreateWindowExW(WS_EX_CLIENTEDGE, L"LISTBOX", L"",
                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | LBS_NOTIFY,
                            16, 68, 528, 170, hwnd_,
                            reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_LIST)), nullptr, nullptr);
    SendMessageW(list_, WM_SETFONT, reinterpret_cast<WPARAM>(Theme::uiFont()), TRUE);
    for (const auto& o : options_) {
        SendMessageW(list_, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(o.name.c_str()));
    }
    SendMessageW(list_, LB_SETCURSEL, 0, 0);
    hint_ = Theme::label(hwnd_, L"", 16, 246, 530, 44);
    Theme::button(hwnd_, L"Назначить", IDC_OK, 310, 306, 110, 34);
    Theme::button(hwnd_, L"Отмена", IDC_CANCEL, 430, 306, 110, 34);
    updateHint();
}

void ServiceDialog::updateHint() {
    int sel = static_cast<int>(SendMessageW(list_, LB_GETCURSEL, 0, 0));
    std::wstring t;
    if (sel >= 0 && sel < static_cast<int>(options_.size())) t = L"Основание: " + options_[sel].requirement;
    SetWindowTextW(hint_, t.c_str());
}

void ServiceDialog::onCommand(int id, int code) {
    if (id == IDC_LIST && code == LBN_SELCHANGE) {
        updateHint();
    } else if (id == IDC_OK || id == IDOK || (id == IDC_LIST && code == LBN_DBLCLK)) {
        int sel = static_cast<int>(SendMessageW(list_, LB_GETCURSEL, 0, 0));
        if (sel < 0) {
            error(hwnd_, L"Выберите направление службы.");
            return;
        }
        selected_ = options_[sel].name;
        close(true);
    } else if (id == IDC_CANCEL || id == IDCANCEL) {
        close(false);
    }
}
