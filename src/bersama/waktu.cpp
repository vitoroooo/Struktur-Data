#include "reservasi.h"
#include <iostream>

using namespace std;

static int jumlahHari(int tahun, int bulan) {
    if (bulan == 2) {
        bool kabisat = (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
        if (kabisat) {
            return 29;
        }
        return 28;
    }
    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        return 30;
    }
    return 31;
}

static bool tanggalValid(const string& tanggal) {
    if (tanggal.size() != 10 || tanggal[4] != '-' || tanggal[7] != '-') {
        return false;
    }
    string bagianTahun = tanggal.substr(0, 4);
    string bagianBulan = tanggal.substr(5, 2);
    string bagianHari = tanggal.substr(8, 2);
    if (!semuaAngka(bagianTahun) || !semuaAngka(bagianBulan) || !semuaAngka(bagianHari)) {
        return false;
    }
    int tahun = ubahKeAngka(bagianTahun);
    int bulan = ubahKeAngka(bagianBulan);
    int hari = ubahKeAngka(bagianHari);
    return tahun >= 1 && bulan >= 1 && bulan <= 12 && hari >= 1 && hari <= jumlahHari(tahun, bulan);
}

static bool jamValid(const string& jam) {
    if (jam.size() != 5 || jam[2] != ':') {
        return false;
    }
    string bagianJam = jam.substr(0, 2);
    string bagianMenit = jam.substr(3, 2);
    if (!semuaAngka(bagianJam) || !semuaAngka(bagianMenit)) {
        return false;
    }
    int jamAngka = ubahKeAngka(bagianJam);
    int menitAngka = ubahKeAngka(bagianMenit);
    return jamAngka <= 23 && menitAngka <= 59;
}

bool bacaTanggal(const string& label, string& hasil) {
    while (true) {
        if (!bacaTeks(label, hasil)) {
            return false;
        }
        if (tanggalValid(hasil)) {
            return true;
        }
        cout << "Tanggal tidak valid. Gunakan format YYYY-MM-DD, contoh 2026-12-20.\n";
    }
}

bool bacaJam(const string& label, string& hasil) {
    while (true) {
        if (!bacaTeks(label, hasil)) {
            return false;
        }
        if (jamValid(hasil)) {
            return true;
        }
        cout << "Jam tidak valid. Gunakan format HH:MM, contoh 19:00.\n";
    }
}
