// CsvStorage.h — сохранение и загрузка картотеки в файл CSV (UTF-8).
#pragma once

#include "Models.h"

class CsvStorage {
public:
    explicit CsvStorage(std::wstring path) : path_(std::move(path)) {}

    bool load(std::vector<Conscript>& out) const;   // false — файл отсутствует или повреждён
    bool save(const std::vector<Conscript>& items) const;
    const std::wstring& path() const { return path_; }

    // Демонстрационные записи для первого запуска.
    static std::vector<Conscript> demoData();

private:
    std::wstring path_;
};
