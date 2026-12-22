#include "reservasi.h"
#include <iostream>

using namespace std;

int countMejaDariPelanggan(const ListRelasi& listRelasi, adrPelanggan pelanggan) {
    int jumlah = 0;
    adrRelasi sekarang = listRelasi.first;
    while (sekarang != nullptr) {
        if (sekarang->child == pelanggan) {
            jumlah++;
        }
        sekarang = sekarang->next;
    }
    return jumlah;
}

int countPelangganTanpaReservasi(const ListPelanggan& listPelanggan, const ListRelasi& listRelasi) {
    int jumlah = 0;
    adrPelanggan sekarang = listPelanggan.first;
    while (sekarang != nullptr) {
        if (countMejaDariPelanggan(listRelasi, sekarang) == 0) {
            jumlah++;
        }
        sekarang = sekarang->next;
    }
    return jumlah;
}

static void tampilDaftarMeja(const ListRelasi& listRelasi, adrPelanggan pelanggan, bool denganInfo) {
    int nomor = 1;
    adrRelasi sekarang = listRelasi.first;
    while (sekarang != nullptr) {
        if (sekarang->child == pelanggan) {
            Meja data = sekarang->parent->info;
            cout << "  " << nomor << ". [" << data.idMeja << "] "
                 << data.area << " | Kapasitas: " << data.kapasitas << " kursi\n";
            if (denganInfo) {
                cout << "     ";
                tampilInfoRelasi(sekarang->info);
            }
            nomor++;
        }
        sekarang = sekarang->next;
    }
    if (nomor == 1) {
        cout << "  (belum ada meja)\n";
    }
}

void showMejaDariPelanggan(const ListRelasi& listRelasi, adrPelanggan pelanggan) {
    tampilDaftarMeja(listRelasi, pelanggan, false);
}

void showPelangganDenganMeja(const ListPelanggan& listPelanggan, const ListRelasi& listRelasi) {
    if (listPelanggan.first == nullptr) {
        cout << "Daftar pelanggan masih kosong.\n";
        return;
    }
    adrPelanggan sekarang = listPelanggan.first;
    while (sekarang != nullptr) {
        cout << "Pelanggan [" << sekarang->info.idPelanggan << "] " << sekarang->info.nama
             << " | Member: " << sekarang->info.tipeMember << "\n";
        tampilDaftarMeja(listRelasi, sekarang, true);
        sekarang = sekarang->next;
    }
}
