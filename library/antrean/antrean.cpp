#include "antrean.h"
#include "input.h"
#include <iostream>

using namespace std;

void createAntrean(Antrean &Q) {
    Q.head = nullptr;
    Q.tail = nullptr;
    Q.jumlah = 0;
}

bool isEmptyAntrean(const Antrean &Q) {
    return Q.head == nullptr;
}

static NodeAntrean *alokasi(const Pelanggan &p) {
    NodeAntrean *n = new NodeAntrean;
    n->info = p;
    n->next = nullptr;
    n->prev = nullptr;
    return n;
}

NodeAntrean *searchById(const Antrean &Q, const string &id) {
    NodeAntrean *cur = Q.head;
    while (cur!=nullptr) {
        if (cur->info.id == id) return cur;
        cur = cur->next;
    }
    return nullptr;
}

int posisiAntrean(const Antrean &Q, const string &id) {
    int pos = 1;
    NodeAntrean *cur = Q.head;
    while (cur!=nullptr) {
        if (cur->info.id == id) return pos;
        cur = cur->next;
        pos++;
    }
    return 0;
}

bool addLast(Antrean &Q, const Pelanggan &p) {
    if (searchById(Q, p.id) != nullptr) return false; // cegah duplikasi kunci
    NodeAntrean *n = alokasi(p);
    if (isEmptyAntrean(Q)) {
        Q.head = n;
        Q.tail = n;
    } else {
        n->prev = Q.tail;
        Q.tail->next = n;
        Q.tail = n;
    }
    Q.jumlah++;
    return true;
}

bool addFirst(Antrean &Q, const Pelanggan &p) {
    if (searchById(Q, p.id) != nullptr) return false;
    NodeAntrean *n = alokasi(p);
    if (isEmptyAntrean(Q)) {
        Q.head = n;
        Q.tail = n;
    } else {
        n->next = Q.head;
        Q.head->prev = n;
        Q.head = n;
    }
    Q.jumlah++;
    return true;
}

bool updateData(Antrean &Q, const string &id, int field, const string &nilaiBaru) {
    NodeAntrean *n = searchById(Q, id);
    if (n == nullptr) return false;
    if (field == 1) n->info.name = nilaiBaru;
    else if (field == 2) n->info.plate = nilaiBaru;
    else if (field == 3) n->info.layanan = nilaiBaru;
    else return false;
    return true;
}

bool deleteFirst(Antrean &Q, Pelanggan &hasil) {
    if (isEmptyAntrean(Q)) return false;
    NodeAntrean *del = Q.head;
    hasil = del->info;
    if (Q.head == Q.tail) {       
        Q.head = nullptr;
        Q.tail = nullptr;
    } else {
        Q.head = del->next;
        Q.head->prev = nullptr;
    }
    delete del;
    Q.jumlah--;
    return true;
}

bool deleteById(Antrean &Q, const string &id, Pelanggan &hasil) {
    NodeAntrean *del = searchById(Q, id);
    if (del == nullptr) return false;
    if (del == Q.head) return deleteFirst(Q, hasil);
    hasil = del->info;
    if (del == Q.tail) {             
        Q.tail = del->prev;
        Q.tail->next = nullptr;
    } else {                         
        del->prev->next = del->next;
        del->next->prev = del->prev;
    }
    delete del;
    Q.jumlah--;
    return true;
}

int findData(const Antrean &Q, int field, const string &kata) {
    string key = toLower(kata);
    int ditemukan = 0;
    int posisi = 1;
    NodeAntrean *cur = Q.head;
    while (cur != nullptr) {
        string target;
        if (field == 1) target = cur->info.id;
        else if (field == 2) target = cur->info.name;
        else if (field == 3) target = cur->info.plate;
        else target = cur->info.layanan;

        if (toLower(target).find(key) != string::npos) {
            if (ditemukan == 0) printHeaderTable();
            printLine(posisi, cur->info);
            ditemukan++;
        }
        cur = cur->next;
        posisi++;
    }
    if (ditemukan > 0) printTableLine();
    return ditemukan;
}

void showAllData(const Antrean &Q) {
    if (isEmptyAntrean(Q)) {
        cout << "Antrean kosong. Belum ada kendaraan yang antre.\n";
        return;
    }
    printHeaderTable();
    int no = 1;
    NodeAntrean *cur = Q.head;
    while (cur != nullptr) {
        printLine(no++, cur->info);
        cur = cur->next;
    }
    printTableLine();
    cout << "Total antrean: " << Q.jumlah << "\n";
}

void deleteAllData(Antrean &Q) {
    Pelanggan tmp;
    while (deleteFirst(Q, tmp)) {}
}