#include "reservasi.h"
#include <iostream>

adrMeja pilihMeja(const ListMeja& LP, const std::string& label) {
    if (LP.first == nullptr) {
        std::cout << "Daftar meja masih kosong.\n";
        return nullptr;
    }
    std::string id;
    if (!bacaTeks(label, id)) {
        return nullptr;
    }
    adrMeja p = findMeja(LP, id);
    if (p == nullptr) {
        std::cout << "Meja dengan ID " << id << " tidak ditemukan.\n";
    }
    return p;
}

adrPelanggan pilihPelanggan(const ListPelanggan& LC, const std::string& label) {
    if (LC.first == nullptr) {
        std::cout << "Daftar pelanggan masih kosong.\n";
        return nullptr;
    }
    std::string id;
    if (!bacaTeks(label, id)) {
        return nullptr;
    }
    adrPelanggan c = findPelanggan(LC, id);
    if (c == nullptr) {
        std::cout << "Pelanggan dengan ID " << id << " tidak ditemukan.\n";
    }
    return c;
}
