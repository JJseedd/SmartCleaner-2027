#ifndef	FILEITEM_H
#define	FILEITEM_H

#include <string>

struct FileItem {
	std::string path;
	std::string name;
	std::string ext;
	long long size_bytes = 0;
	long long days_old = 0;
};

#endif
