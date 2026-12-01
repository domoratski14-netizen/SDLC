// MainWindow.cpp — главное окно приложения.
#include "MainWindow.h"
#include "Dialogs.h"
#include "MedicalBoard.h"
#include "ServiceAssignment.h"

#include <commctrl.h>

#include <sstream>

namespace {
enum {
    IDC_LIST = 1000, IDC_SEARCH, IDC_CAT_FILTER, IDC_STATUS_FILTER,
    IDC_ADD = 1100, IDC_EDIT, IDC_DELETE, IDC_SEND, IDC_VVK, IDC_ASSIGN, IDC_REMOVE, IDC_STATS
};
const int kHeader = 70;
const int kSide = 222;

const wchar_t* kButtonText[8] = {
    L"Добавить", L"Изменить", L"Удалить", L"Направить на ВВК",
    L"Провести ВВК", L"Распределить", L"Снять с учёта", L"Статистика"
};

void addColumn(HWND list, int index, const wchar_t* text, int width) {
    LVCOLUMNW col = {};
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    col.pszText = const_cast<wchar_t*>(text);
    col.cx = width;
    col.iSubItem = index;
    ListView_InsertColumn(list, index, &col);
}

void setCell(HWND list, int row, int col, const std::wstring& text) {
    ListView_SetItemText(list, row, col, const_cast<wchar_t*>(text.c_str()));
}
}  // namespace

MainWindow::MainWindow(PersonnelRepository& repo, CsvStorage& storage)
    : repo_(repo), storage_(storage) {
    repo_.addListener(this);
}

bool MainWindow::create(HINSTANCE inst, int show) {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIcon(nullptr, IDI_SHIELD);
    wc.hbrBackground = Theme::khakiBrush();
    wc.lpszClassName = L"VoenkomatMainWindow";
    RegisterClassW(&wc);
    hwnd_ = CreateWindowExW(0, wc.lpszClassName, L"Военкомат — учёт личного состава и прохождения ВВК",
                            WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT,
                            1320, 720, nullptr, nullptr, inst, this);
    if (!hwnd_) return false;
    ShowWindow(hwnd_, show);
    UpdateWindow(hwnd_);
    return true;
}

LRESULT CALLBACK MainWindow::proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    MainWindow* self = reinterpret_cast<MainWindow*>(GetWindowLongPtrW(h, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        self = static_cast<MainWindow*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        self->hwnd_ = h;
        SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    if (self) return self->handle(msg, wp, lp);
    return DefWindowProcW(h, msg, wp, lp);
}

LRESULT MainWindow::handle(UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_CREATE:
            createControls();
            refreshList();
            return 0;
        case WM_SIZE:
            layout(LOWORD(lp), HIWORD(lp));
            return 0;
        case WM_GETMINMAXINFO: {
            auto* mmi = reinterpret_cast<MINMAXINFO*>(lp);
            mmi->ptMinTrackSize = {1000, 600};
            return 0;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd_, &ps);
            paintHeader(dc);
            EndPaint(hwnd_, &ps);
            return 0;
        }
        case WM_DRAWITEM:
            Theme::drawButton(reinterpret_cast<DRAWITEMSTRUCT*>(lp));
            return TRUE;
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
            return Theme::handleCtlColor(msg, wp);
        case WM_NOTIFY: {
            auto* hdr = reinterpret_cast<NMHDR*>(lp);
            if (hdr->idFrom != IDC_LIST) break;
            if (hdr->code == LVN_ITEMCHANGED) {
                updateButtons();
                updateDetails();
            } else if (hdr->code == NM_DBLCLK) {
                onEdit();
            } else if (hdr->code == NM_CUSTOMDRAW) {
                auto* cd = reinterpret_cast<NMLVCUSTOMDRAW*>(lp);
                if (cd->nmcd.dwDrawStage == CDDS_PREPAINT) return CDRF_NOTIFYITEMDRAW;
                if (cd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                    const Conscript* c = repo_.findById(static_cast<int>(cd->nmcd.lItemlParam));
                    cd->clrText = Theme::kText;
                    cd->clrTextBk = Theme::kKhakiLight;
                    int idx = static_cast<int>(cd->nmcd.dwItemSpec);
                    if (ListView_GetItemState(list_, idx, LVIS_SELECTED)) {
                        cd->nmcd.uItemState &= ~CDIS_SELECTED;   // выделение рисуется цветами темы
                        cd->clrText = Theme::kSand;
                        cd->clrTextBk = Theme::kOlive;
                    } else if (c) {
                        if (c->status == AccountStatus::Removed) cd->clrTextBk = Theme::kRowRemoved;
                        else if (c->category == FitnessCategory::D) cd->clrTextBk = Theme::kRowAlert;
                        else if (c->category == FitnessCategory::G) cd->clrTextBk = Theme::kRowWarn;
                    }
                    return CDRF_DODEFAULT;
                }
            }
            break;
        }
        case WM_COMMAND: {
            int id = LOWORD(wp), code = HIWORD(wp);
            if (id == IDC_SEARCH && code == EN_CHANGE) refreshList();
            else if ((id == IDC_CAT_FILTER || id == IDC_STATUS_FILTER) && code == CBN_SELCHANGE) refreshList();
            else if (id == IDC_ADD) onAdd();
            else if (id == IDC_EDIT) onEdit();
            else if (id == IDC_DELETE) onDelete();
            else if (id == IDC_SEND) onSendToVvk();
            else if (id == IDC_VVK) onVvk();
            else if (id == IDC_ASSIGN) onAssign();
            else if (id == IDC_REMOVE) onRemoveFromRegister();
            else if (id == IDC_STATS) onStatistics();
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd_, msg, wp, lp);
}

void MainWindow::createControls() {
    for (int i = 0; i < 8; ++i) {
        buttons_[i] = Theme::button(hwnd_, kButtonText[i], IDC_ADD + i, 0, 0, 10, 10);
    }
    labels_[0] = Theme::label(hwnd_, L"Поиск по ФИО:", 0, 0, 10, 10);
    labels_[1] = Theme::label(hwnd_, L"Категория:", 0, 0, 10, 10);
    labels_[2] = Theme::label(hwnd_, L"Статус:", 0, 0, 10, 10);
    search_ = Theme::edit(hwnd_, IDC_SEARCH, 0, 0, 10, 10);
    categoryFilter_ = Theme::combo(hwnd_, IDC_CAT_FILTER, 0, 0, 10, 300);
    statusFilter_ = Theme::combo(hwnd_, IDC_STATUS_FILTER, 0, 0, 10, 300);

    SendMessageW(categoryFilter_, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Все"));
    for (int c = 0; c <= 5; ++c) {
        std::wstring s = c == 0 ? L"Не определена" : MedicalBoard::categoryLetter(static_cast<FitnessCategory>(c));
        SendMessageW(categoryFilter_, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(s.c_str()));
    }
    SendMessageW(categoryFilter_, CB_SETCURSEL, 0, 0);
    SendMessageW(statusFilter_, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Все"));
    for (int s = 0; s <= 5; ++s) {
        std::wstring t = statusName(static_cast<AccountStatus>(s));
        SendMessageW(statusFilter_, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(t.c_str()));
    }
    SendMessageW(statusFilter_, CB_SETCURSEL, 0, 0);

    list_ = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                            0, 0, 10, 10, hwnd_,
                            reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_LIST)), nullptr, nullptr);
    ListView_SetExtendedListViewStyle(list_, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
    SendMessageW(list_, WM_SETFONT, reinterpret_cast<WPARAM>(Theme::uiFont()), TRUE);
    ListView_SetBkColor(list_, Theme::kKhakiLight);
    ListView_SetTextBkColor(list_, Theme::kKhakiLight);
    ListView_SetTextColor(list_, Theme::kText);
    addColumn(list_, 0, L"№", 40);
    addColumn(list_, 1, L"ФИО", 235);
    addColumn(list_, 2, L"Дата рождения", 125);
    addColumn(list_, 3, L"Возраст", 70);
    addColumn(list_, 4, L"Статус", 180);
    addColumn(list_, 5, L"Категория", 85);
    addColumn(list_, 6, L"Дата ВВК", 95);
    addColumn(list_, 7, L"Направление службы", 205);

    details_ = Theme::label(hwnd_, L"", 0, 0, 10, 10);
    counter_ = Theme::label(hwnd_, L"", 0, 0, 10, 10);
    SendMessageW(counter_, WM_SETFONT, reinterpret_cast<WPARAM>(Theme::boldFont()), TRUE);
}

void MainWindow::layout(int width, int height) {
    int y = kHeader + 20;
    for (int i = 0; i < 8; ++i) {
        if (i == 3 || i == 7) y += 18;               // Разделители групп кнопок
        MoveWindow(buttons_[i], 16, y, kSide - 32, 38, TRUE);
        y += 46;
    }
    int x = kSide;
    int top = kHeader + 16;
    MoveWindow(labels_[0], x, top + 4, 110, 22, TRUE);
    MoveWindow(search_, x + 112, top, 230, 28, TRUE);
    MoveWindow(labels_[1], x + 362, top + 4, 80, 22, TRUE);
    MoveWindow(categoryFilter_, x + 444, top, 140, 300, TRUE);
    MoveWindow(labels_[2], x + 604, top + 4, 60, 22, TRUE);
    MoveWindow(statusFilter_, x + 666, top, 200, 300, TRUE);
    int listTop = top + 42;
    int listBottom = height - 94;
    MoveWindow(list_, x, listTop, width - x - 16, listBottom - listTop, TRUE);
    MoveWindow(details_, x, listBottom + 8, width - x - 16, 60, TRUE);
    MoveWindow(counter_, 16, height - 34, kSide - 20, 24, TRUE);
    InvalidateRect(hwnd_, nullptr, TRUE);
}

void MainWindow::paintHeader(HDC dc) {
    RECT rc;
    GetClientRect(hwnd_, &rc);
    RECT head = {0, 0, rc.right, kHeader};
    FillRect(dc, &head, Theme::oliveBrush());
    RECT line = {0, kHeader - 4, rc.right, kHeader};
    HBRUSH dark = CreateSolidBrush(Theme::kOliveDark);
    FillRect(dc, &line, dark);
    DeleteObject(dark);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, Theme::kSand);
    HGDIOBJ old = SelectObject(dc, Theme::titleFont());
    RECT t = {20, 6, rc.right - 20, 40};
    DrawTextW(dc, L"★ ВОЕНКОМАТ", -1, &t, DT_LEFT | DT_SINGLELINE);
    SelectObject(dc, Theme::uiFont());
    RECT s = {24, 40, rc.right - 20, kHeader - 6};
    DrawTextW(dc, L"Список учёта личного состава и прохождения военно-врачебной комиссии", -1, &s,
              DT_LEFT | DT_SINGLELINE);
    std::wstring date = L"Дата: " + todayString();
    RECT d = {rc.right - 220, 24, rc.right - 20, 48};
    DrawTextW(dc, date.c_str(), -1, &d, DT_RIGHT | DT_SINGLELINE);
    SelectObject(dc, old);
}

Filter MainWindow::currentFilter() const {
    Filter f;
    f.text = Validator::trim(Theme::getText(search_));
    f.category = static_cast<int>(SendMessageW(categoryFilter_, CB_GETCURSEL, 0, 0)) - 1;
    f.status = static_cast<int>(SendMessageW(statusFilter_, CB_GETCURSEL, 0, 0)) - 1;
    return f;
}

int MainWindow::selectedId() const {
    int row = ListView_GetNextItem(list_, -1, LVNI_SELECTED);
    if (row < 0) return -1;
    LVITEMW it = {};
    it.mask = LVIF_PARAM;
    it.iItem = row;
    ListView_GetItem(list_, &it);
    return static_cast<int>(it.lParam);
}

void MainWindow::refreshList() {
    int keep = selectedId();
    SendMessageW(list_, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(list_);
    int td, tm, ty;
    today(td, tm, ty);
    auto rows = repo_.query(currentFilter());
    for (size_t i = 0; i < rows.size(); ++i) {
        const Conscript* c = rows[i];
        std::wstring num = std::to_wstring(i + 1);
        LVITEMW it = {};
        it.mask = LVIF_TEXT | LVIF_PARAM;
        it.iItem = static_cast<int>(i);
        it.pszText = const_cast<wchar_t*>(num.c_str());
        it.lParam = c->id;
        int row = ListView_InsertItem(list_, &it);
        setCell(list_, row, 1, c->fullName());
        setCell(list_, row, 2, c->birthDate);
        setCell(list_, row, 3, std::to_wstring(c->age(td, tm, ty)));
        setCell(list_, row, 4, statusName(c->status));
        setCell(list_, row, 5, MedicalBoard::categoryLetter(c->category));
        setCell(list_, row, 6, c->vvkDate.empty() ? L"—" : c->vvkDate);
        setCell(list_, row, 7, c->service.empty() ? L"—" : c->service);
        if (c->id == keep) ListView_SetItemState(list_, row, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    }
    SendMessageW(list_, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(list_, nullptr, TRUE);

    std::wstring cnt = L"Записей: " + std::to_wstring(rows.size()) + L" из " +
                       std::to_wstring(repo_.all().size());
    SetWindowTextW(counter_, cnt.c_str());
    updateButtons();
    updateDetails();
}

void MainWindow::updateButtons() {
    const Conscript* c = repo_.findById(selectedId());
    bool has = c != nullptr;
    bool active = has && c->status != AccountStatus::Removed;
    EnableWindow(buttons_[1], has);
    EnableWindow(buttons_[2], has);
    EnableWindow(buttons_[3], active && c->status != AccountStatus::SentToVvk &&
                                  c->status != AccountStatus::Examination);
    EnableWindow(buttons_[4], has && (c->status == AccountStatus::SentToVvk ||
                                      c->status == AccountStatus::Examination));
    EnableWindow(buttons_[5], has && ServiceAssignment::canAssign(*c));
    EnableWindow(buttons_[6], active);
}

void MainWindow::updateDetails() {
    const Conscript* c = repo_.findById(selectedId());
    if (!c) {
        SetWindowTextW(details_, L"Выберите запись в списке. Двойной щелчок — редактирование карточки.");
        return;
    }
    std::wstringstream ss;
    ss << c->fullName() << L", " << c->address << L"\n";
    if (c->status == AccountStatus::Assigned) {
        ss << L"Распределён: " << c->service;
    } else if (c->status == AccountStatus::Assessed) {
        auto opts = ServiceAssignment::recommend(*c);
        if (opts.empty()) {
            ss << L"Решение: " << ServiceAssignment::decisionText(c->category);
        } else {
            ss << L"Рекомендуется: ";
            for (size_t i = 0; i < opts.size(); ++i) ss << (i ? L"; " : L"") << opts[i].name;
        }
    } else {
        ss << L"Статус: " << statusName(c->status);
        if (!c->notes.empty()) ss << L". " << c->notes;
    }
    SetWindowTextW(details_, ss.str().c_str());
}

void MainWindow::onRepositoryChanged() {
    if (!storage_.save(repo_.all())) {
        MessageBoxW(hwnd_, L"Не удалось сохранить файл данных.", L"Ошибка", MB_OK | MB_ICONERROR);
    }
    if (list_) refreshList();
}

// ---------------------------------------------------------------------------
// Обработчики команд

void MainWindow::onAdd() {
    Conscript c;
    PersonDialog dlg(c);
    if (dlg.show(hwnd_, true)) repo_.add(c);
}

void MainWindow::onEdit() {
    Conscript* p = repo_.findById(selectedId());
    if (!p) return;
    Conscript copy = *p;
    PersonDialog dlg(copy);
    if (dlg.show(hwnd_, false)) repo_.update(copy);
}

void MainWindow::onDelete() {
    Conscript* p = repo_.findById(selectedId());
    if (!p) return;
    std::wstring q = L"Удалить карточку «" + p->fullName() + L"»?\nОперацию нельзя отменить.";
    if (MessageBoxW(hwnd_, q.c_str(), L"Удаление", MB_YESNO | MB_ICONQUESTION) == IDYES) {
        repo_.remove(p->id);
    }
}

void MainWindow::onSendToVvk() {
    int id = selectedId();
    if (!repo_.sendToVvk(id)) {
        MessageBoxW(hwnd_, L"Направить на ВВК можно только военнообязанного, состоящего на учёте.",
                    L"Направление на ВВК", MB_OK | MB_ICONINFORMATION);
    }
}

void MainWindow::onVvk() {
    Conscript* p = repo_.findById(selectedId());
    if (!p) return;
    Conscript copy = *p;
    VvkDialog dlg(copy);
    if (dlg.show(hwnd_)) {
        repo_.saveVvkResults(copy.id, dlg.results());
        const Conscript* r = repo_.findById(copy.id);
        if (r && r->status == AccountStatus::Assessed) {
            std::wstring msg = L"ВВК завершена.\nКатегория: " + MedicalBoard::categoryName(r->category) +
                               L"\n" + ServiceAssignment::decisionText(r->category);
            MessageBoxW(hwnd_, msg.c_str(), L"Заключение ВВК", MB_OK | MB_ICONINFORMATION);
        }
    }
}

void MainWindow::onAssign() {
    Conscript* p = repo_.findById(selectedId());
    if (!p) return;
    ServiceDialog dlg(*p);
    if (dlg.show(hwnd_)) repo_.assignService(p->id, dlg.selected());
}

void MainWindow::onRemoveFromRegister() {
    Conscript* p = repo_.findById(selectedId());
    if (!p) return;
    std::wstring q = L"Снять с учёта «" + p->fullName() + L"»?";
    if (MessageBoxW(hwnd_, q.c_str(), L"Снятие с учёта", MB_YESNO | MB_ICONQUESTION) == IDYES) {
        repo_.removeFromRegister(p->id);
    }
}

void MainWindow::onStatistics() {
    auto byCat = repo_.countByCategory();
    auto byStatus = repo_.countByStatus();
    std::wstringstream ss;
    ss << L"Всего карточек: " << repo_.all().size() << L"\n\nПо статусу:\n";
    for (int s = 0; s <= 5; ++s) {
        auto st = static_cast<AccountStatus>(s);
        ss << L"   " << statusName(st) << L": " << byStatus[st] << L"\n";
    }
    ss << L"\nПо категории годности (состоящие на учёте):\n";
    for (int c = 1; c <= 5; ++c) {
        auto cat = static_cast<FitnessCategory>(c);
        ss << L"   " << MedicalBoard::categoryName(cat) << L": " << byCat[cat] << L"\n";
    }
    ss << L"   не определена: " << byCat[FitnessCategory::None];
    MessageBoxW(hwnd_, ss.str().c_str(), L"Статистика", MB_OK | MB_ICONINFORMATION);
}
