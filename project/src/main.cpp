// main.cpp — точка входа приложения «Военкомат: учёт личного состава и ВВК».
#include "CsvStorage.h"
#include "MainWindow.h"
#include "PersonnelRepository.h"
#include "Theme.h"

#include <windows.h>
#include <commctrl.h>

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int show) {
    INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);
    Theme::init();

    // Файл данных хранится рядом с исполняемым файлом.
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring dir(exe);
    dir = dir.substr(0, dir.find_last_of(L"\\/") + 1);
    CsvStorage storage(dir + L"personnel.csv");

    PersonnelRepository repo;
    std::vector<Conscript> items;
    if (!storage.load(items)) {
        DWORD attr = GetFileAttributesW(storage.path().c_str());
        if (attr != INVALID_FILE_ATTRIBUTES) {
            MessageBoxW(nullptr, L"Файл данных повреждён. Будет создана новая картотека.",
                        L"Военкомат", MB_OK | MB_ICONWARNING);
        }
        items = CsvStorage::demoData();
    }

    MainWindow window(repo, storage);
    if (!window.create(inst, show)) return 1;
    repo.replaceAll(items);   // Оповещение модели заполнит список и сохранит файл

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    Theme::release();
    return 0;
}
