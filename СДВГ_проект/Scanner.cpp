#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <algorithm>
#include "FileItem.h"
#include "Scanner.h"
using namespace std;
using namespace std::chrono;

// Вспомогательная функция подсчёта дней
static long long calculate_days_old(const filesystem::path& p) {
	error_code ec;

	auto ftime = filesystem::last_write_time(p, ec);
	auto now = filesystem::file_time_type::clock::now();

	if (ec) {
		return 0;
	}

	auto diff = now - ftime;
	long long total_hours = duration_cast<hours>(diff).count();

	return total_hours / 24;
}

// Функция собирает сырой список всех файлов из указанной папки.
vector<FileItem> scan_directory(const string& target_path) {
	vector<FileItem> result;
	error_code ec;

	if (!filesystem::exists(target_path, ec) || !filesystem::is_directory(target_path, ec)) {
		return result;
	}

	for (const auto& temp : filesystem::recursive_directory_iterator(target_path, filesystem::directory_options::skip_permission_denied, ec)) {
		if (!temp.is_regular_file(ec)) continue;
		FileItem item;

		item.path = temp.path().string();
		item.name = temp.path().filename().string();
		item.ext = temp.path().extension().string();
		item.size_bytes = temp.file_size(ec);
		item.days_old = calculate_days_old(temp.path());
		result.push_back(item);
	}
	return result;
}

// Функция определяет, подходит ли файл под заданные критерии поиска
static bool matches_filter(const FileItem& item, const string& ext_filter, const string& name_substr, long long min_size, long long min_days) {
	if (item.size_bytes < min_size) return false;
	if (item.days_old < min_days) return false;
	if (!ext_filter.empty() && item.ext != ext_filter) return false;
	if (!name_substr.empty() && item.name.find(name_substr) == string::npos) return false;
	return true;
}

// Отбирает из списка только нужные файлы (по расширению, части имени, минимальному размеру или возрасту).
vector<FileItem> filter_files(const vector<FileItem>& files, const string& ext_filter, const string& name_substr, long long min_size, long long min_days) {
	vector<FileItem> result;
	for (const auto& item : files) {
		if (matches_filter(item, ext_filter, name_substr, min_size, min_days)) {
			result.push_back(item);
		}
	}
	return result;
}

// Ф-ции - компаратора
static bool compare_by_size(const FileItem& a, const FileItem& b) {
	return a.size_bytes > b.size_bytes;
}

static bool compare_by_age(const FileItem& a, const FileItem& b) {
	return a.days_old > b.days_old;
}

// Расставляет файлы по порядку(например, от самых тяжёлых к лёгким или от самых старых к новым).
void sort_files(std::vector<FileItem>&files, bool by_size) {
	if (by_size) {
		sort(files.begin(), files.end(), compare_by_size);
	}
	else {
		sort(files.begin(), files.end(), compare_by_age);
	}
}