#ifndef BERSAMA_H
#define BERSAMA_H

#include "tipe.h"

void createListRelasi(ListRelasi& listRelasi);
adrRelasi alokasiRelasi(const InfoRelasi& info, adrMeja parent, adrPelanggan child);
void deleteRelasiByMeja(ListRelasi& listRelasi, adrMeja meja);
void deleteRelasiByPelanggan(ListRelasi& listRelasi, adrPelanggan pelanggan);
void clearListRelasi(ListRelasi& listRelasi);
std::string buatIdRelasi(const ListRelasi& listRelasi);
void tampilInfoRelasi(const InfoRelasi& info);

bool semuaAngka(const std::string& teks);
int ubahKeAngka(const std::string& teks);
bool bacaTeks(const std::string& label, std::string& hasil);
bool bacaAngka(const std::string& label, int minNilai, int maxNilai, int& hasil);
bool bacaTanggal(const std::string& label, std::string& hasil);
bool bacaJam(const std::string& label, std::string& hasil);
adrMeja pilihMeja(const ListMeja& listMeja, const std::string& label);
adrPelanggan pilihPelanggan(const ListPelanggan& listPelanggan, const std::string& label);

#endif
