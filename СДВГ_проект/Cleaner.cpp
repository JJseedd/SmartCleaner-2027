#include "Cleaner.h"
#include <iomanip>
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <filesystem>
#include <set>
#include <sstream>
using namespace std;

void Table_print(const vector<FileItem>& files) {
	if (files.empty()) {
		cout << "This files is not open! Try again! :)";
		return;
	}

	else {

		cout << left << setw(5) << "ID" << left << setw(15) << "Name" << left << setw(6) << "ext" << right << setw(10) << "Size(KB)" << right << setw(12) 
			<< "Age(days)" << "      " << left << setw(30) << "Path" << endl;
		cout << string(90, '-') << endl;

		long long total_bytes = 0;

		for (int i = 0; i < files.size(); i++) {
			string short_name = files[i].name;
			if (short_name.size() > 14) {
				short_name = short_name.substr(0, 11) + "...";
			}
			cout << left << setw(5) << i + 1 << left << setw(15) << short_name << left << setw(6) << files[i].ext << right << setw(10) << fixed << setprecision(2) <<
				files[i].size_bytes / 1024.0 << right << setw(12) << files[i].days_old << "      " << left << setw(30) << files[i].path << endl;
			total_bytes += files[i].size_bytes;
		}
		cout << "Total size (KB): " << fixed << setprecision(2) << total_bytes / 1024.0 << endl;
	}

}

void Stats_print(const vector<FileItem>& files) {
	map<string, int> by_ext;
	map<string, long long> size_by_ext;

	for (const auto& item : files) {
		by_ext[item.ext]++;
		size_by_ext[item.ext] += item.size_bytes;
	}

	for (const auto& pair : by_ext) {
		cout << "EXT: " << pair.first << " Amount: " << pair.second << " Weight: " << fixed << setprecision(2) << size_by_ext[pair.first] / 1024.0 << " KB" << endl;
	}
}

void Clean_files(const vector<FileItem>& files, bool dry_run) {
	if (files.empty()) {
		cout << "Nothing to clean!" << endl;
		return;
	}

	long long freed = 0;

	for (const auto& a : files) {
		if (dry_run) {
			cout << "[DRY RUN] Would delete: " << a.path << endl;
			freed += a.size_bytes;
		}
		else {
			error_code ec;
			if (filesystem::exists(a.path, ec) && filesystem::remove(a.path, ec)) {
				cout << "[DELETED] " << a.path << endl;
				freed += a.size_bytes;
			}
			else {
				cout << "[ERROR] Failed to delete: " << a.path << endl;
			}
		}
	}

	cout << "New space (KB): " << fixed << setprecision(2) << freed / 1024.0 << "\n";

}

vector<FileItem> Selecter(const std::vector<FileItem>& files) {
	vector < FileItem> selected;
	if (files.empty()) return selected;

	cout << "\nEnter number of files, when you want to delete (or 0 to delete ALL): ";
	string line;
	getline(cin >> ws, line);

	istringstream stream(line);
	set<int> choose;
	int id;

	while (stream >> id) {
		if (id == 0) {
			return files;
		}
		if (id >= 1 && id <= static_cast<int>(files.size())) {
			choose.insert(id);
		}
		else {
			cout << "[WARNING] Invalid ID: " << id << endl;
		}
	}

	for (int i = 0; i < files.size(); i++) {
		if (choose.count(i + 1)) {
			selected.push_back(files[i]);
		}
	}

	return selected;
}