//
//  main.cpp
//  Sistem Lamaran Kerja
//
//  Created by Ashifa on 12/4/26.
//


#include "LamaranKerja.hpp"

void inputDataPelamar(Pelamar &X) {
    cout << "ID Pelamar          : ";
    getline(cin, X.idPelamar);
    cout << "Nama                : ";
    getline(cin, X.nama);
    cout << "Alamat              : ";
    getline(cin, X.alamat);
    cout << "Nomor Telepon       : ";
    getline(cin, X.noTelepon);
    cout << "Pendidikan Terakhir : ";
    getline(cin, X.pendidikan);
    cout << "Keahlian            : ";
    getline(cin, X.keahlian);
}

void inputDataLowongan(Lowongan &X) {
    cout << "ID Lowongan         : ";
    getline(cin, X.idLowongan);
    cout << "Nama Perusahaan     : ";
    getline(cin, X.perusahaan);
    cout << "Posisi Pekerjaan    : ";
    getline(cin, X.posisi);
    cout << "Deskripsi Pekerjaan : ";
    getline(cin, X.deskripsi);
    cout << "Persyaratan         : ";
    getline(cin, X.persyaratan);
    cout << "Gaji                : ";
    cin >> X.gaji;
    cin.ignore(1000, '\n');
}

void menuPelamar(ListPelamar &LP) {
    int pilihan;
    Pelamar X;
    string id;
    do {
        cout << "\n===== MENU PENGELOLAAN PELAMAR =====";
        cout << "\n1. Tambah Pelamar";
        cout << "\n2. Tampilkan Pelamar";
        cout << "\n3. Cari Pelamar";
        cout << "\n4. Update Pelamar";
        cout << "\n5. Hapus Pelamar";
        cout << "\n0. Kembali";
        cout << "\nPilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');
        switch (pilihan) {
            case 1:
                inputDataPelamar(X);
                if (tambahPelamar(LP, X)) {
                    cout << "Pelamar berhasil ditambahkan." << endl;
                } else {
                    cout << "ID Pelamar sudah digunakan." << endl;
                }
                break;
            case 2:
                tampilPelamar(LP);
                break;
            case 3: {
                cout << "Masukkan ID Pelamar: ";
                getline(cin, id);
                addressPelamar P = cariPelamar(LP, id);
                if (P != Nil) {
                    cout << "\nNama             : " << P->info.nama;
                    cout << "\nAlamat           : " << P->info.alamat;
                    cout << "\nNomor Telepon    : " << P->info.noTelepon;
                    cout << "\nPendidikan       : " << P->info.pendidikan;
                    cout << "\nKeahlian         : " << P->info.keahlian << endl;
                } else {
                    cout << "Pelamar tidak ditemukan." << endl;
                }
                break;
            }
            case 4:
                cout << "Masukkan ID Pelamar: ";
                getline(cin, id);
                if (cariPelamar(LP, id) == Nil) {
                    cout << "Pelamar tidak ditemukan." << endl;
                    break;
                }
                cout << "Nama                : ";
                getline(cin, X.nama);
                cout << "Alamat              : ";
                getline(cin, X.alamat);
                cout << "Nomor Telepon       : ";
                getline(cin, X.noTelepon);
                cout << "Pendidikan Terakhir : ";
                getline(cin, X.pendidikan);
                cout << "Keahlian            : ";
                getline(cin, X.keahlian);
                if (updatePelamar(LP, id, X)) {
                    cout << "Data pelamar berhasil diperbarui." << endl;
                }
                break;
            case 5:
                cout << "Masukkan ID Pelamar: ";
                getline(cin, id);
                if (hapusPelamar(LP, id)) {
                    cout << "Pelamar dan seluruh lamarannya berhasil dihapus." << endl;
                } else {
                    cout << "Pelamar tidak ditemukan." << endl;
                }
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);
}

void menuLowongan(ListLowongan &LL, ListPelamar &LP) {
    int pilihan;
    Lowongan X;
    string id;
    do {
        cout << "\n===== MENU PENGELOLAAN LOWONGAN =====";
        cout << "\n1. Tambah Lowongan";
        cout << "\n2. Tampilkan Lowongan";
        cout << "\n3. Cari Lowongan";
        cout << "\n4. Update Lowongan";
        cout << "\n5. Hapus Lowongan";
        cout << "\n0. Kembali";
        cout << "\nPilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');
        switch (pilihan) {
            case 1:
                inputDataLowongan(X);
                if (tambahLowongan(LL, X)) {
                    cout << "Lowongan berhasil ditambahkan." << endl;
                } else {
                    cout << "ID Lowongan sudah digunakan." << endl;
                }
                break;
            case 2:
                tampilLowongan(LL);
                break;
            case 3: {
                cout << "Masukkan ID Lowongan: ";
                getline(cin, id);
                addressLowongan P = cariLowongan(LL, id);
                if (P != Nil) {
                    cout << "\nPerusahaan  : " << P->info.perusahaan;
                    cout << "\nPosisi      : " << P->info.posisi;
                    cout << "\nDeskripsi   : " << P->info.deskripsi;
                    cout << "\nPersyaratan : " << P->info.persyaratan;
                    cout << "\nGaji        : Rp" << P->info.gaji << endl;
                } else {
                    cout << "Lowongan tidak ditemukan." << endl;
                }
                break;
            }
            case 4:
                cout << "Masukkan ID Lowongan: ";
                getline(cin, id);
                if (cariLowongan(LL, id) == Nil) {
                    cout << "Lowongan tidak ditemukan." << endl;
                    break;
                }
                cout << "Nama Perusahaan     : ";
                getline(cin, X.perusahaan);
                cout << "Posisi Pekerjaan    : ";
                getline(cin, X.posisi);
                cout << "Deskripsi Pekerjaan : ";
                getline(cin, X.deskripsi);
                cout << "Persyaratan         : ";
                getline(cin, X.persyaratan);
                cout << "Gaji                : ";
                cin >> X.gaji;
                cin.ignore(1000, '\n');
                if (updateLowongan(LL, id, X)) {
                    cout << "Data lowongan berhasil diperbarui." << endl;
                }
                break;
            case 5:
                cout << "Masukkan ID Lowongan: ";
                getline(cin, id);
                if (hapusLowongan(LL, LP, id)) {
                    cout << "Lowongan dan seluruh lamaran terkait berhasil dihapus." << endl;
                } else {
                    cout << "Lowongan tidak ditemukan." << endl;
                }
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);
}

void menuLamaran(ListPelamar &LP, ListLowongan &LL) {
    int pilihan;
    int pilihanStatus;
    string idPelamar, idLowongan, idLamaran, status;
    Lamaran X;
    do {
        cout << "\n===== MENU PENGELOLAAN LAMARAN =====";
        cout << "\n1. Buat Lamaran";
        cout << "\n2. Tampilkan Seluruh Lamaran";
        cout << "\n3. Riwayat Lamaran Pelamar";
        cout << "\n4. Daftar Pelamar Berdasarkan Lowongan";
        cout << "\n5. Update Status Lamaran";
        cout << "\n6. Hapus Lamaran";
        cout << "\n0. Kembali";
        cout << "\nPilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');
        switch (pilihan) {
            case 1:
                cout << "ID Pelamar  : ";
                getline(cin, idPelamar);
                cout << "ID Lowongan : ";
                getline(cin, X.idLowongan);
                cout << "ID Lamaran  : ";
                getline(cin, X.idLamaran);
                cout << "Tanggal     : ";
                getline(cin, X.tanggal);
                X.status = "Menunggu";
                if (tambahLamaran(LP, LL, idPelamar, X)) {
                    cout << "Lamaran berhasil dibuat." << endl;
                } else {
                    cout << "Lamaran gagal dibuat. Periksa ID pelamar, lowongan, dan ID lamaran." << endl;
                }
                break;
            case 2:
                tampilLamaran(LP, LL);
                break;
            case 3:
                cout << "Masukkan ID Pelamar: ";
                getline(cin, idPelamar);
                riwayatLamaran(LP, LL, idPelamar);
                break;
            case 4:
                cout << "Masukkan ID Lowongan: ";
                getline(cin, idLowongan);
                pelamarBerdasarkanLowongan(LP, LL, idLowongan);
                break;
            case 5:
                cout << "Masukkan ID Lamaran: ";
                getline(cin, idLamaran);
                cout << "\n1. Menunggu";
                cout << "\n2. Diterima";
                cout << "\n3. Ditolak";
                cout << "\nPilihan status: ";
                cin >> pilihanStatus;
                cin.ignore(1000, '\n');
                if (pilihanStatus == 1) {
                    status = "Menunggu";
                } else if (pilihanStatus == 2) {
                    status = "Diterima";
                } else if (pilihanStatus == 3) {
                    status = "Ditolak";
                } else {
                    cout << "Pilihan status tidak valid." << endl;
                    break;
                }
                if (updateStatusLamaran(LP, idLamaran, status)) {
                    cout << "Status lamaran berhasil diperbarui." << endl;
                } else {
                    cout << "Lamaran tidak ditemukan." << endl;
                }
                break;
            case 6:
                cout << "Masukkan ID Lamaran: ";
                getline(cin, idLamaran);
                if (hapusLamaran(LP, idLamaran)) {
                    cout << "Lamaran berhasil dihapus." << endl;
                } else {
                    cout << "Lamaran tidak ditemukan." << endl;
                }
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);
}

int main() {
    ListPelamar LP;
    ListLowongan LL;
    createListPelamar(LP);
    createListLowongan(LL);
    int pilihan;
    do {
        cout << "\n====================================";
        cout << "\n       PROGRAM LAMARAN KERJA";
        cout << "\n        PELAMAR - LOWONGAN";
        cout << "\n====================================";
        cout << "\n1. Pengelolaan Data Pelamar";
        cout << "\n2. Pengelolaan Data Lowongan";
        cout << "\n3. Pengelolaan Data Lamaran";
        cout << "\n0. Keluar";
        cout << "\n====================================";
        cout << "\nPilihan: ";
        cin >> pilihan;
        cin.ignore(1000, '\n');
        switch (pilihan) {
            case 1:
                menuPelamar(LP);
                break;
            case 2:
                menuLowongan(LL, LP);
                break;
            case 3:
                menuLamaran(LP, LL);
                break;
            case 0:
                hapusSemuaData(LP, LL);
                cout << "Program selesai. Seluruh memori telah dibebaskan." << endl;
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);
    return 0;
}

    
