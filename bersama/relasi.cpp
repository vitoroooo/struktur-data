#include "reservasi.h"
#include <iostream>

void createListRelasi(ListRelasi& LR) {
    LR.first = nullptr;
}

adrRelasi alokasiRelasi(const InfoRelasi& info, adrMeja parent, adrPelanggan child) {
    adrRelasi r = new ElmRelasi;
    r->info = info;
    r->parent = parent;
    r->child = child;
    r->next = nullptr;
    return r;
}

void deleteRelasiByMeja(ListRelasi& LR, adrMeja p) {
    adrRelasi prev = nullptr;
    adrRelasi curr = LR.first;
    while (curr != nullptr) {
        if (curr->parent == p) {
            adrRelasi hapus = curr;
            if (prev == nullptr) {
                LR.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr = curr->next;
            delete hapus;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

void deleteRelasiByPelanggan(ListRelasi& LR, adrPelanggan c) {
    adrRelasi prev = nullptr;
    adrRelasi curr = LR.first;
    while (curr != nullptr) {
        if (curr->child == c) {
            adrRelasi hapus = curr;
            if (prev == nullptr) {
                LR.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr = curr->next;
            delete hapus;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

void clearListRelasi(ListRelasi& LR) {
    while (LR.first != nullptr) {
        adrRelasi hapus = LR.first;
        LR.first = hapus->next;
        delete hapus;
    }
}

std::string buatIdRelasi(const ListRelasi& LR) {
    int terbesar = 0;
    adrRelasi curr = LR.first;
    while (curr != nullptr) {
        int nomor = std::stoi(curr->info.idRelasi.substr(1));
        if (nomor > terbesar) {
            terbesar = nomor;
        }
        curr = curr->next;
    }
    return "R" + std::to_string(terbesar + 1);
}

void tampilInfoRelasi(const InfoRelasi& info) {
    std::cout << "Reservasi " << info.idRelasi << " | " << info.tanggal << " " << info.jam
              << " | " << info.jumlahTamu << " tamu | Status: " << info.statusReservasi << "\n";
}
