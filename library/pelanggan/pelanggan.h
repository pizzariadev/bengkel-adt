#ifndef PELANGGAN_H
#define PELANGGAN_H

#include <string>

struct Pelanggan {
    std::string id;
    std::string name;
    std::string plate;
    std::string layanan;
    std::string status;
};

void printTableLine();
void printHeaderTable();
void printLine(int no, const Pelanggan &p);
void printDetails(const Pelanggan &p, int posisi);

#endif