#include "reservasi.h"
#include <iostream>

using namespace std;

static bool karakterSpasi(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

static string hapusSpasiPinggir(const string& teks) {
    size_t awal = 0;
    while (awal < teks.size() && karakterSpasi(teks[awal])) {
        awal++;
    }
    if (awal == teks.size()) {
        return "";
    }
    size_t akhir = teks.size() - 1;
    while (akhir > awal && karakterSpasi(teks[akhir])) {
        akhir--;
    }
    return teks.substr(awal, akhir - awal + 1);
}

bool semuaAngka(const string& teks) {
    if (teks.empty()) {
        return false;
    }
    for (char ch : teks) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

int ubahKeAngka(const string& teks) {
    int nilai = 0;
    for (char ch : teks) {
        nilai = nilai * 10 + (ch - '0');
    }
    return nilai;
}

bool bacaTeks(const string& label, string& hasil) {
    while (true) {
        cout << label;
        string baris;
        if (!getline(cin, baris)) {
            return false;
        }
        string bersih = hapusSpasiPinggir(baris);
        if (!bersih.empty()) {
            hasil = bersih;
            return true;
        }
        cout << "Input tidak boleh kosong. Silakan ulangi.\n";
    }
}

bool bacaAngka(const string& label, int minNilai, int maxNilai, int& hasil) {
    while (true) {
        string teks;
        if (!bacaTeks(label, teks)) {
            return false;
        }
        if (semuaAngka(teks) && teks.size() <= 9) {
            int nilai = ubahKeAngka(teks);
            if (nilai >= minNilai && nilai <= maxNilai) {
                hasil = nilai;
                return true;
            }
        }
        cout << "Masukkan angka antara " << minNilai << " sampai " << maxNilai << ".\n";
    }
}
