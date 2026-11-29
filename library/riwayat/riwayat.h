#ifndef RIWAYAT_H
#define RIWAYAT_H

#include <string>
#include "pelanggan.h"

struct NodeRiwayat {
    Pelanggan info;
    NodeRiwayat *next;
};

struct Riwayat {
    NodeRiwayat *top;
    int jumlah;
};

void createHistory(Riwayat &S);
bool isHistoryEmpty(const Riwayat &S);
void push(Riwayat &S, const Pelanggan &p);
bool pop(Riwayat &S, Pelanggan &hasil);
bool isIdInHistory(const Riwayat &S, const std::string &id);
void showHistory(const Riwayat &S);
void deleteAllHistory(Riwayat &S);

#endif