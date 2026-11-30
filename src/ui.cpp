#include <curses.h>
#include <string>
#include "ui.hpp"

using namespace std;

const int WARNA_JUDUL   = 1;
const int WARNA_HIJAU   = 2;
const int WARNA_MERAH   = 3;
const int WARNA_KUNING  = 4;
const int WARNA_BIRU    = 5;
const int WARNA_MAGENTA = 6;
const int WARNA_PUTIH  

bool adaHuruf(string teks, char c) {
    for (int i = 0; i < (int)teks.length(); i++) {
        if (teks[i] == c) {
            return true;
        }
    }
    return false;
}

string pakaiSpasi(string teks) {
    string hasil = "";
    for (int i = 0; i < (int)teks.length(); i++) {
        hasil += teks[i];
        if (i < (int)teks.length() - 1) {
            hasil += ' ';
        }
    }
    return hasil;
}

bool adalahEnter(int tombol) {
    return tombol == '\n' || tombol == '\r' || tombol == KEY_ENTER;
}


void gambarTiang(int salah, int nyawaMaks) {

    int tahap = 0;
    if (nyawaMaks > 0) {
        tahap = salah * 6 / nyawaMaks;
    }


    mvprintw(2, 2, "  +---+");
    mvprintw(3, 2, "  |   |");
    mvprintw(4, 2, "  |");
    mvprintw(5, 2, "  |");
    mvprintw(6, 2, "  |");
    mvprintw(7, 2, "=========");


    if (tahap >= 1) mvprintw(4, 2, "  |   O");
    if (tahap >= 2) mvprintw(5, 2, "  |   |");
    if (tahap >= 3) mvprintw(5, 2, "  |  /|");
    if (tahap >= 4) mvprintw(5, 2, "  |  /|\\");
    if (tahap >= 5) mvprintw(6, 2, "  |  /");
    if (tahap >= 6) mvprintw(6, 2, "  |  / \\");
}


void gambarKeyboard(string hurufSalah, string hurufDitebak) {
    char c = 'A';
    for (int i = 0; i < 26; i++) {
        int warna = WARNA_PUTIH;
        if (adaHuruf(hurufSalah, c)) {
            warna = WARNA_MERAH;
        } else if (adaHuruf(hurufDitebak, c)) {
            warna = WARNA_HIJAU;
        }

        attron(COLOR_PAIR(warna));
        mvprintw(14, 4 + i * 2, "%c", c);
        attroff(COLOR_PAIR(warna));

        c++;
    }
}

int pilihMenu(string judul, string info, string pilihan[], int jumlah) {
    int terpilih = 0;

    while (true) {
        erase();

        attron(COLOR_PAIR(WARNA_JUDUL));
        mvprintw(2, 10, "%s", judul.c_str());
        attroff(COLOR_PAIR(WARNA_JUDUL));

        if (info != "") {
            mvprintw(4, 10, "%s", info.c_str());
        }

        for (int i = 0; i < jumlah; i++) {
            if (i == terpilih) {
                attron(A_REVERSE);
                mvprintw(6 + i, 10, "> %s", pilihan[i].c_str());
                attroff(A_REVERSE);
            } else {
                mvprintw(6 + i, 10, "  %s", pilihan[i].c_str());
            }
        }

        mvprintw(22, 2, "[Panah atas/bawah] Navigasi   [Enter] Pilih   [ESC] Kembali");
        refresh();

        int tombol = getch();

        if (tombol == KEY_UP && terpilih > 0) {
            terpilih--;
        } else if (tombol == KEY_DOWN && terpilih < jumlah - 1) {
            terpilih++;
        } else if (adalahEnter(tombol)) {
            return terpilih;
        } else if (tombol == 27) {   
            return -1;
        }
    }
}



void uiMulai() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    start_color();
    init_pair(WARNA_JUDUL,   COLOR_CYAN,    COLOR_BLACK);
    init_pair(WARNA_HIJAU,   COLOR_GREEN,   COLOR_BLACK);
    init_pair(WARNA_MERAH,   COLOR_RED,     COLOR_BLACK);
    init_pair(WARNA_KUNING,  COLOR_YELLOW,  COLOR_BLACK);
    init_pair(WARNA_BIRU,    COLOR_BLUE,    COLOR_BLACK);
    init_pair(WARNA_MAGENTA, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(WARNA_PUTIH,   COLOR_WHITE,   COLOR_BLACK);
}

void uiSelesai() {
    endwin();
}

int uiMenuUtama() {
    string pilihan[3] = {"Mulai Permainan", "Highscore", "Keluar"};

    int hasil = pilihMenu("== HANGMAN ==", "Terminal Word Guessing Game", pilihan, 3);

    if (hasil == -1) {
        return 2;   
    }
    return hasil;
}


int uiPilihKesulitan() {
    string nama[4] = {"Mudah", "Sedang", "Sulit", "Hardcore"};
    string keterangan[4] = {
        "6 nyawa | 2 huruf petunjuk",
        "6 nyawa | 1 huruf petunjuk",
        "4 nyawa | tanpa petunjuk",
        "1 nyawa | tanpa petunjuk"
    };

    int terpilih = 0;

    while (true) {
        erase();

        attron(COLOR_PAIR(WARNA_JUDUL));
        mvprintw(2, 10, "== TINGKAT KESULITAN ==");
        attroff(COLOR_PAIR(WARNA_JUDUL));

        for (int i = 0; i < 4; i++) {
            int baris = 5 + i * 2;

            if (i == terpilih) {
                attron(A_REVERSE);
                mvprintw(baris, 10, "> %-9s - %s", nama[i].c_str(), keterangan[i].c_str());
                attroff(A_REVERSE);
            } else {
                mvprintw(baris, 10, "  %-9s - %s", nama[i].c_str(), keterangan[i].c_str());
            }
        }

        mvprintw(22, 2, "[Panah atas/bawah] Navigasi   [Enter] Pilih   [ESC] Kembali");
        refresh();

        int tombol = getch();

        if (tombol == KEY_UP && terpilih > 0) {
            terpilih--;
        } else if (tombol == KEY_DOWN && terpilih < 3) {
            terpilih++;
        } else if (adalahEnter(tombol)) {
            return terpilih + 1;   
        } else if (tombol == 27) {
            return 0;             
        }
    }
}

int uiPilihKategori(string daftar[], int jumlah) {
    return pilihMenu("== PILIH KATEGORI ==", "", daftar, jumlah);
}

char uiBacaTebakan() {
    while (true) {
        int tombol = getch();

        if (tombol == 27) {
            return '\0';                 
        }
        if (tombol >= 'a' && tombol <= 'z') {
            return (char)(tombol - 32);  
        }
        if (tombol >= 'A' && tombol <= 'Z') {
            return (char)tombol;
        }
        
    }
}

void uiGambarGame(string kategori, string tingkat, string kataTersembunyi,
                  string hurufDitebak, string hurufSalah,
                  int nyawa, int nyawaMaks, int skor, int kataKe, int streak) {
    erase();

    attron(COLOR_PAIR(WARNA_JUDUL));
    mvprintw(0, 2, "== HANGMAN ==");
    attroff(COLOR_PAIR(WARNA_JUDUL));

    attron(COLOR_PAIR(WARNA_BIRU));
    mvprintw(0, 20, "Kategori: %s", kategori.c_str());
    attroff(COLOR_PAIR(WARNA_BIRU));

    attron(COLOR_PAIR(WARNA_MAGENTA));
    mvprintw(0, 60, "[%s]", tingkat.c_str());
    attroff(COLOR_PAIR(WARNA_MAGENTA));

    gambarTiang(nyawaMaks - nyawa, nyawaMaks);

    attron(COLOR_PAIR(WARNA_HIJAU));
    mvprintw(2, 20, "Sisa Kesempatan: %d/%d", nyawa, nyawaMaks);
    mvprintw(5, 20, "Skor   : %d", skor);
    mvprintw(6, 20, "Kata ke: %d   Streak: %d", kataKe, streak);
    attroff(COLOR_PAIR(WARNA_HIJAU));

    attron(COLOR_PAIR(WARNA_MERAH));
    mvprintw(3, 20, "Huruf salah: %s", pakaiSpasi(hurufSalah).c_str());
    attroff(COLOR_PAIR(WARNA_MERAH));

    mvprintw(11, 4, "%s", pakaiSpasi(kataTersembunyi).c_str());

    gambarKeyboard(hurufSalah, hurufDitebak);

    mvprintw(16, 2, ">> Tebak hurufnya! Ketik A-Z.");
    mvprintw(22, 2, "[A-Z] Tebak huruf   [ESC] Selesai & keluar sesi");

    refresh();
}

void uiTampilkanPesan(string pesan) {
    move(18, 2);
    clrtoeol();

    attron(COLOR_PAIR(WARNA_KUNING));
    mvprintw(18, 2, "%s", pesan.c_str());
    attroff(COLOR_PAIR(WARNA_KUNING));

    refresh();
}

bool uiGameOver(bool menang, int skor, string kata) {
    int terpilih = 0;

    while (true) {
        erase();

        if (menang) {
            attron(COLOR_PAIR(WARNA_HIJAU));
            mvprintw(2, 10, "=== KAMU MENANG! ===");
            attroff(COLOR_PAIR(WARNA_HIJAU));
        } else {
            attron(COLOR_PAIR(WARNA_MERAH));
            mvprintw(2, 10, "=== KAMU KALAH! ===");
            attroff(COLOR_PAIR(WARNA_MERAH));
        }

        mvprintw(4, 10, "Skor akhir: %d", skor);
        mvprintw(5, 10, "Kata: %s", kata.c_str());

        if (terpilih == 0) {
            attron(A_REVERSE);
            mvprintw(7, 10, "> Main lagi");
            attroff(A_REVERSE);
        } else {
            mvprintw(7, 10, "  Main lagi");
        }

        if (terpilih == 1) {
            attron(A_REVERSE);
            mvprintw(8, 10, "> Kembali ke menu");
            attroff(A_REVERSE);
        } else {
            mvprintw(8, 10, "  Kembali ke menu");
        }

        mvprintw(22, 2, "[Panah atas/bawah] Navigasi   [Enter] Pilih");
        refresh();

        int tombol = getch();

        if (tombol == KEY_UP && terpilih > 0) {
            terpilih--;
        } else if (tombol == KEY_DOWN && terpilih < 1) {
            terpilih++;
        } else if (adalahEnter(tombol)) {
            return terpilih == 0;   
        } else if (tombol == 27) {
            return false;          
        }
    }
}

void uiHighscore(string baris[], int jumlah) {
    erase();

    attron(COLOR_PAIR(WARNA_JUDUL));
    mvprintw(2, 10, "== HIGHSCORE ==");
    attroff(COLOR_PAIR(WARNA_JUDUL));

    for (int i = 0; i < jumlah; i++) {
        mvprintw(4 + i, 10, "%s", baris[i].c_str());
    }

    mvprintw(22, 2, "[Tombol apa saja] Kembali");
    refresh();

    getch();  
}