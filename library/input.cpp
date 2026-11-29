#include "input.h"
#include <iostream>
#include <cstdlib>
#include <cctype>
using namespace std;

static const int JUMLAH_LAYANAN = 6;
static const string DAFTAR_LAYANAN[JUMLAH_LAYANAN] = {
    "Ganti Oli", "Servis Berkala", "Tune Up", "Servis Rem", "Ganti Ban", "Servis Cvt"
};

string toLower(string s) {
    for (char &c : s) c = (char)tolower((unsigned char)c);
    return s;
}

string toUpper(string s) {
    for (char &c : s) c = (char)toupper((unsigned char)c);
    return s;
}

string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static string bacaBaris() {
    string s;
    if (!getline(cin, s)) {
        cout << "\nInput terputus. Program ditutup.\n";
        exit(0);
    }
    return trim(s);
}

int bacaInt(const string &prompt, int minV, int maxV) {
    while (true) {
        cout << prompt;
        string s = bacaBaris();
        bool ok = !s.empty() && s.size() <= 9;
        for (char c : s) if (!isdigit((unsigned char)c)) ok = false;
        if (ok) {
            int v = stoi(s);
            if (v >= minV && v <= maxV) return v;
        }
        cout << "Input tidak valid! Masukkan angka " << minV << " - " << maxV << ".\n";
    }
}

string bacaId(const string &prompt) {
    while (true) {
        cout << prompt;
        string s = bacaBaris();
        bool ok = !s.empty() && s.size() <= 6;
        for (char c : s) if (!isalnum((unsigned char)c)) ok = false;
        if (ok) return toUpper(s);
        cout << "ID tidak valid! Gunakan 1-6 huruf/angka tanpa spasi.\n";
    }
}

string bacaNama(const string &prompt) {
    while (true) {
        cout << prompt;
        string s = bacaBaris();
        bool ok = !s.empty() && s.size() <= 20;
        bool adaHuruf = false;
        for (char c : s) {
            if (isalpha((unsigned char)c)) adaHuruf = true;
            else if (c != ' ' && c != '.') ok = false;
        }
        if (ok && adaHuruf) return s;
        cout << "Nama tidak valid! Gunakan huruf/spasi/titik, maksimal 20 karakter.\n";
    }
}

string bacaPlat(const string &prompt) {
    while (true) {
        cout << prompt;
        string s = bacaBaris();
        bool ok = s.size() >= 3 && s.size() <= 11;
        bool adaAngka = false;
        for (char c : s) {
            if (isdigit((unsigned char)c)) adaAngka = true;
            else if (!isalpha((unsigned char)c) && c != ' ') ok = false;
        }
        if (ok && adaAngka) return toUpper(s);
        cout << "Plat tidak valid! Contoh: B 1234 XYZ (3-11 karakter, memuat angka).\n";
    }
}

string bacaKata(const string &prompt) {
    while (true) {
        cout << prompt;
        string s = bacaBaris();
        if (!s.empty() && s.size() <= 30) return s;
        cout << "Input tidak boleh kosong dan maksimal 30 karakter.\n";
    }
}

string pilihLayanan() {
    cout << "Pilih jenis layanan:\n";
    for (int i = 0; i < JUMLAH_LAYANAN; i++)
        cout << "  " << i + 1 << ". " << DAFTAR_LAYANAN[i] << "\n";
    int p = bacaInt("Pilihan layanan (1-6): ", 1, JUMLAH_LAYANAN);
    return DAFTAR_LAYANAN[p - 1];
}

bool bacaKonfirmasi(const string &prompt) {
    while (true) {
        cout << prompt << " (y/n): ";
        string s = toLower(bacaBaris());
        if (s == "y" || s == "ya") return true;
        if (s == "n" || s == "t" || s == "tidak") return false;
        cout << "Jawab dengan y atau n.\n";
    }
}

void tekanEnter() {
    cout << "\nTekan Enter untuk melanjutkan...";
    bacaBaris();
}