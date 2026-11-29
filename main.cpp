#include <iostream>
#include "antrean.h"
#include "riwayat.h"
#include "input.h"
using namespace std;

static void tampilMenuUtama(const Antrean &Q, const Riwayat &R) {
    cout << "\n==============================================\n";
    cout << "        SISTEM ANTREAN BENGKEL (CLI)\n";
    cout << "==============================================\n";
    cout << " Antrean aktif: " << Q.jumlah << " | Riwayat selesai: " << R.jumlah << "\n";
    cout << "----------------------------------------------\n";
    cout << " 1. Tambah antrean baru\n";
    cout << " 2. Lihat detail antrean\n";
    cout << " 3. Ubah data antrean\n";
    cout << " 4. Batalkan antrean (hapus berdasarkan ID)\n";
    cout << " 5. Layani antrean terdepan\n";
    cout << " 6. Cari data antrean\n";
    cout << " 7. Tampilkan seluruh antrean\n";
    cout << " 8. Riwayat layanan selesai\n";
    cout << " 0. Keluar\n";
    cout << "----------------------------------------------\n";
}

static void menuTambah(Antrean &Q, const Riwayat &R) {
    cout << "\n--- TAMBAH ANTREAN ---\n";
    Pelanggan p;
    p.id = bacaId("ID antrean (1-6 huruf/angka)  : ");
    if (searchById(Q, p.id) != nullptr || isIdInHistory(R, p.id)) {
        cout << "Gagal: ID " << p.id << " sudah digunakan!\n";
        return;
    }
    p.name = bacaNama("Nama pelanggan               : ");
    p.plate = bacaPlat("Plat nomor kendaraan         : ");
    p.layanan = pilihLayanan();
    p.status = "Menunggu";
    if (addLast(Q, p))
        cout << "Berhasil! " << p.name << " masuk antrean ke-" << Q.jumlah << ".\n";
    else
        cout << "Gagal menambahkan data.\n";
}

static void menuDetail(const Antrean &Q) {
    cout << "\n--- DETAIL ANTREAN ---\n";
    if (isEmptyAntrean(Q)) {
        cout << "Antrean kosong, tidak ada data untuk ditampilkan.\n";
        return;
    }
    string id = toUpper(bacaKata("Masukkan ID antrean: "));
    NodeAntrean *n = searchById(Q, id);
    if (n == nullptr) {
        cout << "Data dengan ID " << id << " tidak ditemukan.\n";
        return;
    }
    printDetails(n->info, posisiAntrean(Q, id));
}

static void menuUbah(Antrean &Q) {
    cout << "\n--- UBAH DATA ANTREAN ---\n";
    if (isEmptyAntrean(Q)) {
        cout << "Antrean kosong, tidak ada data yang bisa diubah.\n";
        return;
    }
    string id = toUpper(bacaKata("Masukkan ID antrean yang diubah: "));
    NodeAntrean *n = searchById(Q, id);
    if (n == nullptr) {
        cout << "Data dengan ID " << id << " tidak ditemukan.\n";
        return;
    }
    int pilih;
    do {
        cout << "\nData saat ini:\n";
        printDetails(n->info, posisiAntrean(Q, id));
        cout << "\nBagian yang diubah: 1. Nama  2. Plat  3. Layanan  0. Selesai\n";
        pilih = bacaInt("Pilih: ", 0, 3);
        if (pilih == 1) updateData(Q, id, 1, bacaNama("Nama baru: "));
        else if (pilih == 2) updateData(Q, id, 2, bacaPlat("Plat baru: "));
        else if (pilih == 3) updateData(Q, id, 3, pilihLayanan());
        if (pilih != 0) cout << "Data berhasil diperbarui.\n";
    } while (pilih != 0);
}

static void menuBatal(Antrean &Q) {
    cout << "\n--- BATALKAN ANTREAN ---\n";
    if (isEmptyAntrean(Q)) {
        cout << "Antrean kosong, tidak ada data yang bisa dihapus.\n";
        return;
    }
    string id = toUpper(bacaKata("Masukkan ID antrean yang dibatalkan: "));
    NodeAntrean *n = searchById(Q, id);
    if (n == nullptr) {
        cout << "Data dengan ID " << id << " tidak ditemukan.\n";
        return;
    }
    printDetails(n->info, posisiAntrean(Q, id));
    if (!bacaKonfirmasi("Yakin batalkan antrean ini?")) {
        cout << "Pembatalan dibatalkan.\n";
        return;
    }
    Pelanggan hasil;
    if (deleteById(Q, id, hasil))
        cout << "Antrean " << hasil.id << " (" << hasil.name << ") berhasil dihapus.\n";
}

static void menuLayani(Antrean &Q, Riwayat &R) {
    cout << "\n--- LAYANI ANTREAN TERDEPAN ---\n";
    if (isEmptyAntrean(Q)) {
        cout << "Antrean kosong, tidak ada kendaraan yang bisa dilayani.\n";
        return;
    }
    printDetails(Q.head->info, 1);
    if (!bacaKonfirmasi("Layani dan tandai selesai?")) {
        cout << "Dibatalkan.\n";
        return;
    }
    Pelanggan p;
    deleteFirst(Q, p);
    p.status = "Selesai";
    push(R, p);
    cout << "Layanan untuk " << p.name << " (" << p.plate << ") selesai dan dicatat ke riwayat.\n";
}

static void menuCari(const Antrean &Q) {
    int pilih;
    do {
        cout << "\n--- CARI DATA ANTREAN ---\n";
        cout << "1. Berdasarkan ID\n2. Berdasarkan Nama\n3. Berdasarkan Plat\n"
                "4. Berdasarkan Layanan\n0. Kembali\n";
        pilih = bacaInt("Pilih: ", 0, 4);
        if (pilih == 0) break;
        if (isEmptyAntrean(Q)) {
            cout << "Antrean kosong, tidak ada data untuk dicari.\n";
            continue;
        }
        string kata = bacaKata("Kata kunci: ");
        cout << "\n";
        int n = findData(Q, pilih, kata);
        if (n == 0) cout << "Data dengan kata kunci \"" << kata << "\" tidak ditemukan.\n";
        else cout << "Ditemukan " << n << " data.\n";
    } while (pilih != 0);
}

static void menuRiwayat(Antrean &Q, Riwayat &R) {
    int pilih;
    do {
        cout << "\n--- RIWAYAT LAYANAN SELESAI ---\n";
        cout << "1. Tampilkan riwayat\n2. Batalkan layanan terakhir (kembalikan ke antrean terdepan)\n0. Kembali\n";
        pilih = bacaInt("Pilih: ", 0, 2);
        if (pilih == 1) {
            showHistory(R);
        } else if (pilih == 2) {
            if (isHistoryEmpty(R)) {
                cout << "Riwayat kosong, tidak ada yang bisa dibatalkan.\n";
                continue;
            }
            Pelanggan p;
            pop(R, p);
            p.status = "Menunggu";
            if (addLast(Q, p)) {
                cout << p.name << " (" << p.id << ") dikembalikan ke antrean terdepan.\n";
            } else {
                push(R, p); // gagal (ID bentrok), kembalikan ke riwayat
                p.status = "Selesai";
                cout << "Gagal: ID sudah ada di antrean.\n";
            }
        }
    } while (pilih != 0);
}

int main() {
    Antrean Q;
    Riwayat R;
    createAntrean(Q);
    createHistory(R);

    int pilih;
    do {
        tampilMenuUtama(Q, R);
        pilih = bacaInt("Pilih menu (0-8): ", 0, 8);
        switch (pilih) {
            case 1: menuTambah(Q, R); break;
            case 2: menuDetail(Q); break;
            case 3: menuUbah(Q); break;
            case 4: menuBatal(Q); break;
            case 5: menuLayani(Q, R); break;
            case 6: menuCari(Q); break;
            case 7: cout << "\n--- DAFTAR ANTREAN ---\n"; showAllData(Q); break;
            case 8: menuRiwayat(Q, R); break;
            case 0: cout << "\nTerima kasih. Program selesai.\n"; break;
        }
        if (pilih != 0) tekanEnter();
    } while (pilih != 0);

    deleteAllData(Q);
    deleteAllHistory(R);
    return 0;
}