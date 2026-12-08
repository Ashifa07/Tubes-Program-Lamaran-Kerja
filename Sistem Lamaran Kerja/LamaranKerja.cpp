//
//  LamaranKerja.cpp
//  Sistem Lamaran Kerja
//
//  Created by Ashifa on 12/4/26.
//

#include "LamaranKerja.hpp"

void createListPelamar(ListPelamar &L) { L.first = Nil; }
void createListLowongan(ListLowongan &L) { L.first = Nil; }
void createListRelasi(ListRelasi &L) { L.first = Nil; }
void createBST(addressBST &Root) { Root = Nil; }
addressPelamar alokasiPelamar(Pelamar X) {
    addressPelamar P = new ElmPelamar;
    P->info = X;
    P->next = Nil;
    return P;
}
addressLowongan alokasiLowongan(Lowongan X) {
    addressLowongan P = new ElmLowongan;
    P->info = X;
    P->next = Nil;
    return P;
}
addressRelasi alokasiRelasi(Lamaran X, addressPelamar P, addressLowongan Q) {
    addressRelasi R = new ElmRelasi;
    R->info = X;
    R->pelamar = P;
    R->lowongan = Q;
    R->next = Nil;
    return R;
}
addressBST alokasiBST(addressPelamar P) {
    addressBST T = new ElmBST;
    T->data = P;
    T->left = Nil;
    T->right = Nil;
    return T;
}
void dealokasiPelamar(addressPelamar P) { delete P; }
void dealokasiLowongan(addressLowongan P) { delete P; }
void dealokasiRelasi(addressRelasi P) { delete P; }
void dealokasiBST(addressBST P) { delete P; }
addressPelamar cariPelamar(ListPelamar L, string id) {
    addressPelamar P = L.first;
    addressPelamar hasil = Nil;
    while (P != Nil && hasil == Nil) {
        if (P->info.idPelamar == id) hasil = P;
        else P = P->next;
    }
    return hasil;
}
addressLowongan cariLowongan(ListLowongan L, string id) {
    addressLowongan P = L.first;
    addressLowongan hasil = Nil;
    while (P != Nil && hasil == Nil) {
        if (P->info.idLowongan == id) hasil = P;
        else P = P->next;
    }
    return hasil;
}
addressRelasi cariLamaran(ListRelasi L, string id) {
    addressRelasi P = L.first;
    addressRelasi hasil = Nil;
    while (P != Nil && hasil == Nil) {
        if (P->info.idLamaran == id) hasil = P;
        else P = P->next;
    }
    return hasil;
}
addressBST cariBST(addressBST Root, string id) {
    addressBST P = Root;
    while (P != Nil && P->data->info.idPelamar != id) {
        if (id < P->data->info.idPelamar) P = P->left;
        else P = P->right;
    }
    return P;
}
void insertBST(addressBST &Root, addressPelamar P) {
    addressBST Baru = alokasiBST(P);
    if (Root == Nil) Root = Baru;
    else {
        addressBST Q = Root;
        addressBST Parent = Nil;
        bool kiri = false;
        while (Q != Nil) {
            Parent = Q;
            if (P->info.idPelamar < Q->data->info.idPelamar) {
                Q = Q->left;
                kiri = true;
            } else {
                Q = Q->right;
                kiri = false;
            }
        }
        if (kiri) Parent->left = Baru;
        else Parent->right = Baru;
    }
}
void hapusNodeBST(addressBST &Root, addressBST P) {
    if (P->left == Nil && P->right == Nil) {
        if (Root == P) Root = Nil;
        else {
            addressBST Parent = Root;
            while (Parent != Nil && Parent->left != P && Parent->right != P) {
                if (P->data->info.idPelamar < Parent->data->info.idPelamar) Parent = Parent->left;
                else Parent = Parent->right;
            }
            if (Parent != Nil) {
                if (Parent->left == P) Parent->left = Nil;
                else Parent->right = Nil;
            }
        }
        dealokasiBST(P);
    } else if (P->left == Nil || P->right == Nil) {
        addressBST Anak = P->left;
        if (Anak == Nil) Anak = P->right;
        if (Root == P) Root = Anak;
        else {
            addressBST Parent = Root;
            while (Parent != Nil && Parent->left != P && Parent->right != P) {
                if (P->data->info.idPelamar < Parent->data->info.idPelamar) Parent = Parent->left;
                else Parent = Parent->right;
            }
            if (Parent != Nil) {
                if (Parent->left == P) Parent->left = Anak;
                else Parent->right = Anak;
            }
        }
        dealokasiBST(P);
    } else {
        addressBST ParentSuccessor = P;
        addressBST Successor = P->right;
        while (Successor->left != Nil) {
            ParentSuccessor = Successor;
            Successor = Successor->left;
        }
        P->data = Successor->data;
        if (ParentSuccessor == P) ParentSuccessor->right = Successor->right;
        else ParentSuccessor->left = Successor->right;
        dealokasiBST(Successor);
    }
}
void hapusBST(addressBST &Root, string id) {
    addressBST P = cariBST(Root, id);
    if (P != Nil) hapusNodeBST(Root, P);
}
bool tambahPelamar(ListPelamar &L, addressBST &Root, Pelamar X) {
    bool berhasil = false;
    if (cariBST(Root, X.idPelamar) == Nil) {
        addressPelamar P = alokasiPelamar(X);
        if (L.first == Nil) L.first = P;
        else {
            addressPelamar Q = L.first;
            while (Q->next != Nil) Q = Q->next;
            Q->next = P;
        }
        insertBST(Root, P);
        berhasil = true;
    }
    return berhasil;
}
bool tambahLowongan(ListLowongan &L, Lowongan X) {
    bool berhasil = false;
    if (cariLowongan(L, X.idLowongan) == Nil) {
        addressLowongan P = alokasiLowongan(X);
        P->next = L.first;
        L.first = P;
        berhasil = true;
    }
    return berhasil;
}
bool tambahLamaran(ListRelasi &LR, ListPelamar LP, ListLowongan LL, string idPelamar, string idLowongan, Lamaran X) {
    bool berhasil = false;
    addressPelamar P = cariPelamar(LP, idPelamar);
    addressLowongan Q = cariLowongan(LL, idLowongan);
    if (P != Nil && Q != Nil && cariLamaran(LR, X.idLamaran) == Nil) {
        addressRelasi R = alokasiRelasi(X, P, Q);
        if (LR.first == Nil) LR.first = R;
        else {
            addressRelasi S = LR.first;
            while (S->next != Nil) S = S->next;
            S->next = R;
        }
        berhasil = true;
    }
    return berhasil;
}
void tampilPelamar(ListPelamar L) {
    addressPelamar P = L.first;
    if (P == Nil) cout << "Data pelamar kosong." << endl;
    while (P != Nil) {
        cout << "\nID Pelamar       : " << P->info.idPelamar
             << "\nNama             : " << P->info.nama
             << "\nAlamat           : " << P->info.alamat
             << "\nNomor Telepon    : " << P->info.noTelepon
             << "\nPendidikan       : " << P->info.pendidikan
             << "\nKeahlian         : " << P->info.keahlian
             << "\n-----------------------------" << endl;
        P = P->next;
    }
}
void tampilLowongan(ListLowongan L) {
    addressLowongan P = L.first;
    if (P == Nil) cout << "Data lowongan kosong." << endl;
    while (P != Nil) {
        cout << "\nID Lowongan      : " << P->info.idLowongan
             << "\nPerusahaan       : " << P->info.perusahaan
             << "\nPosisi           : " << P->info.posisi
             << "\nDeskripsi        : " << P->info.deskripsi
             << "\nPersyaratan      : " << P->info.persyaratan
             << "\nGaji             : Rp" << P->info.gaji
             << "\n-----------------------------" << endl;
        P = P->next;
    }
}
void tampilLamaran(ListRelasi LR) {
    addressRelasi P = LR.first;
    if (P == Nil) cout << "Data lamaran kosong." << endl;
    while (P != Nil) {
        cout << "\nID Lamaran       : " << P->info.idLamaran
             << "\nPelamar          : " << P->pelamar->info.nama
             << "\nID Pelamar       : " << P->pelamar->info.idPelamar
             << "\nPerusahaan       : " << P->lowongan->info.perusahaan
             << "\nPosisi           : " << P->lowongan->info.posisi
             << "\nTanggal          : " << P->info.tanggal
             << "\nStatus           : " << P->info.status
             << "\n-----------------------------" << endl;
        P = P->next;
    }
}
void riwayatLamaran(ListRelasi LR, addressBST Root, string idPelamar) {
    addressBST T = cariBST(Root, idPelamar);
    if (T == Nil) cout << "Pelamar tidak ditemukan." << endl;
    else {
        addressRelasi P = LR.first;
        int jumlah = 0;
        while (P != Nil) {
            if (P->pelamar == T->data) {
                cout << "\nID Lamaran : " << P->info.idLamaran
                     << "\nPerusahaan : " << P->lowongan->info.perusahaan
                     << "\nPosisi     : " << P->lowongan->info.posisi
                     << "\nTanggal    : " << P->info.tanggal
                     << "\nStatus     : " << P->info.status
                     << "\n-----------------------------" << endl;
                jumlah++;
            }
            P = P->next;
        }
        if (jumlah == 0) cout << "Pelamar belum memiliki lamaran." << endl;
    }
}
void pelamarBerdasarkanLowongan(ListRelasi LR, ListLowongan LL, string idLowongan) {
    addressLowongan Q = cariLowongan(LL, idLowongan);
    if (Q == Nil) cout << "Lowongan tidak ditemukan." << endl;
    else {
        cout << "\nPerusahaan : " << Q->info.perusahaan << "\nPosisi     : " << Q->info.posisi << endl;
        addressRelasi P = LR.first;
        int jumlah = 0;
        while (P != Nil) {
            if (P->lowongan == Q) {
                cout << "\nID Pelamar : " << P->pelamar->info.idPelamar
                     << "\nNama       : " << P->pelamar->info.nama
                     << "\nPendidikan : " << P->pelamar->info.pendidikan
                     << "\nStatus     : " << P->info.status
                     << "\n-----------------------------" << endl;
                jumlah++;
            }
            P = P->next;
        }
        if (jumlah == 0) cout << "Belum ada pelamar pada lowongan ini." << endl;
    }
}
bool updatePelamar(addressBST Root, string id, Pelamar X) {
    addressBST T = cariBST(Root, id);
    bool berhasil = false;
    if (T != Nil) {
        T->data->info.nama = X.nama;
        T->data->info.alamat = X.alamat;
        T->data->info.noTelepon = X.noTelepon;
        T->data->info.pendidikan = X.pendidikan;
        T->data->info.keahlian = X.keahlian;
        berhasil = true;
    }
    return berhasil;
}
bool updateLowongan(ListLowongan &L, string id, Lowongan X) {
    addressLowongan P = cariLowongan(L, id);
    bool berhasil = false;
    if (P != Nil) {
        P->info.perusahaan = X.perusahaan;
        P->info.posisi = X.posisi;
        P->info.deskripsi = X.deskripsi;
        P->info.persyaratan = X.persyaratan;
        P->info.gaji = X.gaji;
        berhasil = true;
    }
    return berhasil;
}
bool updateStatusLamaran(ListRelasi LR, string id, string status) {
    addressRelasi P = cariLamaran(LR, id);
    bool valid = status == "Menunggu" || status == "Diterima" || status == "Ditolak";
    bool berhasil = false;
    if (P != Nil && valid) {
        P->info.status = status;
        berhasil = true;
    }
    return berhasil;
}
bool hapusLamaran(ListRelasi &L, string id) {
    addressRelasi P = L.first;
    addressRelasi Prec = Nil;
    while (P != Nil && P->info.idLamaran != id) {
        Prec = P;
        P = P->next;
    }
    bool berhasil = P != Nil;
    if (berhasil) {
        if (Prec == Nil) L.first = P->next;
        else Prec->next = P->next;
        dealokasiRelasi(P);
    }
    return berhasil;
}
bool hapusPelamar(ListPelamar &L, ListRelasi &LR, addressBST &Root, string id) {
    addressPelamar P = cariPelamar(L, id);
    bool berhasil = P != Nil;
    if (berhasil) {
        addressRelasi R = LR.first;
        addressRelasi PrecR = Nil;
        while (R != Nil) {
            if (R->pelamar == P) {
                addressRelasi Hapus = R;
                if (PrecR == Nil) LR.first = R->next;
                else PrecR->next = R->next;
                R = R->next;
                dealokasiRelasi(Hapus);
            } else {
                PrecR = R;
                R = R->next;
            }
        }
        addressPelamar Prec = Nil;
        addressPelamar Q = L.first;
        while (Q != Nil && Q != P) {
            Prec = Q;
            Q = Q->next;
        }
        if (Prec == Nil) L.first = P->next;
        else Prec->next = P->next;
        hapusBST(Root, id);
        dealokasiPelamar(P);
    }
    return berhasil;
}
bool hapusLowongan(ListLowongan &L, ListRelasi &LR, string id) {
    addressLowongan P = cariLowongan(L, id);
    bool berhasil = P != Nil;
    if (berhasil) {
        addressRelasi R = LR.first;
        addressRelasi PrecR = Nil;
        while (R != Nil) {
            if (R->lowongan == P) {
                addressRelasi Hapus = R;
                if (PrecR == Nil) LR.first = R->next;
                else PrecR->next = R->next;
                R = R->next;
                dealokasiRelasi(Hapus);
            } else {
                PrecR = R;
                R = R->next;
            }
        }
        addressLowongan Prec = Nil;
        addressLowongan Q = L.first;
        while (Q != Nil && Q != P) {
            Prec = Q;
            Q = Q->next;
        }
        if (Prec == Nil) L.first = P->next;
        else Prec->next = P->next;
        dealokasiLowongan(P);
    }
    return berhasil;
}
void hapusSemuaData(ListPelamar &LP, ListLowongan &LL, ListRelasi &LR, addressBST &Root) {
    addressRelasi R = LR.first;
    while (R != Nil) {
        addressRelasi Hapus = R;
        R = R->next;
        dealokasiRelasi(Hapus);
    }
    LR.first = Nil;

    addressBST T = Root;
    while (T != Nil) {
        string id = T->data->info.idPelamar;
        hapusBST(Root, id);
        T = Root;
        if (T != Nil) {
            while (T->left != Nil) T = T->left;
        }
    }
    Root = Nil;

    addressPelamar P = LP.first;
    while (P != Nil) {
        addressPelamar Hapus = P;
        P = P->next;
        dealokasiPelamar(Hapus);
    }
    LP.first = Nil;

    addressLowongan Q = LL.first;
    while (Q != Nil) {
        addressLowongan Hapus = Q;
        Q = Q->next;
        dealokasiLowongan(Hapus);
    }
    LL.first = Nil;
}
