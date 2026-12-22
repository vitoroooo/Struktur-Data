#include "reservasi.h"
#include <iostream>

using namespace std;

void prosesMenuLaporanMeja(int pilihan, ListMeja& listMeja, ListRelasi& listRelasi) {
    adrMeja meja = nullptr;
    switch (pilihan) {
        case 12:
            cout << "\n--- Pelanggan dari Meja Tertentu ---\n";
            meja = pilihMeja(listMeja, "ID Meja: ");
            if (meja != nullptr) {
                cout << "Pelanggan yang memesan meja " << meja->info.idMeja << ":\n";
                showPelangganDariMeja(listRelasi, meja);
            }
            break;
        case 13:
            cout << "\n--- Semua Meja beserta Pelanggan dan Info Reservasi ---\n";
            showMejaDenganPelanggan(listMeja, listRelasi);
            break;
        case 14:
            cout << "\n--- Jumlah Pelanggan pada Meja Tertentu ---\n";
            meja = pilihMeja(listMeja, "ID Meja: ");
            if (meja != nullptr) {
                cout << "Meja " << meja->info.idMeja << " dipesan oleh "
                     << countPelangganDariMeja(listRelasi, meja) << " pelanggan.\n";
            }
            break;
        case 15:
            cout << "\n--- Jumlah Meja tanpa Reservasi ---\n";
            cout << "Meja yang belum memiliki reservasi: "
                 << countMejaTanpaReservasi(listMeja, listRelasi) << " meja.\n";
            break;
    }
}
