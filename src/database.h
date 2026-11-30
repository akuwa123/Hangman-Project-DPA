#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>
#include <map>

using Database = std::map<std::string, std::vector<std::string>>;

bool loadDatabase(const std::string& namaFile, Database& data);

bool ambilKataAcak(
    const Database& data,
    std::string& kata,
    std::string& kategori
);

#endif