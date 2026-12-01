// Theme.cpp — кисти, шрифты, отрисовка кнопок и модальные окна.
#include "Theme.h"

#include <commctrl.h>

namespace {
HBRUSH gKhaki = nullptr, gLight = nullptr, gOlive = nullptr;
HFONT gFont = nullptr, gBold = nullptr, gTitle = nullptr;

HFONT makeFont(int height, int weight) {
    return CreateFontW(height, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                       DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
}
}  // namespace

namespace Theme {

void init() {
    gKhaki = CreateSolidBrush(kKhaki);
    gLight = CreateSolidBrush(kKhakiLight);
    gOlive = CreateSolidBrush(kOlive);
    gFont = makeFont(-15, FW_NORMAL);
    gBold = makeFont(-15, FW_BOLD);
    gTitle = makeFont(-26, FW_BOLD);
}

void release() {
    DeleteObject(gKhaki); DeleteObject(gLight); DeleteObject(gOlive);
    DeleteObject(gFont); DeleteObject(gBold); DeleteObject(gTitle);
}

HBRUSH khakiBrush() { return gKhaki; }
HBRUSH lightBrush() { return gLight; }
HBRUSH oliveBrush() { return gOlive; }
HFONT uiFont() { return gFont; }
HFONT boldFont() { return gBold; }
HFONT titleFont() { return gTitle; }

void drawButton(const DRAWITEMSTRUCT* dis) {
    bool pressed = (dis->itemState & ODS_SELECTED) != 0;
    bool disabled = (dis->itemState & ODS_DISABLED) != 0;
    bool focused = (dis->itemState & ODS_FOCUS) != 0;
    RECT r = dis->rcItem;
    HBRUSH fill = CreateSolidBrush(pressed ? kOliveDark : (disabled ? RGB(140, 140, 110) : kOlive));
    FillRect(dis->hDC, &r, fill);
    DeleteObject(fill);
    HBRUSH frame = CreateSolidBrush(kOliveDark);
    FrameRect(dis->hDC, &r, frame);
    DeleteObject(frame);
    wchar_t text[128];
    GetWindowTextW(dis->hwndItem, text, 128);
    SetBkMode(dis->hDC, TRANSPARENT);
    SetTextColor(dis->hDC, disabled ? RGB(200, 200, 180) : kSand);
    HGDIOBJ old = SelectObject(dis->hDC, gBold);
    if (pressed) OffsetRect(&r, 1, 1);
    DrawTextW(dis->hDC, text, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dis->hDC, old);
    if (focused) {
        RECT f = dis->rcItem;
        InflateRect(&f, -3, -3);
        DrawFocusRect(dis->hDC, &f);
    }
}

LRESULT handleCtlColor(UINT msg, WPARAM wParam) {
    HDC dc = reinterpret_cast<HDC>(wParam);
    SetTextColor(dc, kText);
    if (msg == WM_CTLCOLORSTATIC) {
        SetBkMode(dc, TRANSPARENT);
        return reinterpret_cast<LRESULT>(gKhaki);
    }
    SetBkColor(dc, kKhakiLight);
    return reinterpret_cast<LRESULT>(gLight);
}

HWND label(HWND parent, const wchar_t* text, int x, int y, int w, int h, int id) {
    HWND c = CreateWindowExW(0, L"STATIC", text, WS_CHILD | WS_VISIBLE, x, y, w, h, parent,
                             reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
    SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(gFont), TRUE);
    return c;
}

HWND edit(HWND parent, int id, int x, int y, int w, int h, DWORD extraStyle) {
    HWND c = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                             WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL | extraStyle,
                             x, y, w, h, parent,
                             reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
    SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(gFont), TRUE);
    return c;
}

HWND button(HWND parent, const wchar_t* text, int id, int x, int y, int w, int h) {
    HWND c = CreateWindowExW(0, L"BUTTON", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                             x, y, w, h, parent,
                             reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
    SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(gBold), TRUE);
    return c;
}

HWND combo(HWND parent, int id, int x, int y, int w, int h) {
    HWND c = CreateWindowExW(0, L"COMBOBOX", L"",
                             WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST,
                             x, y, w, h, parent,
                             reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
    SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(gFont), TRUE);
    return c;
}

std::wstring getText(HWND h) {
    int n = GetWindowTextLengthW(h);
    std::wstring s(n, L'\0');
    if (n > 0) GetWindowTextW(h, &s[0], n + 1);
    return s;
}

}  // namespace Theme

// ---------------------------------------------------------------------------
// ModalDialog

bool ModalDialog::run(HWND owner, const wchar_t* title, int width, int height) {
    static bool registered = false;
    HINSTANCE inst = GetModuleHandleW(nullptr);
    if (!registered) {
        WNDCLASSW wc = {};
        wc.lpfnWndProc = proc;
        wc.hInstance = inst;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.hbrBackground = Theme::khakiBrush();
        wc.lpszClassName = L"VvkModalDialog";
        RegisterClassW(&wc);
        registered = true;
    }
    RECT ownerRect;
    GetWindowRect(owner, &ownerRect);
    RECT wr = {0, 0, width, height};
    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
    AdjustWindowRect(&wr, style, FALSE);
    int w = wr.right - wr.left, h = wr.bottom - wr.top;
    int x = ownerRect.left + ((ownerRect.right - ownerRect.left) - w) / 2;
    int y = ownerRect.top + ((ownerRect.bottom - ownerRect.top) - h) / 2;

    done_ = false;
    accepted_ = false;
    CreateWindowExW(WS_EX_DLGMODALFRAME, L"VvkModalDialog", title, style, x, y, w, h, owner,
                    nullptr, inst, this);
    EnableWindow(owner, FALSE);
    ShowWindow(hwnd_, SW_SHOW);

    MSG msg;
    while (!done_ && GetMessageW(&msg, nullptr, 0, 0)) {
        if (!IsDialogMessageW(hwnd_, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    EnableWindow(owner, TRUE);
    SetForegroundWindow(owner);
    DestroyWindow(hwnd_);
    hwnd_ = nullptr;
    return accepted_;
}

void ModalDialog::close(bool accepted) {
    accepted_ = accepted;
    done_ = true;
}

LRESULT CALLBACK ModalDialog::proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    ModalDialog* self = reinterpret_cast<ModalDialog*>(GetWindowLongPtrW(h, GWLP_USERDATA));
    switch (msg) {
        case WM_NCCREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
            self = static_cast<ModalDialog*>(cs->lpCreateParams);
            self->hwnd_ = h;
            SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
            break;
        }
        case WM_CREATE:
            self->onCreate();
            return 0;
        case WM_COMMAND:
            if (self) self->onCommand(LOWORD(wp), HIWORD(wp));
            return 0;
        case WM_DRAWITEM:
            Theme::drawButton(reinterpret_cast<DRAWITEMSTRUCT*>(lp));
            return TRUE;
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
            return Theme::handleCtlColor(msg, wp);
        case WM_CLOSE:
            if (self) self->close(false);
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}
