#include "reservasi.h"
#include <iostream>

using namespace std;

int countPelangganDariMeja(const ListRelasi& listRelasi, adrMeja meja) {
    int jumlah = 0;
    adrRelasi sekarang = listRelasi.first;
    while (sekarang != nullptr) {
        if (sekarang->parent == meja) {
            jumlah++;
        }
        sekarang = sekarang->next;
    }
    return jumlah;
}

int countMejaTanpaReservasi(const ListMeja& listMeja, const ListRelasi& listRelasi) {
    int jumlah = 0;
    adrMeja sekarang = listMeja.first;
    while (sekarang != nullptr) {
        if (countPelangganDariMeja(listRelasi, sekarang) == 0) {
            jumlah++;
        }
        sekarang = sekarang->next;
    }
    return jumlah;
}

static void tampilDaftarPelanggan(const ListRelasi& listRelasi, adrMeja meja, bool denganInfo) {
    int nomor = 1;
    adrRelasi sekarang = listRelasi.first;
    while (sekarang != nullptr) {
        if (sekarang->parent == meja) {
            Pelanggan data = sekarang->child->info;
            cout << "  " << nomor << ". [" << data.idPelanggan << "] "
                 << data.nama << " | Telp: " << data.noTelepon
                 << " | Member: " << data.tipeMember << "\n";
            if (denganInfo) {
                cout << "     ";
                tampilInfoRelasi(sekarang->info);
            }
            nomor++;
        }
        sekarang = sekarang->next;
    }
    if (nomor == 1) {
        cout << "  (belum ada pelanggan)\n";
    }
}

void showPelangganDariMeja(const ListRelasi& listRelasi, adrMeja meja) {
    tampilDaftarPelanggan(listRelasi, meja, false);
}

void showMejaDenganPelanggan(const ListMeja& listMeja, const ListRelasi& listRelasi) {
    if (listMeja.first == nullptr) {
        cout << "Daftar meja masih kosong.\n";
        return;
    }
    adrMeja sekarang = listMeja.first;
    while (sekarang != nullptr) {
        cout << "Meja [" << sekarang->info.idMeja << "] " << sekarang->info.area
             << " | Kapasitas: " << sekarang->info.kapasitas << " kursi\n";
        tampilDaftarPelanggan(listRelasi, sekarang, true);
        sekarang = sekarang->next;
    }
}
