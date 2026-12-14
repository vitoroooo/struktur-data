#include "reservasi.h"

bool deleteRelasi(ListRelasi& LR, adrMeja p, adrPelanggan c) {
    adrRelasi prev = nullptr;
    adrRelasi curr = LR.first;
    while (curr != nullptr && !(curr->parent == p && curr->child == c)) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        return false;
    }
    if (prev == nullptr) {
        LR.first = curr->next;
    } else {
        prev->next = curr->next;
    }
    delete curr;
    return true;
}

bool editRelasiGantiMeja(ListRelasi& LR, adrPelanggan c, adrMeja lama, adrMeja baru) {
    adrRelasi r = findRelasi(LR, lama, c);
    if (r == nullptr || baru == nullptr || findRelasi(LR, baru, c) != nullptr) {
        return false;
    }
    r->parent = baru;
    return true;
}
