#include "reservasi.h"
#include <iostream>

using namespace std;

adrMeja pilihMeja(const ListMeja& listMeja, const string& label) {
    if (listMeja.first == nullptr) {
        cout << "Daftar meja masih kosong.\n";
        return nullptr;
    }
    string idMeja;
    if (!bacaTeks(label, idMeja)) {
        return nullptr;
    }
    adrMeja meja = findMeja(listMeja, idMeja);
    if (meja == nullptr) {
        cout << "Meja dengan ID " << idMeja << " tidak ditemukan.\n";
    }
    return meja;
}

adrPelanggan pilihPelanggan(const ListPelanggan& listPelanggan, const string& label) {
    if (listPelanggan.first == nullptr) {
        cout << "Daftar pelanggan masih kosong.\n";
        return nullptr;
    }
    string idPelanggan;
    if (!bacaTeks(label, idPelanggan)) {
        return nullptr;
    }
    adrPelanggan pelanggan = findPelanggan(listPelanggan, idPelanggan);
    if (pelanggan == nullptr) {
        cout << "Pelanggan dengan ID " << idPelanggan << " tidak ditemukan.\n";
    }
    return pelanggan;
}
