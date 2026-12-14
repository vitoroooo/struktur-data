#include "reservasi.h"

adrRelasi findRelasi(const ListRelasi& LR, adrMeja p, adrPelanggan c) {
    adrRelasi curr = LR.first;
    while (curr != nullptr) {
        if (curr->parent == p && curr->child == c) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool insertRelasi(ListRelasi& LR, adrRelasi r) {
    if (r == nullptr || r->parent == nullptr || r->child == nullptr
        || findRelasi(LR, r->parent, r->child) != nullptr) {
        return false;
    }
    if (LR.first == nullptr) {
        LR.first = r;
        return true;
    }
    adrRelasi curr = LR.first;
    while (curr->next != nullptr) {
        curr = curr->next;
    }
    curr->next = r;
    return true;
}

bool editRelasiGantiPelanggan(ListRelasi& LR, adrMeja p, adrPelanggan lama, adrPelanggan baru) {
    adrRelasi r = findRelasi(LR, p, lama);
    if (r == nullptr || baru == nullptr || findRelasi(LR, p, baru) != nullptr) {
        return false;
    }
    r->child = baru;
    return true;
}
