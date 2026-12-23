#pragma once
#include <vector>
#include "FileItem.h"

void Table_print(const std::vector<FileItem>& files);

void Stats_print(const std::vector<FileItem>& files);

void Clean_files(const std::vector<FileItem>& files, bool dry_run);

std::vector<FileItem> Selecter(const std::vector<FileItem>& files);