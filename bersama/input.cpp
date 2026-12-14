#include "reservasi.h"
#include <iostream>
#include <sstream>

bool bacaTeks(const std::string& label, std::string& outHasil) {
    while (true) {
        std::cout << label;
        std::string baris;
        if (!std::getline(std::cin, baris)) {
            return false;
        }
        std::size_t awal = baris.find_first_not_of(" \t\r\n");
        if (awal != std::string::npos) {
            std::size_t akhir = baris.find_last_not_of(" \t\r\n");
            outHasil = baris.substr(awal, akhir - awal + 1);
            return true;
        }
        std::cout << "Input tidak boleh kosong. Silakan ulangi.\n";
    }
}

bool bacaAngka(const std::string& label, int minVal, int maxVal, int& outHasil) {
    while (true) {
        std::string teks;
        if (!bacaTeks(label, teks)) {
            return false;
        }
        std::stringstream ss(teks);
        int nilai = 0;
        char sisa = '\0';
        if ((ss >> nilai) && !(ss >> sisa) && nilai >= minVal && nilai <= maxVal) {
            outHasil = nilai;
            return true;
        }
        std::cout << "Masukkan angka antara " << minVal << " sampai " << maxVal << ".\n";
    }
}
