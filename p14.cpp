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
            throw runtime_error("Gagal Mengambil Barang : Rak nomor [" + to_string(nomorRak) + "] kosong atau tidak tersedia!");
        }
    }
};

// Nama file konstan untuk basis data gudang
const string FILE_GUDANG = "gudang.txt";

// C - Create (Tambah data barang baru ke dalam file)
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

// R - Read (Membaca dan menampilkan seluruh data dari file)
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

// U - Update (Mengubah baris data spesifik di dalam file)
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
            fileTmp << namaBarang << endl;
        }
        barisSekarang++;
    }

    fileIn.close();
    fileTmp.close();

    // Mengganti file lama dengan file temporer yang sudah diperbarui
    remove(FILE_GUDANG.c_str());
    rename("temp.txt", FILE_GUDANG.c_str());

    if (ditemukan) {
        cout << "Sukses: Data barang berhasil diperbarui." << endl;
    } else {
        cout << "Gagal: Nomor barang tidak ditemukan." << endl;
    }
}

//