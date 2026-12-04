//
//  LamaranKerja.cpp
//  Sistem Lamaran Kerja
//
//  Created by Ashifa on 12/4/26.
//

#include "LamaranKerja.hpp"

void createListPelamar(ListPelamar &L) {
    L.first = Nil;
}

void createListLowongan(ListLowongan &L) {
    L.first = Nil;
}

void createListLamaran(ListLamaran &L) {
    L.first = Nil;
}

addressPelamar alokasiPelamar(Pelamar X) {
    addressPelamar P = new ElmPelamar;
    P->info = X;
    createListLamaran(P->daftarLamaran);
    P->next = Nil;
    return P;
}

addressLowongan alokasiLowongan(Lowongan X) {
    addressLowongan P = new ElmLowongan;
    P->info = X;
    P->next = Nil;
    return P;
}

addressLamaran alokasiLamaran(Lamaran X) {
    addressLamaran P = new ElmLamaran;
    P->info = X;
    P->next = Nil;
    return P;
}

void dealokasiPelamar(addressPelamar P) {
    delete P;
}

void dealokasiLowongan(addressLowongan P) {
    delete P;
}

void dealokasiLamaran(addressLamaran P) {
    delete P;
}

addressPelamar cariPelamar(ListPelamar L, string id) {
    addressPelamar P = L.first;
    while (P != Nil) {
        if (P->info.idPelamar == id) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

addressLowongan cariLowongan(ListLowongan L, string id) {
    addressLowongan P = L.first;
    while (P != Nil) {
        if (P->info.idLowongan == id) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

addressLamaran cariLamaran(ListPelamar L, string id) {
    addressPelamar P = L.first;
    while (P != Nil) {
        addressLamaran Q = P->daftarLamaran.first;
        while (Q != Nil) {
            if (Q->info.idLamaran == id) {
                return Q;
            }
            Q = Q->next;
        }
        P = P->next;
    }
    return Nil;
}

addressPelamar cariPemilikLamaran(ListPelamar L, string id) {
    addressPelamar P = L.first;
    while (P != Nil) {
        addressLamaran Q = P->daftarLamaran.first;
        while (Q != Nil) {
            if (Q->info.idLamaran == id) {
                return P;
            }
            Q = Q->next;
        }
        P = P->next;
    }
    return Nil;
}

bool tambahPelamar(ListPelamar &L, Pelamar X) {
    if (cariPelamar(L, X.idPelamar) != Nil) {
        return false;
    }
    addressPelamar P = alokasiPelamar(X);
    if (L.first == Nil) {
        L.first = P;
    } else {
        addressPelamar Q = L.first;
        while (Q->next != Nil) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

bool tambahLowongan(ListLowongan &L, Lowongan X) {
    if (cariLowongan(L, X.idLowongan) != Nil) {
        return false;
    }
    addressLowongan P = alokasiLowongan(X);
    if (L.first == Nil) {
        L.first = P;
    } else {
        addressLowongan Q = L.first;
        while (Q->next != Nil) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

bool tambahLamaran(ListPelamar &LP, ListLowongan LL, string idPelamar, Lamaran X) {
    addressPelamar P = cariPelamar(LP, idPelamar);
    if (P == Nil || cariLowongan(LL, X.idLowongan) == Nil || cariLamaran(LP, X.idLamaran) != Nil) {
        return false;
    }
    addressLamaran Q = alokasiLamaran(X);
    if (P->daftarLamaran.first == Nil) {
        P->daftarLamaran.first = Q;
    } else {
        addressLamaran R = P->daftarLamaran.first;
        while (R->next != Nil) {
            R = R->next;
        }
        R->next = Q;
    }
    return true;
}

void tampilPelamar(ListPelamar L) {
    addressPelamar P = L.first;
    if (P == Nil) {
        cout << "Data pelamar kosong." << endl;
        return;
    }
    while (P != Nil) {
        cout << "\nID Pelamar       : " << P->info.idPelamar;
        cout << "\nNama             : " << P->info.nama;
        cout << "\nAlamat           : " << P->info.alamat;
        cout << "\nNomor Telepon    : " << P->info.noTelepon;
        cout << "\nPendidikan       : " << P->info.pendidikan;
        cout << "\nKeahlian         : " << P->info.keahlian;
        cout << "\n-----------------------------" << endl;
        P = P->next;
    }
}

void tampilLowongan(ListLowongan L) {
    addressLowongan P = L.first;
    if (P == Nil) {
        cout << "Data lowongan kosong." << endl;
        return;
    }
    while (P != Nil) {
        cout << "\nID Lowongan      : " << P->info.idLowongan;
        cout << "\nPerusahaan       : " << P->info.perusahaan;
        cout << "\nPosisi           : " << P->info.posisi;
        cout << "\nDeskripsi        : " << P->info.deskripsi;
        cout << "\nPersyaratan      : " << P->info.persyaratan;
        cout << "\nGaji             : Rp" << P->info.gaji;
        cout << "\n-----------------------------" << endl;
        P = P->next;
    }
}

void tampilLamaran(ListPelamar LP, ListLowongan LL) {
    addressPelamar P = LP.first;
    int jumlah = 0;
    while (P != Nil) {
        addressLamaran Q = P->daftarLamaran.first;
        while (Q != Nil) {
            addressLowongan R = cariLowongan(LL, Q->info.idLowongan);
            cout << "\nID Lamaran       : " << Q->info.idLamaran;
            cout << "\nPelamar          : " << P->info.nama;
            cout << "\nID Pelamar       : " << P->info.idPelamar;
            if (R != Nil) {
                cout << "\nPerusahaan       : " << R->info.perusahaan;
                cout << "\nPosisi           : " << R->info.posisi;
            }
            cout << "\nTanggal          : " << Q->info.tanggal;
            cout << "\nStatus           : " << Q->info.status;
            cout << "\n-----------------------------" << endl;
            jumlah++;
            Q = Q->next;
        }
        P = P->next;
    }
    if (jumlah == 0) {
        cout << "Data lamaran kosong." << endl;
    }
}

void riwayatLamaran(ListPelamar LP, ListLowongan LL, string idPelamar) {
    addressPelamar P = cariPelamar(LP, idPelamar);
    if (P == Nil) {
        cout << "Pelamar tidak ditemukan." << endl;
        return;
    }
    addressLamaran Q = P->daftarLamaran.first;
    if (Q == Nil) {
        cout << "Pelamar belum memiliki lamaran." << endl;
        return;
    }
    while (Q != Nil) {
        addressLowongan R = cariLowongan(LL, Q->info.idLowongan);
        cout << "\nID Lamaran : " << Q->info.idLamaran;
        if (R != Nil) {
            cout << "\nPerusahaan : " << R->info.perusahaan;
            cout << "\nPosisi     : " << R->info.posisi;
        }
        cout << "\nTanggal    : " << Q->info.tanggal;
        cout << "\nStatus     : " << Q->info.status;
        cout << "\n-----------------------------" << endl;
        Q = Q->next;
    }
}

void pelamarBerdasarkanLowongan(ListPelamar LP, ListLowongan LL, string idLowongan) {
    addressLowongan R = cariLowongan(LL, idLowongan);
    if (R == Nil) {
        cout << "Lowongan tidak ditemukan." << endl;
        return;
    }
    cout << "\nPerusahaan : " << R->info.perusahaan;
    cout << "\nPosisi     : " << R->info.posisi << endl;
    addressPelamar P = LP.first;
    int jumlah = 0;
    while (P != Nil) {
        addressLamaran Q = P->daftarLamaran.first;
        while (Q != Nil) {
            if (Q->info.idLowongan == idLowongan) {
                cout << "\nID Pelamar : " << P->info.idPelamar;
                cout << "\nNama       : " << P->info.nama;
                cout << "\nPendidikan : " << P->info.pendidikan;
                cout << "\nStatus     : " << Q->info.status;
                cout << "\n-----------------------------" << endl;
                jumlah++;
            }
            Q = Q->next;
        }
        P = P->next;
    }
    if (jumlah == 0) {
        cout << "Belum ada pelamar pada lowongan ini." << endl;
    }
}

bool updatePelamar(ListPelamar &L, string id, Pelamar X) {
    addressPelamar P = cariPelamar(L, id);
    if (P == Nil) {
        return false;
    }
    P->info.nama = X.nama;
    P->info.alamat = X.alamat;
    P->info.noTelepon = X.noTelepon;
    P->info.pendidikan = X.pendidikan;
    P->info.keahlian = X.keahlian;
    return true;
}

bool updateLowongan(ListLowongan &L, string id, Lowongan X) {
    addressLowongan P = cariLowongan(L, id);
    if (P == Nil) {
        return false;
    }
    P->info.perusahaan = X.perusahaan;
    P->info.posisi = X.posisi;
    P->info.deskripsi = X.deskripsi;
    P->info.persyaratan = X.persyaratan;
    P->info.gaji = X.gaji;
    return true;
}

bool updateStatusLamaran(ListPelamar &L, string id, string status) {
    addressLamaran P = cariLamaran(L, id);
    if (P == Nil) {
        return false;
    }
    if (status != "Menunggu" && status != "Diterima" && status != "Ditolak") {
        return false;
    }
    P->info.status = status;
    return true;
}

void hapusSemuaLamaran(ListLamaran &L) {
    addressLamaran P = L.first;
    while (P != Nil) {
        addressLamaran Q = P;
        P = P->next;
        dealokasiLamaran(Q);
    }
    L.first = Nil;
}

bool hapusLamaran(ListPelamar &L, string id) {
    addressPelamar P = cariPemilikLamaran(L, id);
    if (P == Nil) {
        return false;
    }
    addressLamaran Q = P->daftarLamaran.first;
    addressLamaran Prec = Nil;
    while (Q != Nil && Q->info.idLamaran != id) {
        Prec = Q;
        Q = Q->next;
    }
    if (Q == Nil) {
        return false;
    }
    if (Prec == Nil) {
        P->daftarLamaran.first = Q->next;
    } else {
        Prec->next = Q->next;
    }
    dealokasiLamaran(Q);
    return true;
}

bool hapusPelamar(ListPelamar &L, string id) {
    addressPelamar P = L.first;
    addressPelamar Prec = Nil;
    while (P != Nil && P->info.idPelamar != id) {
        Prec = P;
        P = P->next;
    }
    if (P == Nil) {
        return false;
    }
    hapusSemuaLamaran(P->daftarLamaran);
    if (Prec == Nil) {
        L.first = P->next;
    } else {
        Prec->next = P->next;
    }
    dealokasiPelamar(P);
    return true;
}

bool hapusLowongan(ListLowongan &L, ListPelamar &LP, string id) {
    addressLowongan P = L.first;
    addressLowongan Prec = Nil;
    while (P != Nil && P->info.idLowongan != id) {
        Prec = P;
        P = P->next;
    }
    if (P == Nil) {
        return false;
    }
    addressPelamar A = LP.first;
    while (A != Nil) {
        addressLamaran Q = A->daftarLamaran.first;
        addressLamaran R = Nil;
        while (Q != Nil) {
            if (Q->info.idLowongan == id) {
                addressLamaran Hapus = Q;
                if (R == Nil) {
                    A->daftarLamaran.first = Q->next;
                } else {
                    R->next = Q->next;
                }
                Q = Q->next;
                dealokasiLamaran(Hapus);
            } else {
                R = Q;
                Q = Q->next;
            }
        }
        A = A->next;
    }
    if (Prec == Nil) {
        L.first = P->next;
    } else {
        Prec->next = P->next;
    }
    dealokasiLowongan(P);
    return true;
}

void hapusSemuaData(ListPelamar &LP, ListLowongan &LL) {
    addressPelamar P = LP.first;
    while (P != Nil) {
        addressPelamar Q = P;
        P = P->next;
        hapusSemuaLamaran(Q->daftarLamaran);
        dealokasiPelamar(Q);
    }
    LP.first = Nil;
    addressLowongan R = LL.first;
    while (R != Nil) {
        addressLowongan S = R;
        R = R->next;
        dealokasiLowongan(S);
    }
    LL.first = Nil;
}
