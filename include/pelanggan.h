#ifndef PELANGGAN_H
#define PELANGGAN_H

#include "tipe.h"

void createListPelanggan(ListPelanggan& listPelanggan);
adrPelanggan alokasiPelanggan(const Pelanggan& data);
bool insertPelanggan(ListPelanggan& listPelanggan, adrPelanggan pelanggan);
bool deletePelanggan(ListPelanggan& listPelanggan, ListRelasi& listRelasi, const std::string& idPelanggan);
adrPelanggan findPelanggan(const ListPelanggan& listPelanggan, const std::string& idPelanggan);
void showAllPelanggan(const ListPelanggan& listPelanggan);
void clearListPelanggan(ListPelanggan& listPelanggan);

bool deleteRelasi(ListRelasi& listRelasi, adrMeja meja, adrPelanggan pelanggan);
void showMejaDariPelanggan(const ListRelasi& listRelasi, adrPelanggan pelanggan);
void showPelangganDenganMeja(const ListPelanggan& listPelanggan, const ListRelasi& listRelasi);
int countMejaDariPelanggan(const ListRelasi& listRelasi, adrPelanggan pelanggan);
int countPelangganTanpaReservasi(const ListPelanggan& listPelanggan, const ListRelasi& listRelasi);

bool editRelasiGantiMeja(ListRelasi& listRelasi, adrPelanggan pelanggan, adrMeja mejaLama, adrMeja mejaBaru);

void prosesMenuPelanggan(int pilihan, ListPelanggan& listPelanggan, ListRelasi& listRelasi);
void prosesMenuRelasiPelanggan(int pilihan, ListMeja& listMeja, ListPelanggan& listPelanggan, ListRelasi& listRelasi);
void prosesMenuLaporanPelanggan(int pilihan, ListPelanggan& listPelanggan, ListRelasi& listRelasi);

#endif
