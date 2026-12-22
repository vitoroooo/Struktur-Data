#include "reservasi.h"
#include <iostream>

using namespace std;

void prosesMenuLaporanPelanggan(int pilihan, ListPelanggan& listPelanggan, ListRelasi& listRelasi) {
    adrPelanggan pelanggan = nullptr;
    switch (pilihan) {
        case 18:
            cout << "\n--- Meja dari Pelanggan Tertentu ---\n";
            pelanggan = pilihPelanggan(listPelanggan, "ID Pelanggan: ");
            if (pelanggan != nullptr) {
                cout << "Meja yang dipesan pelanggan " << pelanggan->info.idPelanggan << ":\n";
                showMejaDariPelanggan(listRelasi, pelanggan);
            }
            break;
        case 19:
            cout << "\n--- Semua Pelanggan beserta Meja dan Info Reservasi ---\n";
            showPelangganDenganMeja(listPelanggan, listRelasi);
            break;
        case 20:
            cout << "\n--- Jumlah Meja milik Pelanggan Tertentu ---\n";
            pelanggan = pilihPelanggan(listPelanggan, "ID Pelanggan: ");
            if (pelanggan != nullptr) {
                cout << "Pelanggan " << pelanggan->info.idPelanggan << " memesan "
                     << countMejaDariPelanggan(listRelasi, pelanggan) << " meja.\n";
            }
            break;
        case 21:
            cout << "\n--- Jumlah Pelanggan tanpa Reservasi ---\n";
            cout << "Pelanggan yang belum memiliki reservasi: "
                 << countPelangganTanpaReservasi(listPelanggan, listRelasi) << " pelanggan.\n";
            break;
    }
}
