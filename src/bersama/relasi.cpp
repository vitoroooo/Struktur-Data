#include "reservasi.h"
#include <iostream>

using namespace std;

void createListRelasi(ListRelasi& listRelasi) {
    listRelasi.first = nullptr;
}

adrRelasi alokasiRelasi(const InfoRelasi& info, adrMeja parent, adrPelanggan child) {
    adrRelasi relasi = new ElmRelasi;
    relasi->info = info;
    relasi->parent = parent;
    relasi->child = child;
    relasi->next = nullptr;
    return relasi;
}

void deleteRelasiByMeja(ListRelasi& listRelasi, adrMeja meja) {
    adrRelasi sebelum = nullptr;
    adrRelasi sekarang = listRelasi.first;
    while (sekarang != nullptr) {
        if (sekarang->parent == meja) {
            adrRelasi hapus = sekarang;
            if (sebelum == nullptr) {
                listRelasi.first = sekarang->next;
            } else {
                sebelum->next = sekarang->next;
            }
            sekarang = sekarang->next;
            delete hapus;
        } else {
            sebelum = sekarang;
            sekarang = sekarang->next;
        }
    }
}

void deleteRelasiByPelanggan(ListRelasi& listRelasi, adrPelanggan pelanggan) {
    adrRelasi sebelum = nullptr;
    adrRelasi sekarang = listRelasi.first;
    while (sekarang != nullptr) {
        if (sekarang->child == pelanggan) {
            adrRelasi hapus = sekarang;
            adrMeja mejaTerkait = hapus->parent;
            if (sebelum == nullptr) {
                listRelasi.first = sekarang->next;
            } else {
                sebelum->next = sekarang->next;
            }
            sekarang = sekarang->next;
            delete hapus;
            mejaTerkait->info.statusTersedia = (countPelangganDariMeja(listRelasi, mejaTerkait) == 0);
        } else {
            sebelum = sekarang;
            sekarang = sekarang->next;
        }
    }
}

void clearListRelasi(ListRelasi& listRelasi) {
    while (listRelasi.first != nullptr) {
        adrRelasi hapus = listRelasi.first;
        listRelasi.first = hapus->next;
        delete hapus;
    }
}

string buatIdRelasi(const ListRelasi& listRelasi) {
    int terbesar = 0;
    adrRelasi sekarang = listRelasi.first;
    while (sekarang != nullptr) {
        string id = sekarang->info.idRelasi;
        if (id.size() > 1 && semuaAngka(id.substr(1))) {
            int nomor = ubahKeAngka(id.substr(1));
            if (nomor > terbesar) {
                terbesar = nomor;
            }
        }
        sekarang = sekarang->next;
    }
    return "R" + to_string(terbesar + 1);
}

void tampilInfoRelasi(const InfoRelasi& info) {
    cout << "Reservasi " << info.idRelasi << " | " << info.tanggal << " " << info.jam
         << " | " << info.jumlahTamu << " tamu | Status: " << info.statusReservasi << "\n";
}
