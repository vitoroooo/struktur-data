#include "reservasi.h"
#include <iostream>

int countMejaDariPelanggan(const ListRelasi& LR, adrPelanggan c) {
    int jumlah = 0;
    adrRelasi curr = LR.first;
    while (curr != nullptr) {
        if (curr->child == c) {
            jumlah++;
        }
        curr = curr->next;
    }
    return jumlah;
}

int countPelangganTanpaReservasi(const ListPelanggan& LC, const ListRelasi& LR) {
    int jumlah = 0;
    adrPelanggan curr = LC.first;
    while (curr != nullptr) {
        if (countMejaDariPelanggan(LR, curr) == 0) {
            jumlah++;
        }
        curr = curr->next;
    }
    return jumlah;
}

static void tampilDaftarMeja(const ListRelasi& LR, adrPelanggan c, bool denganInfo) {
    int nomor = 1;
    adrRelasi curr = LR.first;
    while (curr != nullptr) {
        if (curr->child == c) {
            std::cout << "  " << nomor << ". [" << curr->parent->info.idMeja << "] "
                      << curr->parent->info.area << " | Kapasitas: "
                      << curr->parent->info.kapasitas << " kursi\n";
            if (denganInfo) {
                std::cout << "     ";
                tampilInfoRelasi(curr->info);
            }
            nomor++;
        }
        curr = curr->next;
    }
    if (nomor == 1) {
        std::cout << "  (belum ada meja)\n";
    }
}

void showMejaDariPelanggan(const ListRelasi& LR, adrPelanggan c) {
    tampilDaftarMeja(LR, c, false);
}

void showPelangganDenganMeja(const ListPelanggan& LC, const ListRelasi& LR) {
    if (LC.first == nullptr) {
        std::cout << "Daftar pelanggan masih kosong.\n";
        return;
    }
    adrPelanggan curr = LC.first;
    while (curr != nullptr) {
        std::cout << "Pelanggan [" << curr->info.idPelanggan << "] " << curr->info.nama
                  << " | Member: " << curr->info.tipeMember << "\n";
        tampilDaftarMeja(LR, curr, true);
        curr = curr->next;
    }
}
