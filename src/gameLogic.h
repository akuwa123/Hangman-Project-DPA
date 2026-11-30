
#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include <string>

int tentukanNyawa(int tingkatKesulitan);
int tentukanBocoran(int tingkatKesulitan);

#include <string>


bool hurufAda(std::string kata, char tebakan);


std::string tampilkanKata(std::string kata, std::string hurufBenar);


bool hurufSudahDitebak(std::string hurufDitebak, char tebakan);


int hitungSkor(int skor, bool tebakanBenar);
int kurangiNyawa(int nyawa);


int prosesTebakan(
    std::string kata,
    char tebakan,
    std::string &hurufDitebak,
    int &skor,
    int &nyawa
);



bool cekMenang(std::string kata, std::string hurufDitebak);




bool cekKalah(int nyawa);



bool validasiHuruf(char tebakan);



std::string buatBocoran(std::string kata, int jumlahBocoran);

#endif