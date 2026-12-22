#include "reservasi.h"
#include <iostream>

using namespace std;

static void tambahDataPelanggan(ListPelanggan& listPelanggan) {
    Pelanggan data;
    cout << "\n--- Tambah Data Pelanggan ---\n";
    if (!bacaTeks("ID Pelanggan (contoh P001): ", data.idPelanggan)) {
        return;
    }
    if (!bacaTeks("Nama Pelanggan: ", data.nama)) {
        return;
    }
    if (!bacaTeks("No Telepon: ", data.noTelepon)) {
        return;
    }
    if (!bacaTeks("Tipe Member (Reguler/VIP): ", data.tipeMember)) {
        return;
    }
    adrPelanggan node = alokasiPelanggan(data);
    if (insertPelanggan(listPelanggan, node)) {
        cout << "Pelanggan " << data.idPelanggan << " berhasil ditambahkan.\n";
    } else {
        delete node;
        cout << "Gagal: ID pelanggan " << data.idPelanggan << " sudah terdaftar.\n";
    }
}

static void hapusDataPelanggan(ListPelanggan& listPelanggan, ListRelasi& listRelasi) {
    cout << "\n--- Hapus Data Pelanggan ---\n";
    if (listPelanggan.first == nullptr) {
        cout << "Daftar pelanggan masih kosong.\n";
        return;
    }
    string idPelanggan;
    if (!bacaTeks("ID Pelanggan yang dihapus: ", idPelanggan)) {
        return;
    }
    if (deletePelanggan(listPelanggan, listRelasi, idPelanggan)) {
        cout << "Pelanggan " << idPelanggan << " beserta relasinya berhasil dihapus.\n";
    } else {
        cout << "Pelanggan dengan ID " << idPelanggan << " tidak ditemukan.\n";
    }
}

static void cariDataPelanggan(const ListPelanggan& listPelanggan) {
    cout << "\n--- Cari Data Pelanggan ---\n";
    adrPelanggan hasil = pilihPelanggan(listPelanggan, "Masukkan ID Pelanggan: ");
    if (hasil == nullptr) {
        return;
    }
    cout << "Data ditemukan:\n"
         << "  ID Pelanggan : " << hasil->info.idPelanggan << "\n"
         << "  Nama         : " << hasil->info.nama << "\n"
         << "  No Telepon   : " << hasil->info.noTelepon << "\n"
         << "  Tipe Member  : " << hasil->info.tipeMember << "\n";
}

void prosesMenuPelanggan(int pilihan, ListPelanggan& listPelanggan, ListRelasi& listRelasi) {
    switch (pilihan) {
        case 5:
            tambahDataPelanggan(listPelanggan);
            break;
        case 6:
            hapusDataPelanggan(listPelanggan, listRelasi);
            break;
        case 7:
            cariDataPelanggan(listPelanggan);
            break;
        case 8:
            cout << "\n--- Daftar Semua Pelanggan ---\n";
            showAllPelanggan(listPelanggan);
            break;
    }
}
