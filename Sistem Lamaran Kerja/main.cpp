//
//  main.cpp
//  Sistem Lamaran Kerja
//
//  Created by Ashifa on 12/4/26.
//


#include "LamaranKerja.hpp"

void inputDataPelamar(Pelamar &X) {
    cout << "ID Pelamar          : "; getline(cin, X.idPelamar);
    cout << "Nama                : "; getline(cin, X.nama);
    cout << "Alamat              : "; getline(cin, X.alamat);
    cout << "Nomor Telepon       : "; getline(cin, X.noTelepon);
    cout << "Pendidikan Terakhir : "; getline(cin, X.pendidikan);
    cout << "Keahlian            : "; getline(cin, X.keahlian);
}
void inputDataLowongan(Lowongan &X) {
    cout << "ID Lowongan         : "; getline(cin, X.idLowongan);
    cout << "Nama Perusahaan     : "; getline(cin, X.perusahaan);
    cout << "Posisi Pekerjaan    : "; getline(cin, X.posisi);
    cout << "Deskripsi Pekerjaan : "; getline(cin, X.deskripsi);
    cout << "Persyaratan         : "; getline(cin, X.persyaratan);
    cout << "Gaji                : "; cin >> X.gaji;
    cin.ignore(1000, '\n');
}
void menuPelamar(ListPelamar &LP, ListRelasi &LR, addressBST &Root) {
    int pilihan = -1;
    string id;
    Pelamar X;
    do {
        cout << "\n===== MENU PENGELOLAAN PELAMAR ====="
             << "\n1. Tambah Pelamar\n2. Tampilkan Pelamar\n3. Cari Pelamar"
             << "\n4. Update Pelamar\n5. Hapus Pelamar\n0. Kembali\nPilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');

        if (pilihan == 1) {
            inputDataPelamar(X);
            if (tambahPelamar(LP, Root, X)) cout << "Pelamar berhasil ditambahkan." << endl;
            else cout << "ID Pelamar sudah digunakan." << endl;
        } else if (pilihan == 2) {
            tampilPelamar(LP);
        } else if (pilihan == 3) {
            cout << "Masukkan ID Pelamar: "; getline(cin, id);
            addressBST T = cariBST(Root, id);
            if (T != Nil) {
                addressPelamar P = T->data;
                cout << "\nID Pelamar    : " << P->info.idPelamar
                     << "\nNama          : " << P->info.nama
                     << "\nAlamat        : " << P->info.alamat
                     << "\nNomor Telepon : " << P->info.noTelepon
                     << "\nPendidikan    : " << P->info.pendidikan
                     << "\nKeahlian      : " << P->info.keahlian << endl;
            } else cout << "Pelamar tidak ditemukan." << endl;
        } else if (pilihan == 4) {
            cout << "Masukkan ID Pelamar: "; getline(cin, id);
            if (cariBST(Root, id) == Nil) cout << "Pelamar tidak ditemukan." << endl;
            else {
                cout << "Nama                : "; getline(cin, X.nama);
                cout << "Alamat              : "; getline(cin, X.alamat);
                cout << "Nomor Telepon       : "; getline(cin, X.noTelepon);
                cout << "Pendidikan Terakhir : "; getline(cin, X.pendidikan);
                cout << "Keahlian            : "; getline(cin, X.keahlian);
                if (updatePelamar(Root, id, X)) cout << "Data pelamar berhasil diperbarui." << endl;
            }
        } else if (pilihan == 5) {
            cout << "Masukkan ID Pelamar: "; getline(cin, id);
            if (hapusPelamar(LP, LR, Root, id)) cout << "Pelamar dan seluruh relasinya berhasil dihapus." << endl;
            else cout << "Pelamar tidak ditemukan." << endl;
        } else if (pilihan != 0) cout << "Pilihan tidak valid." << endl;
    } while (pilihan != 0);
}
void menuLowongan(ListLowongan &LL, ListRelasi &LR) {
    int pilihan = -1;
    string id;
    Lowongan X;
    do {
        cout << "\n===== MENU PENGELOLAAN LOWONGAN ====="
             << "\n1. Tambah Lowongan\n2. Tampilkan Lowongan\n3. Cari Lowongan"
             << "\n4. Update Lowongan\n5. Hapus Lowongan\n0. Kembali\nPilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');

        if (pilihan == 1) {
            inputDataLowongan(X);
            if (tambahLowongan(LL, X)) cout << "Lowongan berhasil ditambahkan." << endl;
            else cout << "ID Lowongan sudah digunakan." << endl;
        } else if (pilihan == 2) {
            tampilLowongan(LL);
        } else if (pilihan == 3) {
            cout << "Masukkan ID Lowongan: "; getline(cin, id);
            addressLowongan P = cariLowongan(LL, id);
            if (P != Nil) {
                cout << "\nPerusahaan  : " << P->info.perusahaan
                     << "\nPosisi      : " << P->info.posisi
                     << "\nDeskripsi   : " << P->info.deskripsi
                     << "\nPersyaratan : " << P->info.persyaratan
                     << "\nGaji        : Rp" << P->info.gaji << endl;
            } else cout << "Lowongan tidak ditemukan." << endl;
        } else if (pilihan == 4) {
            cout << "Masukkan ID Lowongan: "; getline(cin, id);
            if (cariLowongan(LL, id) == Nil) cout << "Lowongan tidak ditemukan." << endl;
            else {
                cout << "Nama Perusahaan     : "; getline(cin, X.perusahaan);
                cout << "Posisi Pekerjaan    : "; getline(cin, X.posisi);
                cout << "Deskripsi Pekerjaan : "; getline(cin, X.deskripsi);
                cout << "Persyaratan         : "; getline(cin, X.persyaratan);
                cout << "Gaji                : "; cin >> X.gaji;
                cin.ignore(1000, '\n');
                if (updateLowongan(LL, id, X)) cout << "Data lowongan berhasil diperbarui." << endl;
            }
        } else if (pilihan == 5) {
            cout << "Masukkan ID Lowongan: "; getline(cin, id);
            if (hapusLowongan(LL, LR, id)) cout << "Lowongan dan seluruh relasi terkait berhasil dihapus." << endl;
            else cout << "Lowongan tidak ditemukan." << endl;
        } else if (pilihan != 0) cout << "Pilihan tidak valid." << endl;
    } while (pilihan != 0);
}
void menuLamaran(ListPelamar &LP, ListLowongan &LL, ListRelasi &LR, addressBST Root) {
    int pilihan = -1;
    int pilihanStatus;
    string idPelamar, idLowongan, idLamaran, status;
    Lamaran X;
    do {
        cout << "\n===== MENU PENGELOLAAN LAMARAN ====="
             << "\n1. Buat Lamaran\n2. Tampilkan Seluruh Lamaran"
             << "\n3. Riwayat Lamaran Pelamar\n4. Daftar Pelamar Berdasarkan Lowongan"
             << "\n5. Update Status Lamaran\n6. Hapus Lamaran\n0. Kembali\nPilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');

        if (pilihan == 1) {
            cout << "ID Pelamar  : "; getline(cin, idPelamar);
            cout << "ID Lowongan : "; getline(cin, idLowongan);
            cout << "ID Lamaran  : "; getline(cin, X.idLamaran);
            cout << "Tanggal     : "; getline(cin, X.tanggal);
            X.status = "Menunggu";
            if (tambahLamaran(LR, LP, LL, idPelamar, idLowongan, X)) cout << "Lamaran berhasil dibuat." << endl;
            else cout << "Lamaran gagal dibuat. Periksa ID pelamar, lowongan, dan ID lamaran." << endl;
        } else if (pilihan == 2) {
            tampilLamaran(LR);
        } else if (pilihan == 3) {
            cout << "Masukkan ID Pelamar: "; getline(cin, idPelamar);
            riwayatLamaran(LR, Root, idPelamar);
        } else if (pilihan == 4) {
            cout << "Masukkan ID Lowongan: "; getline(cin, idLowongan);
            pelamarBerdasarkanLowongan(LR, LL, idLowongan);
        } else if (pilihan == 5) {
            cout << "Masukkan ID Lamaran: "; getline(cin, idLamaran);
            cout << "\n1. Menunggu\n2. Diterima\n3. Ditolak\nPilihan status: ";
            cin >> pilihanStatus;
            cin.ignore(1000, '\n');
            if (pilihanStatus == 1) status = "Menunggu";
            else if (pilihanStatus == 2) status = "Diterima";
            else if (pilihanStatus == 3) status = "Ditolak";
            else status = "";
            if (status == "") cout << "Pilihan status tidak valid." << endl;
            else if (updateStatusLamaran(LR, idLamaran, status)) cout << "Status lamaran berhasil diperbarui." << endl;
            else cout << "Lamaran tidak ditemukan." << endl;
        } else if (pilihan == 6) {
            cout << "Masukkan ID Lamaran: "; getline(cin, idLamaran);
            if (hapusLamaran(LR, idLamaran)) cout << "Lamaran berhasil dihapus." << endl;
            else cout << "Lamaran tidak ditemukan." << endl;
        } else if (pilihan != 0) cout << "Pilihan tidak valid." << endl;
    } while (pilihan != 0);
}
int main() {
    ListPelamar LP;
    ListLowongan LL;
    ListRelasi LR;
    addressBST Root;
    createListPelamar(LP);
    createListLowongan(LL);
    createListRelasi(LR);
    createBST(Root);

    Pelamar P1 = {"P001", "Joko", "Bandung", "081234567801", "S1 Informatika", "C++ dan Database"};
    Pelamar P2 = {"P002", "Wido", "Ngawi", "081234567802", "D3 Teknik Informatika", "HTML, CSS, dan JavaScript"};
    Pelamar P3 = {"P003", "Dodo", "Garut", "081234567803", "S1 Sistem Informasi", "Python dan Analisis Data"};

    tambahPelamar(LP, Root, P1);
    tambahPelamar(LP, Root, P2);
    tambahPelamar(LP, Root, P3);

    Lowongan L1 = {"L001", "PT Teknologi Nusantara", "Programmer Junior", "Mengembangkan dan memelihara aplikasi perusahaan.", "Menguasai C++ atau bahasa pemrograman lain", 5000000};
    Lowongan L2 = {"L002", "CV Digital Kreatif", "Web Developer", "Membuat dan mengelola website perusahaan.", "Menguasai HTML, CSS, dan JavaScript", 4500000};
    Lowongan L3 = {"L003", "PT Data Cerdas Indonesia", "Data Analyst", "Mengolah data dan menyusun laporan analisis.", "Menguasai Python dan pengolahan data", 6000000};

    tambahLowongan(LL, L1);
    tambahLowongan(LL, L2);
    tambahLowongan(LL, L3);

    Lamaran A1 = {"A001", "08-12-2026", "Menunggu"};
    Lamaran A2 = {"A002", "08-12-2026", "Diterima"};
    Lamaran A3 = {"A003", "08-12-2026", "Menunggu"};

    tambahLamaran(LR, LP, LL, "P001", "L001", A1);
    tambahLamaran(LR, LP, LL, "P002", "L002", A2);
    tambahLamaran(LR, LP, LL, "P003", "L003", A3);

    int pilihan = -1;
    do {
        cout << "\n===================================="
             << "\n       PROGRAM LAMARAN KERJA"
             << "\n        PELAMAR - LOWONGAN"
             << "\n===================================="
             << "\n1. Pengelolaan Data Pelamar"
             << "\n2. Pengelolaan Data Lowongan"
             << "\n3. Pengelolaan Data Lamaran"
             << "\n0. Keluar"
             << "\n===================================="
             << "\nPilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');

        if (pilihan == 1) menuPelamar(LP, LR, Root);
        else if (pilihan == 2) menuLowongan(LL, LR);
        else if (pilihan == 3) menuLamaran(LP, LL, LR, Root);
        else if (pilihan == 0) {
            hapusSemuaData(LP, LL, LR, Root);
            cout << "Program selesai. Seluruh memori telah dibebaskan." << endl;
        } else cout << "Pilihan tidak valid." << endl;
    } while (pilihan != 0);

    return 0;
}
