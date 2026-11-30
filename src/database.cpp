
#include "database.h"

bool loadDatabase(string kata.txt, Database &data) {
    ifstream file(kata.txt);

    if (!file.is_open()) {
        cout << "Database tidak ditemukan!\n";
        return false;
    }

    string baris;
    string kategori = "";

    while (getline(file, baris)) {

        if (baris.empty()) {
            continue;
        }

        // Membaca nama kategori
        if (baris[0] == '[' && baris.back() == ']') {
            kategori = baris.substr(1, baris.length() - 2);
            data[kategori];
        }

        // Membaca kata
        else if (!kategori.empty()) {
            data[kategori].push_back(baris);
        }
    }

    file.close();
    return true;
}
