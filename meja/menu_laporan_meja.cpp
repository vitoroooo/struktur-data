#include "reservasi.h"
#include <iostream>

void prosesMenuLaporanMeja(int pilihan, ListMeja& LP, ListRelasi& LR) {
    if (pilihan == 12) {
        std::cout << "\n--- Pelanggan dari Meja Tertentu ---\n";
        adrMeja p = pilihMeja(LP, "ID Meja: ");
        if (p == nullptr) return;
        std::cout << "Pelanggan yang memesan meja " << p->info.idMeja << ":\n";
        showPelangganDariMeja(LR, p);
    } else if (pilihan == 13) {
        std::cout << "\n--- Semua Meja beserta Pelanggan dan Info Reservasi ---\n";
        showMejaDenganPelanggan(LP, LR);
    } else if (pilihan == 14) {
        std::cout << "\n--- Jumlah Pelanggan pada Meja Tertentu ---\n";
        adrMeja p = pilihMeja(LP, "ID Meja: ");
        if (p == nullptr) return;
        std::cout << "Meja " << p->info.idMeja << " dipesan oleh "
                  << countPelangganDariMeja(LR, p) << " pelanggan.\n";
    } else if (pilihan == 15) {
        std::cout << "\n--- Jumlah Meja tanpa Reservasi ---\n";
        std::cout << "Meja yang belum memiliki reservasi: "
                  << countMejaTanpaReservasi(LP, LR) << " meja.\n";
    }
}
