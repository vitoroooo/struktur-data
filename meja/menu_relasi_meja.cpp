#include "reservasi.h"
#include <iostream>

static void tambahReservasi(ListMeja& LP, ListPelanggan& LC, ListRelasi& LR) {
    std::cout << "\n--- Tambah Reservasi ---\n";
    adrMeja p = pilihMeja(LP, "ID Meja: ");
    if (p == nullptr) return;
    adrPelanggan c = pilihPelanggan(LC, "ID Pelanggan: ");
    if (c == nullptr) return;
    if (findRelasi(LR, p, c) != nullptr) {
        std::cout << "Gagal: pelanggan " << c->info.idPelanggan
                  << " sudah punya reservasi di meja " << p->info.idMeja << ".\n";
        return;
    }
    InfoRelasi info;
    int status = 1;
    std::string labelTamu = "Jumlah tamu (1-" + std::to_string(p->info.kapasitas) + "): ";
    if (!bacaTanggal("Tanggal (YYYY-MM-DD): ", info.tanggal)) return;
    if (!bacaJam("Jam (HH:MM): ", info.jam)) return;
    if (!bacaAngka(labelTamu, 1, p->info.kapasitas, info.jumlahTamu)) return;
    if (!bacaAngka("Status (1 = Menunggu, 2 = Dikonfirmasi): ", 1, 2, status)) return;
    info.idRelasi = buatIdRelasi(LR);
    info.statusReservasi = (status == 1) ? "Menunggu" : "Dikonfirmasi";
    adrRelasi r = alokasiRelasi(info, p, c);
    if (insertRelasi(LR, r)) {
        std::cout << "Reservasi " << info.idRelasi << " berhasil ditambahkan.\n";
    } else {
        delete r;
        std::cout << "Gagal menambahkan reservasi.\n";
    }
}

static void cariReservasi(ListMeja& LP, ListPelanggan& LC, ListRelasi& LR) {
    std::cout << "\n--- Cari Reservasi Meja dan Pelanggan ---\n";
    adrMeja p = pilihMeja(LP, "ID Meja: ");
    if (p == nullptr) return;
    adrPelanggan c = pilihPelanggan(LC, "ID Pelanggan: ");
    if (c == nullptr) return;
    adrRelasi r = findRelasi(LR, p, c);
    if (r == nullptr) {
        std::cout << "Meja " << p->info.idMeja << " dan pelanggan " << c->info.idPelanggan
                  << " tidak berelasi.\n";
    } else {
        std::cout << "Relasi ditemukan: ";
        tampilInfoRelasi(r->info);
    }
}

static void gantiPelanggan(ListMeja& LP, ListPelanggan& LC, ListRelasi& LR) {
    std::cout << "\n--- Ganti Pelanggan pada Meja Tertentu ---\n";
    adrMeja p = pilihMeja(LP, "ID Meja: ");
    if (p == nullptr) return;
    adrPelanggan lama = pilihPelanggan(LC, "ID Pelanggan lama: ");
    if (lama == nullptr) return;
    adrPelanggan baru = pilihPelanggan(LC, "ID Pelanggan baru: ");
    if (baru == nullptr) return;
    if (editRelasiGantiPelanggan(LR, p, lama, baru)) {
        std::cout << "Reservasi meja " << p->info.idMeja << " dipindahkan dari pelanggan "
                  << lama->info.idPelanggan << " ke " << baru->info.idPelanggan << ".\n";
    } else {
        std::cout << "Gagal: relasi lama tidak ditemukan atau relasi baru sudah ada.\n";
    }
}

void prosesMenuRelasiMeja(int pilihan, ListMeja& LP, ListPelanggan& LC, ListRelasi& LR) {
    if (pilihan == 9) {
        tambahReservasi(LP, LC, LR);
    } else if (pilihan == 10) {
        cariReservasi(LP, LC, LR);
    } else if (pilihan == 11) {
        gantiPelanggan(LP, LC, LR);
    }
}
