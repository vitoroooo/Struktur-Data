#include "reservasi.h"
#include <iostream>

using namespace std;

static void tambahReservasi(ListMeja& listMeja, ListPelanggan& listPelanggan, ListRelasi& listRelasi) {
    cout << "\n--- Tambah Reservasi ---\n";
    adrMeja meja = pilihMeja(listMeja, "ID Meja: ");
    if (meja == nullptr) { return; }
    adrPelanggan pelanggan = pilihPelanggan(listPelanggan, "ID Pelanggan: ");
    if (pelanggan == nullptr) { return; }
    if (findRelasi(listRelasi, meja, pelanggan) != nullptr) {
        cout << "Gagal: pelanggan " << pelanggan->info.idPelanggan
             << " sudah punya reservasi di meja " << meja->info.idMeja << ".\n";
        return;
    }
    InfoRelasi info;
    int status = 1;
    string labelTamu = "Jumlah tamu (1-" + to_string(meja->info.kapasitas) + "): ";
    if (!bacaTanggal("Tanggal (YYYY-MM-DD): ", info.tanggal)) { return; }
    if (!bacaJam("Jam (HH:MM): ", info.jam)) { return; }
    if (!bacaAngka(labelTamu, 1, meja->info.kapasitas, info.jumlahTamu)) { return; }
    if (!bacaAngka("Status (1 = Menunggu, 2 = Dikonfirmasi): ", 1, 2, status)) { return; }
    info.idRelasi = buatIdRelasi(listRelasi);
    info.statusReservasi = (status == 1) ? "Menunggu" : "Dikonfirmasi";
    adrRelasi relasi = alokasiRelasi(info, meja, pelanggan);
    if (insertRelasi(listRelasi, relasi)) {
        cout << "Reservasi " << info.idRelasi << " berhasil ditambahkan.\n";
    } else {
        delete relasi;
        cout << "Gagal menambahkan reservasi.\n";
    }
}

static void cariReservasi(ListMeja& listMeja, ListPelanggan& listPelanggan, ListRelasi& listRelasi) {
    cout << "\n--- Cari Reservasi Meja dan Pelanggan ---\n";
    if (listRelasi.first == nullptr) {
        cout << "Belum ada reservasi.\n";
        return;
    }
    adrMeja meja = pilihMeja(listMeja, "ID Meja: ");
    if (meja == nullptr) { return; }
    adrPelanggan pelanggan = pilihPelanggan(listPelanggan, "ID Pelanggan: ");
    if (pelanggan == nullptr) { return; }
    adrRelasi relasi = findRelasi(listRelasi, meja, pelanggan);
    if (relasi == nullptr) {
        cout << "Meja " << meja->info.idMeja << " dan pelanggan "
             << pelanggan->info.idPelanggan << " tidak berelasi.\n";
    } else {
        cout << "Relasi ditemukan: ";
        tampilInfoRelasi(relasi->info);
    }
}

static void gantiPelanggan(ListMeja& listMeja, ListPelanggan& listPelanggan, ListRelasi& listRelasi) {
    cout << "\n--- Ganti Pelanggan pada Meja Tertentu ---\n";
    if (listRelasi.first == nullptr) {
        cout << "Belum ada reservasi.\n";
        return;
    }
    adrMeja meja = pilihMeja(listMeja, "ID Meja: ");
    if (meja == nullptr) { return; }
    adrPelanggan pelangganLama = pilihPelanggan(listPelanggan, "ID Pelanggan lama: ");
    if (pelangganLama == nullptr) { return; }
    adrPelanggan pelangganBaru = pilihPelanggan(listPelanggan, "ID Pelanggan baru: ");
    if (pelangganBaru == nullptr) { return; }
    if (pelangganLama == pelangganBaru) {
        cout << "Gagal: pelanggan baru tidak boleh sama dengan pelanggan lama.\n";
    } else if (editRelasiGantiPelanggan(listRelasi, meja, pelangganLama, pelangganBaru)) {
        cout << "Reservasi meja " << meja->info.idMeja << " dipindahkan dari pelanggan "
             << pelangganLama->info.idPelanggan << " ke " << pelangganBaru->info.idPelanggan << ".\n";
    } else {
        cout << "Gagal: relasi lama tidak ditemukan atau relasi baru sudah ada.\n";
    }
}

void prosesMenuRelasiMeja(int pilihan, ListMeja& listMeja, ListPelanggan& listPelanggan, ListRelasi& listRelasi) {
    switch (pilihan) {
        case 9:
            tambahReservasi(listMeja, listPelanggan, listRelasi);
            break;
        case 10:
            cariReservasi(listMeja, listPelanggan, listRelasi);
            break;
        case 11:
            gantiPelanggan(listMeja, listPelanggan, listRelasi);
            break;
    }
}
