#include "reservasi.h"
#include <iostream>

using namespace std;

void createListPelanggan(ListPelanggan& listPelanggan) {
    listPelanggan.first = nullptr;
}

adrPelanggan alokasiPelanggan(const Pelanggan& data) {
    adrPelanggan pelanggan = new ElmPelanggan;
    pelanggan->info = data;
    pelanggan->next = nullptr;
    return pelanggan;
}

adrPelanggan findPelanggan(const ListPelanggan& listPelanggan, const string& idPelanggan) {
    adrPelanggan sekarang = listPelanggan.first;
    while (sekarang != nullptr) {
        if (sekarang->info.idPelanggan == idPelanggan) {
            return sekarang;
        }
        sekarang = sekarang->next;
    }
    return nullptr;
}

bool insertPelanggan(ListPelanggan& listPelanggan, adrPelanggan pelanggan) {
    if (pelanggan == nullptr || findPelanggan(listPelanggan, pelanggan->info.idPelanggan) != nullptr) {
        return false;
    }
    if (listPelanggan.first == nullptr) {
        listPelanggan.first = pelanggan;
        return true;
    }
    adrPelanggan sekarang = listPelanggan.first;
    while (sekarang->next != nullptr) {
        sekarang = sekarang->next;
    }
    sekarang->next = pelanggan;
    return true;
}

bool deletePelanggan(ListPelanggan& listPelanggan, ListRelasi& listRelasi, const string& idPelanggan) {
    adrPelanggan sebelum = nullptr;
    adrPelanggan sekarang = listPelanggan.first;
    while (sekarang != nullptr && sekarang->info.idPelanggan != idPelanggan) {
        sebelum = sekarang;
        sekarang = sekarang->next;
    }
    if (sekarang == nullptr) {
        return false;
    }
    deleteRelasiByPelanggan(listRelasi, sekarang);
    if (sebelum == nullptr) {
        listPelanggan.first = sekarang->next;
    } else {
        sebelum->next = sekarang->next;
    }
    delete sekarang;
    return true;
}

void showAllPelanggan(const ListPelanggan& listPelanggan) {
    if (listPelanggan.first == nullptr) {
        cout << "Daftar pelanggan masih kosong.\n";
        return;
    }
    int nomor = 1;
    adrPelanggan sekarang = listPelanggan.first;
    while (sekarang != nullptr) {
        cout << nomor << ". [" << sekarang->info.idPelanggan << "] "
             << sekarang->info.nama << " | Telp: " << sekarang->info.noTelepon
             << " | Member: " << sekarang->info.tipeMember << "\n";
        sekarang = sekarang->next;
        nomor++;
    }
}

void clearListPelanggan(ListPelanggan& listPelanggan) {
    while (listPelanggan.first != nullptr) {
        adrPelanggan hapus = listPelanggan.first;
        listPelanggan.first = hapus->next;
        delete hapus;
    }
}
