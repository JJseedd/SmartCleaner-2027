#include "Cleaner.h"
#include <iostream>
#include "FileItem.h"
#include "Scanner.h"

#ifdef _WIN32
#include <Windows.h>
#endif

using namespace std;

int main() {

#ifdef _WIN32
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
#endif

	string target;
	cout << "Enter folder to scan: ";
	getline(cin, target);

	auto files = scan_directory(target);
	if (files.empty()) {
		cout << "Folder is empty or not found.\n";
		return 0;
	}

	int sf = 1;
	cout << "Sort by: 1 - Size, 2 - Age(days): ";
	cin >> sf;
	sort_files(files, sf == 1);

	cout << "\n--- FOUND FILES ---\n";
	Table_print(files);

	cout << "\n--- EXTENSION STATS ---\n";
	Stats_print(files);

	auto target_files = Selecter(files);
	if (target_files.empty()) {
		cout << "No valid filed selected!\n";
		return 0;
	}

	cout << "\n--- PREVIEW (DRY RUN) ---\n";
	Clean_files(target_files, true);

	char con = 'n';
	cout << "\nDelete this files now? (Y / N)\n";
	cin >> con;

	if (con == 'Y' || con == 'y') {
		Clean_files(target_files, false);
	}
	else {
		cout << "Your files is not deleted, come back now!\n";
	}

	return 0;
}