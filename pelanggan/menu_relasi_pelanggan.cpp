#include "reservasi.h"
#include <iostream>

static void hapusReservasi(ListMeja& LP, ListPelanggan& LC, ListRelasi& LR) {
    std::cout << "\n--- Hapus Reservasi ---\n";
    if (LR.first == nullptr) { std::cout << "Belum ada reservasi.\n"; return; }
    adrMeja p = pilihMeja(LP, "ID Meja: ");
    if (p == nullptr) return;
    adrPelanggan c = pilihPelanggan(LC, "ID Pelanggan: ");
    if (c == nullptr) return;
    if (deleteRelasi(LR, p, c)) {
        std::cout << "Reservasi meja " << p->info.idMeja << " untuk pelanggan "
                  << c->info.idPelanggan << " berhasil dihapus.\n";
    } else {
        std::cout << "Meja " << p->info.idMeja << " dan pelanggan " << c->info.idPelanggan
                  << " tidak berelasi.\n";
    }
}

static void gantiMeja(ListMeja& LP, ListPelanggan& LC, ListRelasi& LR) {
    std::cout << "\n--- Ganti Meja pada Pelanggan Tertentu ---\n";
    adrPelanggan c = pilihPelanggan(LC, "ID Pelanggan: ");
    if (c == nullptr) return;
    adrMeja lama = pilihMeja(LP, "ID Meja lama: ");
    if (lama == nullptr) return;
    adrMeja baru = pilihMeja(LP, "ID Meja baru: ");
    if (baru == nullptr) return;
    adrRelasi r = findRelasi(LR, lama, c);
    if (r == nullptr || findRelasi(LR, baru, c) != nullptr) {
        std::cout << "Gagal: relasi lama tidak ditemukan atau relasi baru sudah ada.\n";
    } else if (r->info.jumlahTamu > baru->info.kapasitas) {
        std::cout << "Gagal: jumlah tamu (" << r->info.jumlahTamu
                  << ") melebihi kapasitas meja " << baru->info.idMeja << ".\n";
    } else {
        editRelasiGantiMeja(LR, c, lama, baru);
        std::cout << "Reservasi pelanggan " << c->info.idPelanggan << " dipindahkan dari meja "
                  << lama->info.idMeja << " ke " << baru->info.idMeja << ".\n";
    }
}

void prosesMenuRelasiPelanggan(int pilihan, ListMeja& LP, ListPelanggan& LC, ListRelasi& LR) {
    if (pilihan == 16) {
        hapusReservasi(LP, LC, LR);
    } else if (pilihan == 17) {
        gantiMeja(LP, LC, LR);
    }
}
