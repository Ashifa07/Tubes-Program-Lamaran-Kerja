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
    string idPelamar;
    string nama;
    string alamat;
    string noTelepon;
    string pendidikan;
    string keahlian;
};

struct Lowongan {
    string idLowongan;
    string perusahaan;
    string posisi;
    string deskripsi;
    string persyaratan;
    int gaji;
};

struct Lamaran {
    string idLamaran;
    string idLowongan;
    string tanggal;
    string status;
};

struct ElmLamaran;
struct ElmPelamar;
struct ElmLowongan;

typedef ElmLamaran *addressLamaran;
typedef ElmPelamar *addressPelamar;
typedef ElmLowongan *addressLowongan;

struct ListLamaran {
    addressLamaran first;
};

struct ElmLamaran {
    Lamaran info;
    addressLamaran next;
};

struct ElmPelamar {
    Pelamar info;
    ListLamaran daftarLamaran;
    addressPelamar next;
};

struct ListPelamar {
    addressPelamar first;
};

struct ElmLowongan {
    Lowongan info;
    addressLowongan next;
};

struct ListLowongan {
    addressLowongan first;
};

void createListPelamar(ListPelamar &L);
void createListLowongan(ListLowongan &L);
void createListLamaran(ListLamaran &L);

addressPelamar alokasiPelamar(Pelamar X);
addressLowongan alokasiLowongan(Lowongan X);
addressLamaran alokasiLamaran(Lamaran X);

void dealokasiPelamar(addressPelamar P);
void dealokasiLowongan(addressLowongan P);
void dealokasiLamaran(addressLamaran P);

addressPelamar cariPelamar(ListPelamar L, string id);
addressLowongan cariLowongan(ListLowongan L, string id);
addressLamaran cariLamaran(ListPelamar L, string id);
addressPelamar cariPemilikLamaran(ListPelamar L, string id);

bool tambahPelamar(ListPelamar &L, Pelamar X);
bool tambahLowongan(ListLowongan &L, Lowongan X);
bool tambahLamaran(ListPelamar &LP, ListLowongan LL, string idPelamar, Lamaran X);

void tampilPelamar(ListPelamar L);
void tampilLowongan(ListLowongan L);
void tampilLamaran(ListPelamar LP, ListLowongan LL);
void riwayatLamaran(ListPelamar LP, ListLowongan LL, string idPelamar);
void pelamarBerdasarkanLowongan(ListPelamar LP, ListLowongan LL, string idLowongan);

bool updatePelamar(ListPelamar &L, string id, Pelamar X);
bool updateLowongan(ListLowongan &L, string id, Lowongan X);
bool updateStatusLamaran(ListPelamar &L, string id, string status);

bool hapusPelamar(ListPelamar &L, string id);
bool hapusLowongan(ListLowongan &L, ListPelamar &LP, string id);
bool hapusLamaran(ListPelamar &L, string id);

void hapusSemuaLamaran(ListLamaran &L);
void hapusSemuaData(ListPelamar &LP, ListLowongan &LL);

#endif

