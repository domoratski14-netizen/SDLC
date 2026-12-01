// MainWindow.h — главное окно (представление и контроллер MVC).
#pragma once

#include "CsvStorage.h"
#include "PersonnelRepository.h"
#include "Theme.h"

class MainWindow : public IRepositoryListener {
public:
    MainWindow(PersonnelRepository& repo, CsvStorage& storage);
    bool create(HINSTANCE inst, int show);
    HWND handle() const { return hwnd_; }

    void onRepositoryChanged() override;   // Модель изменилась — обновить список и сохранить

private:
    static LRESULT CALLBACK proc(HWND h, UINT msg, WPARAM wp, LPARAM lp);
    LRESULT handle(UINT msg, WPARAM wp, LPARAM lp);

    void createControls();
    void layout(int width, int height);
    void paintHeader(HDC dc);
    void refreshList();
    void updateButtons();
    void updateDetails();
    int selectedId() const;
    Filter currentFilter() const;

    // Обработчики команд
    void onAdd();
    void onEdit();
    void onDelete();
    void onSendToVvk();
    void onVvk();
    void onAssign();
    void onRemoveFromRegister();
    void onStatistics();

    PersonnelRepository& repo_;
    CsvStorage& storage_;
    HWND hwnd_ = nullptr;
    HWND list_ = nullptr;
    HWND search_ = nullptr;
    HWND categoryFilter_ = nullptr;
    HWND statusFilter_ = nullptr;
    HWND details_ = nullptr;
    HWND counter_ = nullptr;
    HWND labels_[3] = {};
    HWND buttons_[8] = {};
};
