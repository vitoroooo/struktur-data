#include "reservasi.h"
#include <iostream>

static bool angkaSaja(const std::string& teks) {
    return !teks.empty() && teks.find_first_not_of("0123456789") == std::string::npos;
}

static int jumlahHari(int tahun, int bulan) {
    if (bulan == 2) {
        bool kabisat = (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
        return kabisat ? 29 : 28;
    }
    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        return 30;
    }
    return 31;
}

static bool tanggalValid(const std::string& t) {
    if (t.size() != 10 || t[4] != '-' || t[7] != '-' || !angkaSaja(t.substr(0, 4))
        || !angkaSaja(t.substr(5, 2)) || !angkaSaja(t.substr(8, 2))) {
        return false;
    }
    int tahun = std::stoi(t.substr(0, 4));
    int bulan = std::stoi(t.substr(5, 2));
    int hari = std::stoi(t.substr(8, 2));
    return bulan >= 1 && bulan <= 12 && hari >= 1 && hari <= jumlahHari(tahun, bulan);
}

static bool jamValid(const std::string& j) {
    if (j.size() != 5 || j[2] != ':' || !angkaSaja(j.substr(0, 2)) || !angkaSaja(j.substr(3, 2))) {
        return false;
    }
    return std::stoi(j.substr(0, 2)) <= 23 && std::stoi(j.substr(3, 2)) <= 59;
}

bool bacaTanggal(const std::string& label, std::string& outHasil) {
    while (true) {
        if (!bacaTeks(label, outHasil)) {
            return false;
        }
        if (tanggalValid(outHasil)) {
            return true;
        }
        std::cout << "Tanggal tidak valid. Gunakan format YYYY-MM-DD, contoh 2026-12-20.\n";
    }
}

bool bacaJam(const std::string& label, std::string& outHasil) {
    while (true) {
        if (!bacaTeks(label, outHasil)) {
            return false;
        }
        if (jamValid(outHasil)) {
            return true;
        }
        std::cout << "Jam tidak valid. Gunakan format HH:MM, contoh 19:00.\n";
    }
}
