#include "reservasi.h"

adrRelasi findRelasi(const ListRelasi& listRelasi, adrMeja meja, adrPelanggan pelanggan) {
    adrRelasi sekarang = listRelasi.first;
    while (sekarang != nullptr) {
        if (sekarang->parent == meja && sekarang->child == pelanggan) {
            return sekarang;
        }
        sekarang = sekarang->next;
    }
    return nullptr;
}

bool insertRelasi(ListRelasi& listRelasi, adrRelasi relasi) {
    if (relasi == nullptr || relasi->parent == nullptr || relasi->child == nullptr) {
        return false;
    }
    if (findRelasi(listRelasi, relasi->parent, relasi->child) != nullptr) {
        return false;
    }
    if (listRelasi.first == nullptr) {
        listRelasi.first = relasi;
    } else {
        adrRelasi sekarang = listRelasi.first;
        while (sekarang->next != nullptr) {
            sekarang = sekarang->next;
        }
        sekarang->next = relasi;
    }
    relasi->parent->info.statusTersedia = false;
    return true;
}

bool editRelasiGantiPelanggan(ListRelasi& listRelasi, adrMeja meja, adrPelanggan pelangganLama, adrPelanggan pelangganBaru) {
    adrRelasi relasi = findRelasi(listRelasi, meja, pelangganLama);
    if (relasi == nullptr || pelangganBaru == nullptr || pelangganLama == pelangganBaru) {
        return false;
    }
    if (findRelasi(listRelasi, meja, pelangganBaru) != nullptr) {
        return false;
    }
    relasi->child = pelangganBaru;
    return true;
}
