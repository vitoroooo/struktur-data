#include "reservasi.h"
#include <iostream>

void createListMeja(ListMeja& LP) {
    LP.first = nullptr;
}

adrMeja alokasiMeja(const Meja& data) {
    adrMeja p = new ElmMeja;
    p->info = data;
    p->info.statusTersedia = true;
    p->next = nullptr;
    return p;
}

adrMeja findMeja(const ListMeja& LP, const std::string& idMeja) {
    adrMeja curr = LP.first;
    while (curr != nullptr) {
        if (curr->info.idMeja == idMeja) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool insertMeja(ListMeja& LP, adrMeja p) {
    if (p == nullptr || findMeja(LP, p->info.idMeja) != nullptr) {
        return false;
    }
    if (LP.first == nullptr) {
        LP.first = p;
        return true;
    }
    adrMeja curr = LP.first;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    curr->next = p;
    return true;
}

bool deleteMeja(ListMeja& LP, ListRelasi& LR, const std::string& idMeja) {
    adrMeja prev = nullptr;
    adrMeja curr = LP.first;
    while (curr != nullptr && curr->info.idMeja != idMeja) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        return false;
    }
    deleteRelasiByMeja(LR, curr);
    if (prev == nullptr) {
        LP.first = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    return true;
}

void showAllMeja(const ListMeja& LP) {
    if (LP.first == nullptr) {
        std::cout << "Daftar meja masih kosong.\n";
        return;
    }
    int nomor = 1;
    adrMeja curr = LP.first;
    while (curr != nullptr) {
        std::cout << nomor << ". [" << curr->info.idMeja << "] "
                  << curr->info.area << " | Kapasitas: " << curr->info.kapasitas
                  << " kursi | Status: "
                  << (curr->info.statusTersedia ? "Tersedia" : "Tidak Tersedia")
                  << "\n";
        curr = curr->next;
        nomor++;
    }
}

void clearListMeja(ListMeja& LP) {
    while (LP.first != nullptr) {
        adrMeja hapus = LP.first;
        LP.first = hapus->next;
        delete hapus;
    }
}
