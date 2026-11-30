
#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

string pilihKata(vector<string> daftarKata);

bool cekJawaban(string jawaban, string kataAsli);

string sembunyikanKata(string kata);

#endif
