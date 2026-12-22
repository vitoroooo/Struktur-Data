#ifndef TIPE_H
#define TIPE_H

#include <string>

struct Meja {
    std::string idMeja;
    std::string area;
    int kapasitas;
    bool statusTersedia;
};

struct Pelanggan {
    std::string idPelanggan;
    std::string nama;
    std::string noTelepon;
    std::string tipeMember;
};

struct InfoRelasi {
    std::string idRelasi;
    std::string tanggal;
    std::string jam;
    int jumlahTamu;
    std::string statusReservasi;
};

struct ElmMeja;
struct ElmPelanggan;
struct ElmRelasi;

typedef ElmMeja* adrMeja;
typedef ElmPelanggan* adrPelanggan;
typedef ElmRelasi* adrRelasi;

struct ElmMeja {
    Meja info;
    adrMeja next;
};

struct ElmPelanggan {
    Pelanggan info;
    adrPelanggan next;
};

struct ElmRelasi {
    InfoRelasi info;
    adrMeja parent;
    adrPelanggan child;
    adrRelasi next;
};

struct ListMeja {
    adrMeja first;
};

struct ListPelanggan {
    adrPelanggan first;
};

struct ListRelasi {
    adrRelasi first;
};

#endif
