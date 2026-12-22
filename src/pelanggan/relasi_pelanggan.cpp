#include "reservasi.h"

bool deleteRelasi(ListRelasi& listRelasi, adrMeja meja, adrPelanggan pelanggan) {
    adrRelasi sebelum = nullptr;
    adrRelasi sekarang = listRelasi.first;
    while (sekarang != nullptr && !(sekarang->parent == meja && sekarang->child == pelanggan)) {
        sebelum = sekarang;
        sekarang = sekarang->next;
    }
    if (sekarang == nullptr) {
        return false;
    }
    if (sebelum == nullptr) {
        listRelasi.first = sekarang->next;
    } else {
        sebelum->next = sekarang->next;
    }
    delete sekarang;
    meja->info.statusTersedia = (countPelangganDariMeja(listRelasi, meja) == 0);
    return true;
}

bool editRelasiGantiMeja(ListRelasi& listRelasi, adrPelanggan pelanggan, adrMeja mejaLama, adrMeja mejaBaru) {
    adrRelasi relasi = findRelasi(listRelasi, mejaLama, pelanggan);
    if (relasi == nullptr || mejaBaru == nullptr || mejaLama == mejaBaru) {
        return false;
    }
    if (findRelasi(listRelasi, mejaBaru, pelanggan) != nullptr) {
        return false;
    }
    if (relasi->info.jumlahTamu > mejaBaru->info.kapasitas) {
        return false;
    }
    relasi->parent = mejaBaru;
    mejaBaru->info.statusTersedia = false;
    mejaLama->info.statusTersedia = (countPelangganDariMeja(listRelasi, mejaLama) == 0);
    return true;
}
