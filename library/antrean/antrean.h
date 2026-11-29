#ifndef ANTREAN_H
#define ANTREAN_H

#include <string>
#include "pelanggan.h"

struct NodeAntrean {
    Pelanggan info;
    NodeAntrean *next;
    NodeAntrean *prev;
};

struct Antrean {
    NodeAntrean *head;
    NodeAntrean *tail;
    int jumlah;
};

void createAntrean(Antrean &Q);
bool isEmptyAntrean(const Antrean &Q);
NodeAntrean *searchById(const Antrean &Q, const std::string &id);
int posisiAntrean(const Antrean &Q, const std::string &id);
bool addLast(Antrean &Q, const Pelanggan &p);
bool addFirst(Antrean &Q, const Pelanggan &p);
bool deleteFirst(Antrean &Q, Pelanggan &hasil);
bool deleteById(Antrean &Q, const std::string &id, Pelanggan &hasil);
bool updateData(Antrean &Q, const std::string &id, int field, const std::string &nilaiBaru);
int findData(const Antrean &Q, int field, const std::string &kata);
void showAllData(const Antrean &Q);
void deleteAllData(Antrean &Q);

#endif