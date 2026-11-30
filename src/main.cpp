#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>

#include "ui.hpp"
#include "gameLogic.h"
#include "database.h"

using namespace std;

string namaKesulitan(int tingkat) {
    if (tingkat == 1) return "EASY";
    if (tingkat == 2) return "MEDIUM";
    if (tingkat == 3) return "HARD";
    if (tingkat == 4) return "HARDCORE";

    return "";
}

void jalankanPermainan(const Database& database) {
    bool mainLagi = true;

    while (mainLagi) {
        // Memilih tingkat kesulitan
        int tingkat = uiPilihKesulitan();

        if (tingkat == 0) {
            return;
        }

        // Mengambil kata dan kategori secara acak
        string kata;
        string kategori;

        if (!ambilKataAcak(database, kata, kategori)) {
            uiTampilkanPesan("Database kata kosong!");
            return;
        }

        // Mengatur nyawa dan bocoran
        int nyawaMaks = tentukanNyawa(tingkat);
        int nyawa = nyawaMaks;

        int jumlahBocoran = tentukanBocoran(tingkat);

        // Menyiapkan kondisi awal permainan
        string hurufDitebak = buatBocoran(kata, jumlahBocoran);
        string hurufSalah = "";

        int skor = 0;

        bool permainanSelesai = false;
        bool menyerah = false;
        bool menang = false;

        // Perulangan utama permainan
        while (!permainanSelesai && !menyerah) {

            string kataTersembunyi =
                tampilkanKata(kata, hurufDitebak);

            // Menampilkan kondisi permainan
            uiGambarGame(
                kategori,
                namaKesulitan(tingkat),
                kataTersembunyi,
                hurufDitebak,
                hurufSalah,
                nyawa,
                nyawaMaks,
                skor,
                1,
                0
            );

            // Membaca tebakan pemain
            char tebakan = uiBacaTebakan();

            // ESC untuk kembali ke menu
            if (tebakan == '\0') {
                menyerah = true;
                break;
            }

            // Memastikan input berupa huruf
            if (!validasiHuruf(tebakan)) {
                uiTampilkanPesan("Masukkan huruf yang valid!");
                continue;
            }

            tebakan = toupper(static_cast<unsigned char>(tebakan));

            // Memproses tebakan
            int hasil = prosesTebakan(
                kata,
                tebakan,
                hurufDitebak,
                skor,
                nyawa
            );

            if (hasil == -1) {
                uiTampilkanPesan("Huruf tersebut sudah ditebak!");
                continue;
            }

            if (hasil == 1) {
                uiTampilkanPesan("Tebakan benar! +10 poin");
            }
            else if (hasil == 0) {
                hurufSalah += tebakan;
                uiTampilkanPesan("Tebakan salah! -5 poin");
            }

            // Memeriksa kemenangan
            if (cekMenang(kata, hurufDitebak)) {
                menang = true;
                permainanSelesai = true;
            }

            // Memeriksa kekalahan
            else if (cekKalah(nyawa)) {
                menang = false;
                permainanSelesai = true;
            }
        }

        // Jika pemain memilih ESC, kembali ke menu
        if (menyerah) {
            mainLagi = false;
            continue;
        }

        // Menampilkan hasil akhir
        if (permainanSelesai) {
            uiGameOver(menang, skor, kata);
            mainLagi = uiGameOver(menang, skor, kata);
        }
    }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    // Memuat database sebelum memulai UI
    Database database;

    if (!loadDatabase("kata.txt", database)) {
        cout << "Gagal memuat database kata!\n";
        return 1;
    }

    uiMulai();

    bool berjalan = true;

    while (berjalan) {
        int pilihan = uiMenuUtama();

        if (pilihan == 0) {
            jalankanPermainan(database);
        }
        else if (pilihan == 1) {
            string informasi[1] = {
                "Data highscore belum terhubung."
            };

            uiHighscore(informasi, 1);
        }
        else {
            berjalan = false;
        }
    }

    uiSelesai();

    return 0;
}
