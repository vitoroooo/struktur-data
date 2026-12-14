#include "reservasi.h"
#include <iostream>

void prosesMenuLaporanPelanggan(int pilihan, ListPelanggan& LC, ListRelasi& LR) {
    if (pilihan == 18) {
        std::cout << "\n--- Meja dari Pelanggan Tertentu ---\n";
        adrPelanggan c = pilihPelanggan(LC, "ID Pelanggan: ");
        if (c == nullptr) return;
        std::cout << "Meja yang dipesan pelanggan " << c->info.idPelanggan << ":\n";
        showMejaDariPelanggan(LR, c);
    } else if (pilihan == 19) {
        std::cout << "\n--- Semua Pelanggan beserta Meja dan Info Reservasi ---\n";
        showPelangganDenganMeja(LC, LR);
    } else if (pilihan == 20) {
        std::cout << "\n--- Jumlah Meja milik Pelanggan Tertentu ---\n";
        adrPelanggan c = pilihPelanggan(LC, "ID Pelanggan: ");
        if (c == nullptr) return;
        std::cout << "Pelanggan " << c->info.idPelanggan << " memesan "
                  << countMejaDariPelanggan(LR, c) << " meja.\n";
    } else if (pilihan == 21) {
        std::cout << "\n--- Jumlah Pelanggan tanpa Reservasi ---\n";
        std::cout << "Pelanggan yang belum memiliki reservasi: "
                  << countPelangganTanpaReservasi(LC, LR) << " pelanggan.\n";
    }
}
