
#include "gameLogic.h"
#include <cctype>
#include <cstdlib>


int tentukanNyawa(int tingkatKesulitan) {
    if (tingkatKesulitan == 1) {
        return 6;
    }
    else if (tingkatKesulitan == 2) {
        return 6;
    }
    else if (tingkatKesulitan == 3) {
        return 4;
    }
    else if (tingkatKesulitan == 4) {
        return 1;
    }
    else {
        return 0;
    }
}

int tentukanBocoran(int tingkatKesulitan) {
    if (tingkatKesulitan == 1) {
        return 2;
    }
    else if (tingkatKesulitan == 2) {
        return 1;
    }
    else {
        return 0;
    }
} 



bool hurufAda(std::string kata, char tebakan) {
    for (int i = 0; i < kata.length(); i++) {
        if (kata[i] == tebakan) {
            return true;
        }
    }

    return false;
}



std::string tampilkanKata(std::string kata, std::string hurufBenar) {
    std::string hasil = "";

    for (int i = 0; i < kata.length(); i++) {
        if (hurufAda(hurufBenar, kata[i])) {
            hasil += kata[i];
        } else {
            hasil += '_';
        }
    }

    return hasil;
}



bool hurufSudahDitebak(std::string hurufDitebak, char tebakan) {
    return hurufAda(hurufDitebak, tebakan);
}




int hitungSkor(int skor, bool tebakanBenar) {
    if (tebakanBenar) {
        return skor + 10;
    }
    else {
        if (skor >= 5) {
            return skor - 5;
        }
        else {
            return 0;
        }
    }
}

int kurangiNyawa(int nyawa) {
    if (nyawa > 0) {
        return nyawa - 1;
    }
    else {
        return 0;
    }
}






int prosesTebakan(
    std::string kata,
    char tebakan,
    std::string &hurufDitebak,
    int &skor,
    int &nyawa
) {
    if (hurufSudahDitebak(hurufDitebak, tebakan)) {
        return -1;
    }

    hurufDitebak += tebakan;

    if (hurufAda(kata, tebakan)) {
        skor = hitungSkor(skor, true);
        return 1;
    }
    else {
        skor = hitungSkor(skor, false);
        nyawa = kurangiNyawa(nyawa);
        return 0;
    }
}






bool cekMenang(std::string kata, std::string hurufDitebak) {
    for (int i = 0; i < kata.length(); i++) {
        if (!hurufAda(hurufDitebak, kata[i])) {
            return false;
        }
    }

    return true;
}





bool cekKalah(int nyawa) {
    return nyawa <= 0;
}




bool validasiHuruf(char tebakan) {
    return std::isalpha(static_cast<unsigned char>(tebakan));
}






std::string buatBocoran(std::string kata, int jumlahBocoran) {
    std::string hurufUnik = "";
    std::string hasil = "";

    // Mengumpulkan huruf yang berbeda
    for (int i = 0; i < kata.length(); i++) {
        if (!hurufAda(hurufUnik, kata[i])) {
            hurufUnik += kata[i];
        }
    }

    // Membatasi jumlah bocoran
    while (jumlahBocoran > 0 && hurufUnik.length() > 0) {
        int indeks = rand() % hurufUnik.length();

        hasil += hurufUnik[indeks];

        hurufUnik.erase(indeks, 1);

        jumlahBocoran--;
    }

    return hasil;
}