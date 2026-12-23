#ifndef SCANNER_H
#define SCANNER_H

#include <iostream>
#include <vector>
#include <string>
#include "FileItem.h"

// Собирает сырой список всех файлов из указанной папки.
std::vector<FileItem> scan_directory(const std::string& target_path);

//  Отбирает из списка только нужные файлы (по расширению, части имени, минимальному размеру или возрасту).
std::vector<FileItem> filter_files(const std::vector<FileItem>& files, const std::string& ext_filter, const std::string& name_substr, long long min_size, long long min_days);

// Расставляет файлы по порядку (например, от самых тяжёлых к лёгким или от самых старых к новым).
void sort_files(std::vector<FileItem>& files, bool by_size);
#endif
