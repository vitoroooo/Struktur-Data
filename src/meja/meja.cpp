#include "reservasi.h"
#include <iostream>

using namespace std;

void createListMeja(ListMeja& listMeja) {
    listMeja.first = nullptr;
}

adrMeja alokasiMeja(const Meja& data) {
    adrMeja meja = new ElmMeja;
    meja->info = data;
    meja->info.statusTersedia = true;
    meja->next = nullptr;
    return meja;
}

adrMeja findMeja(const ListMeja& listMeja, const string& idMeja) {
    adrMeja sekarang = listMeja.first;
    while (sekarang != nullptr) {
        if (sekarang->info.idMeja == idMeja) {
            return sekarang;
        }
        sekarang = sekarang->next;
    }
    return nullptr;
}

bool insertMeja(ListMeja& listMeja, adrMeja meja) {
    if (meja == nullptr || findMeja(listMeja, meja->info.idMeja) != nullptr) {
        return false;
    }
    if (listMeja.first == nullptr) {
        listMeja.first = meja;
        return true;
    }
    adrMeja sekarang = listMeja.first;
    while (sekarang->next != nullptr) {
        sekarang = sekarang->next;
    }
    sekarang->next = meja;
    return true;
}

bool deleteMeja(ListMeja& listMeja, ListRelasi& listRelasi, const string& idMeja) {
    adrMeja sebelum = nullptr;
    adrMeja sekarang = listMeja.first;
    while (sekarang != nullptr && sekarang->info.idMeja != idMeja) {
        sebelum = sekarang;
        sekarang = sekarang->next;
    }
    if (sekarang == nullptr) {
        return false;
    }
    deleteRelasiByMeja(listRelasi, sekarang);
    if (sebelum == nullptr) {
        listMeja.first = sekarang->next;
    } else {
        sebelum->next = sekarang->next;
    }
    delete sekarang;
    return true;
}

void showAllMeja(const ListMeja& listMeja) {
    if (listMeja.first == nullptr) {
        cout << "Daftar meja masih kosong.\n";
        return;
    }
    int nomor = 1;
    adrMeja sekarang = listMeja.first;
    while (sekarang != nullptr) {
        string status = sekarang->info.statusTersedia ? "Tersedia" : "Sudah Dipesan";
        cout << nomor << ". [" << sekarang->info.idMeja << "] "
             << sekarang->info.area << " | Kapasitas: " << sekarang->info.kapasitas
             << " kursi | Status: " << status << "\n";
        sekarang = sekarang->next;
        nomor++;
    }
}

void clearListMeja(ListMeja& listMeja) {
    while (listMeja.first != nullptr) {
        adrMeja hapus = listMeja.first;
        listMeja.first = hapus->next;
        delete hapus;
    }
}
