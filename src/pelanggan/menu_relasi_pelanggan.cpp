#include "reservasi.h"
#include <iostream>

using namespace std;

static void hapusReservasi(ListMeja& listMeja, ListPelanggan& listPelanggan, ListRelasi& listRelasi) {
    cout << "\n--- Hapus Reservasi ---\n";
    if (listRelasi.first == nullptr) {
        cout << "Belum ada reservasi.\n";
        return;
    }
    adrMeja meja = pilihMeja(listMeja, "ID Meja: ");
    if (meja == nullptr) { return; }
    adrPelanggan pelanggan = pilihPelanggan(listPelanggan, "ID Pelanggan: ");
    if (pelanggan == nullptr) { return; }
    if (deleteRelasi(listRelasi, meja, pelanggan)) {
        cout << "Reservasi meja " << meja->info.idMeja << " untuk pelanggan "
             << pelanggan->info.idPelanggan << " berhasil dihapus.\n";
    } else {
        cout << "Meja " << meja->info.idMeja << " dan pelanggan "
             << pelanggan->info.idPelanggan << " tidak berelasi.\n";
    }
}

static void gantiMeja(ListMeja& listMeja, ListPelanggan& listPelanggan, ListRelasi& listRelasi) {
    cout << "\n--- Ganti Meja pada Pelanggan Tertentu ---\n";
    if (listRelasi.first == nullptr) {
        cout << "Belum ada reservasi.\n";
        return;
    }
    adrPelanggan pelanggan = pilihPelanggan(listPelanggan, "ID Pelanggan: ");
    if (pelanggan == nullptr) { return; }
    adrMeja mejaLama = pilihMeja(listMeja, "ID Meja lama: ");
    if (mejaLama == nullptr) { return; }
    adrMeja mejaBaru = pilihMeja(listMeja, "ID Meja baru: ");
    if (mejaBaru == nullptr) { return; }
    if (mejaLama == mejaBaru) {
        cout << "Gagal: meja baru tidak boleh sama dengan meja lama.\n";
        return;
    }
    adrRelasi relasi = findRelasi(listRelasi, mejaLama, pelanggan);
    if (relasi == nullptr || findRelasi(listRelasi, mejaBaru, pelanggan) != nullptr) {
        cout << "Gagal: relasi lama tidak ditemukan atau relasi baru sudah ada.\n";
    } else if (relasi->info.jumlahTamu > mejaBaru->info.kapasitas) {
        cout << "Gagal: jumlah tamu (" << relasi->info.jumlahTamu
             << ") melebihi kapasitas meja " << mejaBaru->info.idMeja << ".\n";
    } else if (editRelasiGantiMeja(listRelasi, pelanggan, mejaLama, mejaBaru)) {
        cout << "Reservasi pelanggan " << pelanggan->info.idPelanggan
             << " dipindahkan dari meja " << mejaLama->info.idMeja
             << " ke " << mejaBaru->info.idMeja << ".\n";
    }
}

void prosesMenuRelasiPelanggan(int pilihan, ListMeja& listMeja, ListPelanggan& listPelanggan, ListRelasi& listRelasi) {
    switch (pilihan) {
        case 16:
            hapusReservasi(listMeja, listPelanggan, listRelasi);
            break;
        case 17:
            gantiMeja(listMeja, listPelanggan, listRelasi);
            break;
    }
}
