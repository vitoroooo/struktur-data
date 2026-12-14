#include "reservasi.h"
#include <iostream>

int countPelangganDariMeja(const ListRelasi& LR, adrMeja p) {
    int jumlah = 0;
    adrRelasi curr = LR.first;
    while (curr != nullptr) {
        if (curr->parent == p) {
            jumlah++;
        }
        curr = curr->next;
    }
    return jumlah;
}

int countMejaTanpaReservasi(const ListMeja& LP, const ListRelasi& LR) {
    int jumlah = 0;
    adrMeja curr = LP.first;
    while (curr != nullptr) {
        if (countPelangganDariMeja(LR, curr) == 0) {
            jumlah++;
        }
        curr = curr->next;
    }
    return jumlah;
}

static void tampilDaftarPelanggan(const ListRelasi& LR, adrMeja p, bool denganInfo) {
    int nomor = 1;
    adrRelasi curr = LR.first;
    while (curr != nullptr) {
        if (curr->parent == p) {
            std::cout << "  " << nomor << ". [" << curr->child->info.idPelanggan << "] "
                      << curr->child->info.nama << " | Telp: " << curr->child->info.noTelepon
                      << " | Member: " << curr->child->info.tipeMember << "\n";
            if (denganInfo) {
                std::cout << "     ";
                tampilInfoRelasi(curr->info);
            }
            nomor++;
        }
        curr = curr->next;
    }
    if (nomor == 1) {
        std::cout << "  (belum ada pelanggan)\n";
    }
}

void showPelangganDariMeja(const ListRelasi& LR, adrMeja p) {
    tampilDaftarPelanggan(LR, p, false);
}

void showMejaDenganPelanggan(const ListMeja& LP, const ListRelasi& LR) {
    if (LP.first == nullptr) {
        std::cout << "Daftar meja masih kosong.\n";
        return;
    }
    adrMeja curr = LP.first;
    while (curr != nullptr) {
        std::cout << "Meja [" << curr->info.idMeja << "] " << curr->info.area
                  << " | Kapasitas: " << curr->info.kapasitas << " kursi\n";
        tampilDaftarPelanggan(LR, curr, true);
        curr = curr->next;
    }
}
