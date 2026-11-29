# Sistem Informasi Pengelolaan Antrean Bengkel

Tugas Besar Praktikum Struktur Data
Telkom University Kampus Jakarta, S1 Teknologi Informasi

## Deskripsi

Aplikasi berbasis CLI (Command Line Interface) menggunakan C++ untuk mengelola
antrean kendaraan di bengkel. Pengguna dapat menambah antrean, melihat detail,
mengubah data, membatalkan antrean, melayani antrean terdepan, mencari data,
menampilkan seluruh antrean, dan melihat riwayat layanan yang sudah selesai.

## Struktur Data yang Digunakan

| Struktur Data | Dipakai untuk | Berkas |
|---|---|---|
| **Doubly Linked List** | Antrean aktif (tambah, ubah, hapus awal/tengah/akhir, cari, tampil) | `library/antrean/` |
| **Stack** (linked list) | Riwayat layanan selesai (push saat selesai, pop untuk membatalkan layanan terakhir) | `library/riwayat/` |

Tipe data `Pelanggan` (ID, Nama, Plat, Layanan, Status) berada di `library/pelanggan/`.

## Fitur

- **Create**: tambah antrean baru dengan validasi ID unik dan input tidak wajar
- **Read**: lihat detail antrean berdasarkan ID beserta posisinya
- **Update**: ubah nama, plat nomor, atau jenis layanan
- **Delete**: batalkan antrean berdasarkan ID, layani antrean terdepan, dan batalkan layanan terakhir (pop)
- **Searching**: pencarian sekuensial berdasarkan ID, nama, plat, atau layanan
- **View**: tampilan seluruh antrean dan riwayat dalam bentuk tabel
- **Validasi**: penanganan menu di luar rentang, huruf pada kolom angka, dan kondisi data kosong

## Struktur Folder

```
bengkel/
├── main.cpp
├── README.md
└── library/
    ├── antrean/
    │   ├── antrean.h
    │   └── antrean.cpp
    ├── pelanggan/
    │   ├── pelanggan.h
    │   └── pelanggan.cpp
    ├── riwayat/
    │   ├── riwayat.h
    │   └── riwayat.cpp
    ├── input.h
    └── input.cpp
```

## Jalanin File nya

Jalankan semua perintah dari folder `bengkel` (folder yang berisi `main.cpp`).

### Mac / Linux

Compile:

```bash
g++ -std=c++11 -Ilibrary -Ilibrary/antrean -Ilibrary/pelanggan -Ilibrary/riwayat main.cpp library/antrean/antrean.cpp library/riwayat/riwayat.cpp library/pelanggan/pelanggan.cpp library/input.cpp -o bengkel
```

Jalankan:

```bash
./bengkel
```

### Windows

**1. Install compiler g++ (sekali saja, lewati jika sudah ada)**

1. Unduh dan install MSYS2 dari https://www.msys2.org
2. Buka **MSYS2 UCRT64** dari Start Menu, lalu jalankan:
   ```bash
   pacman -S mingw-w64-ucrt-x86_64-gcc
   ```
   Ketik `Y` jika diminta konfirmasi.
3. Tambahkan folder `C:\msys64\ucrt64\bin` ke **PATH**:
   Start Menu, cari "Edit the system environment variables", klik *Environment Variables*,
   pilih `Path` pada *User variables*, klik *Edit*, lalu *New* dan isi `C:\msys64\ucrt64\bin`.
4. Tutup semua terminal atau VS Code, buka lagi, lalu cek:
   ```bash
   g++ --version
   ```
   Jika versi muncul, instalasi berhasil.

**2. Compile**

Buka terminal (PowerShell, CMD, atau terminal VS Code) di folder `bengkel`
(folder yang berisi `main.cpp`), lalu jalankan:

```bash
g++ -std=c++11 -Ilibrary -Ilibrary/antrean -Ilibrary/pelanggan -Ilibrary/riwayat main.cpp library/antrean/antrean.cpp library/riwayat/riwayat.cpp library/pelanggan/pelanggan.cpp library/input.cpp -o bengkel.exe
```

**3. Jalankan**

- PowerShell:
  ```powershell
  .\bengkel.exe
  ```
- CMD:
  ```
  bengkel.exe
  ```

**Kendala umum**

| Masalah | Solusi |
|---|---|
| `g++ is not recognized` | PATH belum ditambahkan atau terminal belum dibuka ulang (langkah 1.3 dan 1.4) |
| `No such file or directory` pada file `.cpp` | Terminal belum berada di folder `bengkel`. Cek dengan `dir`, harus ada `main.cpp` |
| `cannot open output file bengkel.exe` | Program masih berjalan. Tutup dulu, lalu compile ulang |# bengkel-adt
