#ifndef MEJA_H
#define MEJA_H

#include "tipe.h"

void createListMeja(ListMeja& listMeja);
adrMeja alokasiMeja(const Meja& data);
bool insertMeja(ListMeja& listMeja, adrMeja meja);
bool deleteMeja(ListMeja& listMeja, ListRelasi& listRelasi, const std::string& idMeja);
adrMeja findMeja(const ListMeja& listMeja, const std::string& idMeja);
void showAllMeja(const ListMeja& listMeja);
void clearListMeja(ListMeja& listMeja);

bool insertRelasi(ListRelasi& listRelasi, adrRelasi relasi);
adrRelasi findRelasi(const ListRelasi& listRelasi, adrMeja meja, adrPelanggan pelanggan);
void showPelangganDariMeja(const ListRelasi& listRelasi, adrMeja meja);
void showMejaDenganPelanggan(const ListMeja& listMeja, const ListRelasi& listRelasi);
int countPelangganDariMeja(const ListRelasi& listRelasi, adrMeja meja);
int countMejaTanpaReservasi(const ListMeja& listMeja, const ListRelasi& listRelasi);

bool editRelasiGantiPelanggan(ListRelasi& listRelasi, adrMeja meja, adrPelanggan pelangganLama, adrPelanggan pelangganBaru);

void prosesMenuMeja(int pilihan, ListMeja& listMeja, ListRelasi& listRelasi);
void prosesMenuRelasiMeja(int pilihan, ListMeja& listMeja, ListPelanggan& listPelanggan, ListRelasi& listRelasi);
void prosesMenuLaporanMeja(int pilihan, ListMeja& listMeja, ListRelasi& listRelasi);

#endif
