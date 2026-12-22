#include "reservasi.h"
#include <iostream>

using namespace std;

static void tampilMenuUtama() {
    cout << "\n=== Sistem Reservasi Restoran (MLL Tipe B) ===\n"
         << "--- Data Meja ---\n"
         << " 1. Tambah Data Meja\n"
         << " 2. Hapus Data Meja\n"
         << " 3. Cari Data Meja\n"
         << " 4. Tampilkan Semua Meja\n"
         << "--- Data Pelanggan ---\n"
         << " 5. Tambah Data Pelanggan\n"
         << " 6. Hapus Data Pelanggan\n"
         << " 7. Cari Data Pelanggan\n"
         << " 8. Tampilkan Semua Pelanggan\n"
         << "--- Reservasi dari Sisi Meja ---\n"
         << " 9. Tambah Reservasi\n"
         << "10. Cari Reservasi Meja dan Pelanggan\n"
         << "11. Ganti Pelanggan pada Meja Tertentu\n"
         << "12. Tampilkan Pelanggan dari Meja Tertentu\n"
         << "13. Tampilkan Semua Meja beserta Pelanggan\n"
         << "14. Hitung Pelanggan pada Meja Tertentu\n"
         << "15. Hitung Meja tanpa Reservasi\n"
         << "--- Reservasi dari Sisi Pelanggan ---\n"
         << "16. Hapus Reservasi\n"
         << "17. Ganti Meja pada Pelanggan Tertentu\n"
         << "18. Tampilkan Meja dari Pelanggan Tertentu\n"
         << "19. Tampilkan Semua Pelanggan beserta Meja\n"
         << "20. Hitung Meja milik Pelanggan Tertentu\n"
         << "21. Hitung Pelanggan tanpa Reservasi\n"
         << " 0. Keluar\n";
}

static void jalankanMenu(int pilihan, ListMeja& listMeja, ListPelanggan& listPelanggan, ListRelasi& listRelasi) {
    if (pilihan >= 1 && pilihan <= 4) {
        prosesMenuMeja(pilihan, listMeja, listRelasi);
    } else if (pilihan >= 5 && pilihan <= 8) {
        prosesMenuPelanggan(pilihan, listPelanggan, listRelasi);
    } else if (pilihan >= 9 && pilihan <= 11) {
        prosesMenuRelasiMeja(pilihan, listMeja, listPelanggan, listRelasi);
    } else if (pilihan >= 12 && pilihan <= 15) {
        prosesMenuLaporanMeja(pilihan, listMeja, listRelasi);
    } else if (pilihan >= 16 && pilihan <= 17) {
        prosesMenuRelasiPelanggan(pilihan, listMeja, listPelanggan, listRelasi);
    } else if (pilihan >= 18 && pilihan <= 21) {
        prosesMenuLaporanPelanggan(pilihan, listPelanggan, listRelasi);
    } else if (pilihan == 0) {
        cout << "Program selesai.\n";
    }
}

int main() {
    ListMeja listMeja;
    ListPelanggan listPelanggan;
    ListRelasi listRelasi;

    createListMeja(listMeja);
    createListPelanggan(listPelanggan);
    createListRelasi(listRelasi);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilMenuUtama();
        if (!bacaAngka("Pilihan (0-21): ", 0, 21, pilihan)) {
            break;
        }
        jalankanMenu(pilihan, listMeja, listPelanggan, listRelasi);
    }

    clearListRelasi(listRelasi);
    clearListMeja(listMeja);
    clearListPelanggan(listPelanggan);
    return 0;
}
