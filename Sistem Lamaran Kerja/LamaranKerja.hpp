//
//  LamaranKerja.hpp
//  Sistem Lamaran Kerja
//
//  Created by Ashifa on 12/4/26.
//

#ifndef LAMARANKERJA_H
#define LAMARANKERJA_H

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct Pelamar {
    string idPelamar, nama, alamat, noTelepon, pendidikan, keahlian;
};

struct Lowongan {
    string idLowongan, perusahaan, posisi, deskripsi, persyaratan;
    int gaji;
};

struct Lamaran {
    string idLamaran, tanggal, status;
};

struct ElmPelamar;
struct ElmLowongan;
struct ElmRelasi;
struct ElmBST;

typedef ElmPelamar* addressPelamar;
typedef ElmLowongan* addressLowongan;
typedef ElmRelasi* addressRelasi;
typedef ElmBST* addressBST;

struct ListPelamar { addressPelamar first; };
struct ListLowongan { addressLowongan first; };
struct ListRelasi { addressRelasi first; };

struct ElmPelamar {
    Pelamar info;
    addressPelamar next;
};

struct ElmLowongan {
    Lowongan info;
    addressLowongan next;
};

struct ElmRelasi {
    Lamaran info;
    addressPelamar pelamar;
    addressLowongan lowongan;
    addressRelasi next;
};

struct ElmBST {
    addressPelamar data;
    addressBST left;
    addressBST right;
};

void createListPelamar(ListPelamar &L);
void createListLowongan(ListLowongan &L);
void createListRelasi(ListRelasi &L);
void createBST(addressBST &Root);

addressPelamar alokasiPelamar(Pelamar X);
addressLowongan alokasiLowongan(Lowongan X);
addressRelasi alokasiRelasi(Lamaran X, addressPelamar P, addressLowongan Q);
addressBST alokasiBST(addressPelamar P);

void dealokasiPelamar(addressPelamar P);
void dealokasiLowongan(addressLowongan P);
void dealokasiRelasi(addressRelasi P);
void dealokasiBST(addressBST P);

addressPelamar cariPelamar(ListPelamar L, string id);
addressLowongan cariLowongan(ListLowongan L, string id);
addressRelasi cariLamaran(ListRelasi L, string id);
addressBST cariBST(addressBST Root, string id);

void insertBST(addressBST &Root, addressPelamar P);
void hapusBST(addressBST &Root, string id);
void hapusNodeBST(addressBST &Root, addressBST P);

bool tambahPelamar(ListPelamar &L, addressBST &Root, Pelamar X);
bool tambahLowongan(ListLowongan &L, Lowongan X);
bool tambahLamaran(ListRelasi &LR, ListPelamar LP, ListLowongan LL, string idPelamar, string idLowongan, Lamaran X);

void tampilPelamar(ListPelamar L);
void tampilLowongan(ListLowongan L);
void tampilLamaran(ListRelasi LR);
void riwayatLamaran(ListRelasi LR, addressBST Root, string idPelamar);
void pelamarBerdasarkanLowongan(ListRelasi LR, ListLowongan LL, string idLowongan);

bool updatePelamar(addressBST Root, string id, Pelamar X);
bool updateLowongan(ListLowongan &L, string id, Lowongan X);
bool updateStatusLamaran(ListRelasi LR, string id, string status);

bool hapusLamaran(ListRelasi &L, string id);
bool hapusPelamar(ListPelamar &L, ListRelasi &LR, addressBST &Root, string id);
bool hapusLowongan(ListLowongan &L, ListRelasi &LR, string id);
void hapusSemuaData(ListPelamar &LP, ListLowongan &LL, ListRelasi &LR, addressBST &Root);

#endif
