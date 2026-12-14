#include "reservasi.h"
#include <iostream>

void prosesMenuPelanggan(int pilihan, ListPelanggan& LC, ListRelasi& LR) {
    if (pilihan == 5) {
        Pelanggan d;
        std::cout << "\n--- Tambah Data Pelanggan ---\n";
        if (!bacaTeks("ID Pelanggan (contoh P001): ", d.idPelanggan)) return;
        if (!bacaTeks("Nama Pelanggan: ", d.nama)) return;
        if (!bacaTeks("No Telepon: ", d.noTelepon)) return;
        if (!bacaTeks("Tipe Member (Reguler/VIP): ", d.tipeMember)) return;
        adrPelanggan node = alokasiPelanggan(d);
        if (insertPelanggan(LC, node)) {
            std::cout << "Pelanggan " << d.idPelanggan << " berhasil ditambahkan.\n";
        } else {
            delete node;
            std::cout << "Gagal: ID pelanggan " << d.idPelanggan << " sudah terdaftar.\n";
        }
    } else if (pilihan == 6) {
        std::cout << "\n--- Hapus Data Pelanggan ---\n";
        if (LC.first == nullptr) { std::cout << "Daftar pelanggan masih kosong.\n"; return; }
        std::string id;
        if (!bacaTeks("ID Pelanggan yang dihapus: ", id)) return;
        if (deletePelanggan(LC, LR, id)) {
            std::cout << "Pelanggan " << id << " beserta relasinya berhasil dihapus.\n";
        } else {
            std::cout << "Pelanggan dengan ID " << id << " tidak ditemukan.\n";
        }
    } else if (pilihan == 7) {
        std::cout << "\n--- Cari Data Pelanggan ---\n";
        if (LC.first == nullptr) { std::cout << "Daftar pelanggan masih kosong.\n"; return; }
        std::string id;
        if (!bacaTeks("Masukkan ID Pelanggan: ", id)) return;
        adrPelanggan h = findPelanggan(LC, id);
        if (h == nullptr) {
            std::cout << "Pelanggan dengan ID " << id << " tidak ditemukan.\n";
        } else {
            std::cout << "Data ditemukan:\n"
                      << "  ID Pelanggan : " << h->info.idPelanggan << "\n"
                      << "  Nama         : " << h->info.nama << "\n"
                      << "  No Telepon   : " << h->info.noTelepon << "\n"
                      << "  Tipe Member  : " << h->info.tipeMember << "\n";
        }
    } else if (pilihan == 8) {
        std::cout << "\n--- Daftar Semua Pelanggan ---\n";
        showAllPelanggan(LC);
    }
}
