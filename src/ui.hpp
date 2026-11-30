#ifndef UI_HPP
#define UI_HPP

#include <string>

void uiMulai();
void uiSelesai();

int uiMenuUtama();                  
int uiPilihKesulitan();             
int uiPilihKategori(std::string daftar[], int jumlah);  

char uiBacaTebakan();              
void uiGambarGame(std::string kategori, std::string tingkat, std::string kataTersembunyi,
                  std::string hurufDitebak, std::string hurufSalah,
                  int nyawa, int nyawaMaks, int skor, int kataKe, int streak);
void uiTampilkanPesan(std::string pesan);

bool uiGameOver(bool menang, int skor, std::string kata);  
void uiHighscore(std::string baris[], int jumlah);
#endif