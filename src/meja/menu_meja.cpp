#include "reservasi.h"
#include <iostream>

using namespace std;

static void tambahDataMeja(ListMeja& listMeja) {
    Meja data;
    cout << "\n--- Tambah Data Meja ---\n";
    if (!bacaTeks("ID Meja (contoh M01): ", data.idMeja)) {
        return;
    }
    if (!bacaTeks("Area (Indoor/Outdoor/VIP Room): ", data.area)) {
        return;
    }
    if (!bacaAngka("Kapasitas kursi (1-50): ", 1, 50, data.kapasitas)) {
        return;
    }
    adrMeja node = alokasiMeja(data);
    if (insertMeja(listMeja, node)) {
        cout << "Meja " << data.idMeja << " berhasil ditambahkan.\n";
    } else {
        delete node;
        cout << "Gagal: ID meja " << data.idMeja << " sudah terdaftar.\n";
    }
}

static void hapusDataMeja(ListMeja& listMeja, ListRelasi& listRelasi) {
    cout << "\n--- Hapus Data Meja ---\n";
    if (listMeja.first == nullptr) {
        cout << "Daftar meja masih kosong.\n";
        return;
    }
    string idMeja;
    if (!bacaTeks("ID Meja yang dihapus: ", idMeja)) {
        return;
    }
    if (deleteMeja(listMeja, listRelasi, idMeja)) {
        cout << "Meja " << idMeja << " beserta relasinya berhasil dihapus.\n";
    } else {
        cout << "Meja dengan ID " << idMeja << " tidak ditemukan.\n";
    }
}

static void cariDataMeja(const ListMeja& listMeja) {
    cout << "\n--- Cari Data Meja ---\n";
    adrMeja hasil = pilihMeja(listMeja, "Masukkan ID Meja: ");
    if (hasil == nullptr) {
        return;
    }
    string status = hasil->info.statusTersedia ? "Tersedia" : "Sudah Dipesan";
    cout << "Data ditemukan:\n"
         << "  ID Meja   : " << hasil->info.idMeja << "\n"
         << "  Area      : " << hasil->info.area << "\n"
         << "  Kapasitas : " << hasil->info.kapasitas << " kursi\n"
         << "  Status    : " << status << "\n";
}

void prosesMenuMeja(int pilihan, ListMeja& listMeja, ListRelasi& listRelasi) {
    switch (pilihan) {
        case 1:
            tambahDataMeja(listMeja);
            break;
        case 2:
            hapusDataMeja(listMeja, listRelasi);
            break;
        case 3:
            cariDataMeja(listMeja);
            break;
        case 4:
            cout << "\n--- Daftar Semua Meja ---\n";
            showAllMeja(listMeja);
            break;
    }
}
