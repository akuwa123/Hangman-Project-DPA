#include "database.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <cctype>

using namespace std;

string rapikanBaris(string baris) {
    // Mengambil isi di antara tanda | jika format file berupa tabel
    size_t awal = baris.find('|');
    size_t akhir = baris.rfind('|');

    if (awal != string::npos && akhir != string::npos && akhir > awal) {
        baris = baris.substr(awal + 1, akhir - awal - 1);
    }

    // Menghapus spasi di awal dan akhir
    size_t posisi = baris.find_first_not_of(" \t\r");

    if (posisi == string::npos) {
        return "";
    }

    baris = baris.substr(posisi);

    posisi = baris.find_last_not_of(" \t\r");

    baris = baris.substr(0, posisi + 1);

    return baris;
}

bool loadDatabase(const string& namaFile, Database& data) {
    ifstream file(namaFile);

    if (!file.is_open()) {
        cout << "Database tidak ditemukan!\n";
        return false;
    }

    data.clear();

    string baris;
    string kategori = "";

    while (getline(file, baris)) {
        baris = rapikanBaris(baris);

        if (baris.empty() || baris == "<br>") {
            continue;
        }

        // Mengabaikan garis pemisah tabel Markdown
        bool garisPemisah = true;

        for (char c : baris) {
            if (c != '-' && c != ':' && c != ' ') {
                garisPemisah = false;
                break;
            }
        }

        if (garisPemisah) {
            continue;
        }

        // Mengubah seluruh huruf menjadi kapital
        for (char& c : baris) {
            c = toupper(static_cast<unsigned char>(c));
        }

        // Membaca kategori
        if (baris.front() == '[' && baris.back() == ']') {
            kategori = baris.substr(1, baris.length() - 2);
            data[kategori];
        }
        // Membaca kata
        else if (!kategori.empty()) {
            data[kategori].push_back(baris);
        }
    }

    file.close();

    return !data.empty();
}

bool ambilKataAcak(
    const Database& data,
    string& kata,
    string& kategori
) {
    vector<pair<string, string>> daftar;

    for (const auto& kelompok : data) {
        for (const string& isi : kelompok.second) {
            daftar.push_back({isi, kelompok.first});
        }
    }

    if (daftar.empty()) {
        return false;
    }

    int indeks = rand() % daftar.size();

    kata = daftar[indeks].first;
    kategori = daftar[indeks].second;

    return true;
}