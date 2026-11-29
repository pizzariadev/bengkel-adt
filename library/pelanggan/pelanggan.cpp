#include "pelanggan.h"
#include <iostream>
#include <iomanip>

using namespace std;

void printTableLine() {
    cout << "+" << string(5, '-') << "+" << string(8, '-') << "+" << string(22, '-')
    << "+" << string(13, '-') << "+" << string(16, '-') << "+" << string(10, '-') << "+\n";
}

void printHeaderTable() {
    printTableLine();
    cout << "| " << left << setw(3) << "No" << " | " << setw(6) << "ID" << " | "
    << setw(20) << "Nama" << " | " << setw(11) << "Plat" << " | "
    << setw(14) << "Layanan" << " | " << setw(8) << "Status" << " |\n";
    printTableLine();
}

void printLine(int no, const Pelanggan &p) {
    cout << "| " << left << setw(3) << no << " | " << setw(6) << p.id << " | "
    << setw(20) << p.name << " | " << setw(11) << p.plate << " | "
    << setw(14) << p.layanan << " | " << setw(8) << p.status << " |\n";
}

void printDetails(const Pelanggan &p, int posisi) {
    cout << "ID       : " << p.id << "\n";
    cout << "Nama     : " << p.name << "\n";
    cout << "Plat     : " << p.plate << "\n";
    cout << "Layanan  : " << p.layanan << "\n";
    cout << "Status   : " << p.status << "\n";
    if (posisi > 0) cout << "Posisi   : antrean ke-" << posisi << "\n";
}