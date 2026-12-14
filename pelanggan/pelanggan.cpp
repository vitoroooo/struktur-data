#include "reservasi.h"
#include <iostream>

void createListPelanggan(ListPelanggan& LC) {
    LC.first = nullptr;
}

adrPelanggan alokasiPelanggan(const Pelanggan& data) {
    adrPelanggan c = new ElmPelanggan;
    c->info = data;
    c->next = nullptr;
    return c;
}

adrPelanggan findPelanggan(const ListPelanggan& LC, const std::string& idPelanggan) {
    adrPelanggan curr = LC.first;
    while (curr != nullptr) {
        if (curr->info.idPelanggan == idPelanggan) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool insertPelanggan(ListPelanggan& LC, adrPelanggan c) {
    if (c == nullptr || findPelanggan(LC, c->info.idPelanggan) != nullptr) {
        return false;
    }
    if (LC.first == nullptr) {
        LC.first = c;
        return true;
    }
    adrPelanggan curr = LC.first;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    curr->next = c;
    return true;
}

bool deletePelanggan(ListPelanggan& LC, ListRelasi& LR, const std::string& idPelanggan) {
    adrPelanggan prev = nullptr;
    adrPelanggan curr = LC.first;
    while (curr != nullptr && curr->info.idPelanggan != idPelanggan) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        return false;
    }
    deleteRelasiByPelanggan(LR, curr);
    if (prev == nullptr) {
        LC.first = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    return true;
}

void showAllPelanggan(const ListPelanggan& LC) {
    if (LC.first == nullptr) {
        std::cout << "Daftar pelanggan masih kosong.\n";
        return;
    }
    int nomor = 1;
    adrPelanggan curr = LC.first;
    while (curr != nullptr) {
        std::cout << nomor << ". [" << curr->info.idPelanggan << "] "
                  << curr->info.nama << " | Telp: " << curr->info.noTelepon
                  << " | Member: " << curr->info.tipeMember << "\n";
        curr = curr->next;
        nomor++;
    }
}

void clearListPelanggan(ListPelanggan& LC) {
    while (LC.first != nullptr) {
        adrPelanggan hapus = LC.first;
        LC.first = hapus->next;
        delete hapus;
    }
}
