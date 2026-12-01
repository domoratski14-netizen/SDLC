// Theme.h — оформление интерфейса в цветах хаки и общие элементы окон.
#pragma once

#include <windows.h>

#include <string>

namespace Theme {

const COLORREF kKhaki      = RGB(195, 176, 145);  // Основной фон
const COLORREF kKhakiLight = RGB(240, 232, 205);  // Поля ввода и список
const COLORREF kOlive      = RGB(75, 83, 32);     // Шапка и кнопки
const COLORREF kOliveDark  = RGB(52, 58, 22);     // Нажатая кнопка, рамки
const COLORREF kSand       = RGB(245, 240, 220);  // Текст на оливковом фоне
const COLORREF kText       = RGB(40, 38, 20);     // Основной текст
const COLORREF kRowAlert   = RGB(226, 190, 160);  // Строка «не годен»
const COLORREF kRowWarn    = RGB(232, 220, 160);  // Строка «временно не годен»
const COLORREF kRowRemoved = RGB(205, 200, 185);  // Строка «снят с учёта»

void init();                    // Создаёт кисти и шрифты
void release();

HBRUSH khakiBrush();
HBRUSH lightBrush();
HBRUSH oliveBrush();
HFONT uiFont();
HFONT boldFont();
HFONT titleFont();

// Рисует кнопку со стилем BS_OWNERDRAW в оливковом цвете.
void drawButton(const DRAWITEMSTRUCT* dis);

// Обработка WM_CTLCOLOR* — общие цвета подписей и полей ввода.
LRESULT handleCtlColor(UINT msg, WPARAM wParam);

// Создание элементов управления со шрифтом темы.
HWND label(HWND parent, const wchar_t* text, int x, int y, int w, int h, int id = 0);
HWND edit(HWND parent, int id, int x, int y, int w, int h, DWORD extraStyle = 0);
HWND button(HWND parent, const wchar_t* text, int id, int x, int y, int w, int h);
HWND combo(HWND parent, int id, int x, int y, int w, int h);

std::wstring getText(HWND h);

}  // namespace Theme

// Базовый класс модального окна (диалога), создаваемого без файла ресурсов.
class ModalDialog {
public:
    virtual ~ModalDialog() = default;
    // Возвращает true, если пользователь подтвердил ввод.
    bool run(HWND owner, const wchar_t* title, int width, int height);

protected:
    virtual void onCreate() = 0;
    virtual void onCommand(int id, int code) = 0;
    void close(bool accepted);

    HWND hwnd_ = nullptr;

private:
    static LRESULT CALLBACK proc(HWND h, UINT msg, WPARAM wp, LPARAM lp);
    bool done_ = false;
    bool accepted_ = false;
};
