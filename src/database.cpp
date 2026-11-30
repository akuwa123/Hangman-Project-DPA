
#include "game_logic.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cctype>

// Mengambil kata secara acak
string pilihKata(vector<string> daftarKata) {
    if (daftarKata.empty()) {
        return "";
    }

    int acak = rand() % daftarKata.size();

    return daftarKata[acak];
}

// Mengubah huruf menjadi kapital
string ubahKapital(string teks) {
    transform(teks.begin(), teks.end(), teks.begin(),
        [](unsigned char c) {
            return toupper(c);
        });

    return teks;
}

// Memeriksa jawaban
bool cekJawaban(string jawaban, string kataAsli) {
    return ubahKapital(jawaban) == ubahKapital(kataAsli);
}

// Menyembunyikan seluruh huruf
string sembunyikanKata(string kata) {
    string hasil = "";

    for (int i = 0; i < kata.length(); i++) {
        hasil += "_ ";
    }

    return hasil;
}
