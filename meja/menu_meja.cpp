#include "reservasi.h"
#include <iostream>

void prosesMenuMeja(int pilihan, ListMeja& LP, ListRelasi& LR) {
    if (pilihan == 1) {
        Meja d;
        std::cout << "\n--- Tambah Data Meja ---\n";
        if (!bacaTeks("ID Meja (contoh M01): ", d.idMeja)) return;
        if (!bacaTeks("Area (Indoor/Outdoor/VIP Room): ", d.area)) return;
        if (!bacaAngka("Kapasitas kursi (1-50): ", 1, 50, d.kapasitas)) return;
        adrMeja node = alokasiMeja(d);
        if (insertMeja(LP, node)) {
            std::cout << "Meja " << d.idMeja << " berhasil ditambahkan.\n";
        } else {
            delete node;
            std::cout << "Gagal: ID meja " << d.idMeja << " sudah terdaftar.\n";
        }
    } else if (pilihan == 2) {
        std::cout << "\n--- Hapus Data Meja ---\n";
        if (LP.first == nullptr) { std::cout << "Daftar meja masih kosong.\n"; return; }
        std::string id;
        if (!bacaTeks("ID Meja yang dihapus: ", id)) return;
        if (deleteMeja(LP, LR, id)) {
            std::cout << "Meja " << id << " beserta relasinya berhasil dihapus.\n";
        } else {
            std::cout << "Meja dengan ID " << id << " tidak ditemukan.\n";
        }
    } else if (pilihan == 3) {
        std::cout << "\n--- Cari Data Meja ---\n";
        if (LP.first == nullptr) { std::cout << "Daftar meja masih kosong.\n"; return; }
        std::string id;
        if (!bacaTeks("Masukkan ID Meja: ", id)) return;
        adrMeja h = findMeja(LP, id);
        if (h == nullptr) {
            std::cout << "Meja dengan ID " << id << " tidak ditemukan.\n";
        } else {
            std::cout << "Data ditemukan:\n"
                      << "  ID Meja   : " << h->info.idMeja << "\n"
                      << "  Area      : " << h->info.area << "\n"
                      << "  Kapasitas : " << h->info.kapasitas << " kursi\n"
                      << "  Status    : "
                      << (h->info.statusTersedia ? "Tersedia" : "Tidak Tersedia") << "\n";
        }
    } else if (pilihan == 4) {
        std::cout << "\n--- Daftar Semua Meja ---\n";
        showAllMeja(LP);
    }
}
