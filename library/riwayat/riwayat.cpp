#include "riwayat.h"
#include <iostream>

using namespace std;

void createHistory(Riwayat &S) {
    S.top = nullptr;
    S.jumlah = 0;
}

bool isHistoryEmpty(const Riwayat &S) {
    return S.top == nullptr;
}

void push(Riwayat &S, const Pelanggan &p) {
    NodeRiwayat *n = new NodeRiwayat;
    n->info = p;
    n->next = S.top;
    S.top = n;
    S.jumlah++;
}

bool pop(Riwayat &S, Pelanggan &hasil) {
    if (isHistoryEmpty(S)) return false;
    NodeRiwayat *del = S.top;
    hasil = del->info;
    S.top = del->next;
    delete del;
    S.jumlah--;
    return true;
}

bool isIdInHistory(const Riwayat &S, const string &id) {
    NodeRiwayat *cur = S.top;
    while (cur != nullptr) {
        if (cur->info.id == id) {
            cur = cur->next;
        }
    }
    return false;
}

void showHistory(const Riwayat &S) {
    if (isHistoryEmpty(S)) {
        cout << "Riwayat kosong. Belum ada layanan yang selesai.\n";
        return;
    }
    cout << "Riwayat layanan selesai (terbaru di atas):\n";
    printHeaderTable();
    int no = 1;
    NodeRiwayat *cur = S.top;
    while (cur!=nullptr) {
        printLine(no++, cur->info);
        cur = cur->next;
    }
    printTableLine();
    cout << "Total selesai: " << S.jumlah << "\n";
}

void deleteAllHistory(Riwayat &S) {
    Pelanggan tmp;
    while (pop(S, tmp)) {}
}