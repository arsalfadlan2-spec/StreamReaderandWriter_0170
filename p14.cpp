#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <stdexcept>

using namespace std;

// Class TokoElektronik untuk manajemen Etalase (Kapasitas Maksimal 3)
class TokoElektronik {
private:
    array<string, 3> etalase;

public:
    // Constructor untuk menginisialisasi data awal etalase secara otomatis
    TokoElektronik() {
        etalase[0] = "Laptop ASUS ROG";
        etalase[1] = "Smartphone Samsung S24";
        etalase[2] = "Smart TV LG 4K";
    }

    // Method untuk mengambil produk dari etalase dengan pengecekan indeks (.at())
    string ambilProduk(size_t nomorRak) {
        try {
            // Menggunakan .at() untuk memicu std::out_of_range secara otomatis jika indeks tidak valid
            return etalase.at(nomorRak);
        }
        catch (const out_of_range& e) {
            // Menangkap out_of_range bawaan dan melemparkan exception kustom berupa runtime_error
            throw runtime_error("Gagal Mengambil Barang : Rak nomor " + to_string(nomorRak) + " kosong atau tidak tersedia!");
        }
    }
};

// Fungsi-fungsi Pendukung untuk Manajemen Gudang Berbasis File (CRUD)
const string FILE_GUDANG = "gudang.txt";

void tambahBarangGudang() {
    ofstream fileOut(FILE_GUDANG, ios::app);
    if (!fileOut) {
        cout << "Error: Gagal membuka file gudang!" << endl;
        return;
    }
    
    string namaBarang;
    cout << "Masukkan nama barang baru: ";
    cin.ignore();
    getline(cin, namaBarang);
    
    if (!namaBarang.empty()) {
        fileOut << namaBarang << endl;
        cout << "Sukses: Berhasil menambahkan '" << namaBarang << "' ke gudang." << endl;
    }
    fileOut.close();
}

void tampilkanGudang() {
    ifstream fileIn(FILE_GUDANG);
    if (!fileIn) {
        cout << "Gudang masih kosong (File belum terbentuk)." << endl;
        return;
    }
    
    string namaBarang;
    size_t indeks = 1;
    cout << "\n=== DAFTAR BARANG DI GUDANG ===" << endl;
    while (getline(fileIn, namaBarang)) {
        cout << indeks << ". " << namaBarang << endl;
        indeks++;
    }
    
    if (indeks == 1) {
        cout << "Tidak ada data barang di dalam gudang." << endl;
    }
    fileIn.close();
}

void updateBarangGudang() {
    ifstream fileIn(FILE_GUDANG);
    if (!fileIn) {
        cout << "Gudang kosong, tidak ada data yang bisa diubah." << endl;
        return;
    }

    tampilkanGudang();
    size_t targetNo;
    cout << "Masukkan nomor barang yang ingin diubah: ";
    cin >> targetNo;

    ofstream fileTmp("temp.txt");
    string namaBarang;
    size_t barisSekarang = 1;
    bool ditemukan = false;

    while (getline(fileIn, namaBarang)) {
        if (barisSekarang == targetNo) {
            string namaBaru;
            cout << "Masukkan nama baru untuk '" << namaBarang << "': ";
            cin.ignore();
            getline(cin, namaBaru);
            fileTmp << namaBaru << endl;
            ditemukan = true;
        } else {
            fileTmp << namaBaru = namaBarang << endl;
        }
        barisSekarang++;
    }

    fileIn.close();
    fileTmp.close();

    remove(FILE_GUDANG.c_str());
    rename("temp.txt", FILE_GUDANG.c_str());

    if (ditemukan) {
        cout << "Sukses: Data barang berhasil diperbarui." << endl;
    } else {
        cout << "Gagal: Nomor barang tidak ditemukan." << endl;
    }
}

void hapusBarangGudang() {
    ifstream fileIn(FILE_GUDANG);
    if (!fileIn) {
        cout << "Gudang kosong, tidak ada data yang bisa dihapus." << endl;
        return;
    }

    tampilkanGudang();
    size_t targetNo;
    cout << "Masukkan nomor barang yang ingin dihapus: ";
    cin >> targetNo;

    ofstream fileTmp("temp.txt");
    string namaBarang;
    size_t barisSekarang = 1;
    bool ditemukan = false;

    while (getline(fileIn, namaBarang)) {
        if (barisSekarang == targetNo) {
            ditemukan = true; // Dilewati, tidak ditulis ke file sementara
            cout << "Sukses: Berhasil menghapus '" << namaBarang << "' dari gudang." << endl;
        } else {
            fileTmp << namaBarang << endl;
        }
        barisSekarang++;
    }

    fileIn.close();
    fileTmp.close();

    remove(FILE_GUDANG.c_str());
    rename("temp.txt", FILE_GUDANG.c_str());

    if (!ditemukan) {
        cout << "Gagal: Nomor barang tidak ditemukan." << endl;
    }
}

// Fungsi Main sebagai Menu Interaktif CLI
int main() {
    TokoElektronik toko;
    int pilihanMenu;

    do {
        cout << "\n=========================================" << endl;
        cout << "   DIGITALISASI TOKO \"GIBRAN JAYA\"" << endl;
        cout << "=========================================" << endl;
        cout << "1. Cek Etalase Toko (Exception Demo)" << endl;
        cout << "2. Gudang: Tambah Data Barang (Create)" << endl;
        cout << "3. Gudang: Tampilkan Semua Barang (Read)" << endl;
        cout << "4. Gudang: Ubah Data Barang (Update)" << endl;
        cout << "5. Gudang: Hapus Data Barang (Delete)" << endl;
        cout << "6. Keluar Program" << endl;
        cout << "Pilih menu (1-6): ";
        cin >> pilihanMenu;

        switch (pilihanMenu) {
            case 1: {
                size_t rak;
                cout << "\n[INFO] Etalase memiliki 3 Rak (Nomor 0, 1, dan 2)." << endl;
                cout << "Masukkan nomor rak yang ingin diakses: ";
                cin >> rak;
                try {
                    string barang = toko.ambilProduk(rak);
                    cout << "Sukses Mengambil Barang: '" << barang << "' ditemukan di rak " << rak << "." << endl;
                }
                catch (const runtime_error& e) {
                    // Menangkap kustom error yang dilempar oleh class
                    cout << "\n[TERJADI ERROR ENKAPSULASI]" << endl;
                    cout << e.what() << endl;
                }
                break;
            }
            case 2:
                tambahBarangGudang();
                break;
            case 3:
                tampilkanGudang();
                break;
            case 4:
                updateBarangGudang();
                break;
            case 5:
                hapusBarangGudang();
                break;
            case 6:
                cout << "Terima kasih telah menggunakan sistem manajemen Gibran Jaya!" << endl;
                break;
            default:
                cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
        }
    } while (pilihanMenu != 6);

    return 0;
};