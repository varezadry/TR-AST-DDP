# Program Menu Utama (G30SPPG)

Aplikasi konsol berbasis bahasa C dengan sistem **login & registrasi** dan beberapa fitur mini: klinik, pola grafis, game, kamus, perpustakaan, bendera, dan informasi author. Seluruh antarmuka menggunakan bahasa Indonesia dan berjalan di terminal/command prompt.

## Daftar Isi

- [Fitur](#fitur)
- [Persyaratan](#persyaratan)
- [Cara Kompilasi & Menjalankan](#cara-kompilasi--menjalankan)
- [Akun Bawaan](#akun-bawaan)
- [Alur Program](#alur-program)
- [Penjelasan Fitur](#penjelasan-fitur)
- [Batasan Program](#batasan-program)
- [Struktur Kode](#struktur-kode)
- [Author](#author)

## Fitur

| No | Fitur | Deskripsi singkat |
|----|-------|-------------------|
| 1 | Klinik | Menghitung biaya konsultasi dan estimasi waktu tunggu |
| 2 | Pola Grafis (Rumah) | Menggambar rumah berwarna dari karakter pilihan |
| 3 | Game Batu Gunting Kertas | Bermain melawan komputer |
| 4 | Kamus Sederhana | Menambah dan mencari kata beserta definisinya |
| 5 | Perpustakaan | Kelola buku: tambah, tampil, cari, pinjam, kembalikan, hapus |
| 6 | Bendera | Menampilkan bendera Indonesia dengan warna ANSI |
| 7 | Author | Menampilkan daftar pembuat program |

Fitur tambahan:

- Progress bar saat program pertama kali dimuat.
- Validasi input angka (input non-angka akan ditolak dan diminta ulang).
- Pembacaan string yang aman dari buffer overflow (`fgets`).
- Batas 3 kali percobaan login.

## Persyaratan

- Compiler C (misalnya **GCC / MinGW**).
- **Windows**, karena kode memakai `<windows.h>` (fungsi `Sleep`) dan `system("cls")`.
- Terminal yang mendukung **ANSI escape code** agar warna pada fitur Rumah dan Bendera tampil benar (Windows Terminal, atau Command Prompt/PowerShell versi Windows 10 ke atas).

> **Catatan:** Header `<windows.h>` dan fungsi `Sleep()` hanya tersedia di Windows. Untuk Linux/macOS, ganti dengan `<unistd.h>` dan `usleep(10000)`, lalu hapus `#include <windows.h>`.

## Cara Kompilasi & Menjalankan

```bash
gcc main.c -o aplikasi
./aplikasi        # Linux/macOS
aplikasi.exe      # Windows
```

Ganti `main.c` dengan nama file sumber Anda.

## Akun Bawaan

| Username | Password |
|----------|----------|
| `admin`  | `123`    |
| `reza`   | `456`    |
| `wibi`   | `111`    |

Pengguna baru dapat mendaftar melalui menu **Registrasi Akun Baru** (maksimal 10 user termasuk akun bawaan).

## Alur Program

```
Progress bar "Memuat Data..."
        │
        ▼
Menu Login & Registrasi
 ├─ 1. Login ──► (maks. 3 percobaan) ──► Menu Utama
 ├─ 2. Registrasi Akun Baru
 └─ 0. Keluar
                                         │
                                         ▼
                          Menu Utama (pilihan 1–8)
                           8 = Logout, kembali ke menu login
```

Jika login gagal 3 kali berturut-turut, program berhenti.

## Penjelasan Fitur

### 1. Klinik (Biaya Konsultasi)

Pengguna memilih dokter dan memasukkan jumlah pasien (1–1000).

| Dokter | Tarif per pasien |
|--------|------------------|
| Dr. Budi  | Rp 150.000 |
| Dr. Ani   | Rp 175.000 |
| Dr. Citra | Rp 200.000 |

Output: nama dokter, jumlah pasien, total biaya, dan estimasi waktu tunggu (**15 menit per pasien**).

### 2. Pola Grafis (Rumah)

Pengguna memasukkan tinggi rumah (5–30) dan satu karakter penyusun (contoh: `#` atau `*`). Program menggambar:

- Atap berbentuk segitiga (warna merah).
- Badan rumah berbentuk persegi (warna kuning) dengan pintu (warna biru).

### 3. Batu Gunting Kertas

Pengguna memilih 1 (Batu), 2 (Gunting), atau 3 (Kertas). Komputer memilih secara acak, lalu hasil ditampilkan: **MENANG**, **KALAH**, atau **SERI**. Setelah selesai, pengguna dapat memilih untuk bermain lagi (`y/n`).

### 4. Kamus Sederhana

- **Tambah kata**: memasukkan kata dan definisi (kata tidak boleh kosong atau duplikat).
- **Cari kata**: mencari kata persis sama (case-sensitive) lalu menampilkan definisinya.
- Kapasitas: 100 kata.

### 5. Perpustakaan

Data awal yang tersedia:

| Kode | Judul | Penulis | Tahun | Stok |
|------|-------|---------|-------|------|
| B001 | Pemrograman C Dasar  | Budi Santoso | 2020 | 3 |
| B002 | Struktur Data        | Siti Aminah  | 2019 | 2 |
| B003 | Algoritma dan Logika | Andi Wijaya  | 2021 | 1 |

Submenu:

1. **Tambah Buku**: kode (unik), judul, penulis, tahun, dan stok (minimal 1).
2. **Tampilkan Semua Buku**: tabel dengan kolom ketersediaan (`tersedia/stok`).
3. **Cari Buku**: pencarian judul berdasarkan kata kunci (substring, case-sensitive).
4. **Pinjam Buku**: berdasarkan kode; ditolak jika stok habis dipinjam.
5. **Kembalikan Buku**: berdasarkan kode; ditolak jika tidak ada peminjaman.
6. **Hapus Buku**: menghapus buku berdasarkan kode.
7. **Kembali ke Menu Utama**.

### 6. Bendera

Menampilkan bendera Indonesia (merah di atas, putih di bawah) berukuran 30×8 karakter lengkap dengan tiang berwarna kuning.

### 7. Author

Menampilkan tabel nama, NIM, dan kelas pembuat program.

## Batasan Program

| Item | Batas |
|------|-------|
| Jumlah user terdaftar | 10 |
| Panjang username/password | 49 karakter |
| Jumlah kata kamus | 100 |
| Panjang definisi | 254 karakter |
| Jumlah judul buku | 100 |
| Kode buku | 9 karakter |
| Judul buku | 49 karakter |
| Penulis buku | 29 karakter |

Catatan lain:

- Semua data disimpan **di memori saja**. Data user, kamus, dan buku akan **hilang** saat program ditutup.
- Password disimpan dan dibandingkan sebagai teks biasa (tanpa enkripsi/hash), sehingga tidak cocok untuk penggunaan nyata.
- Pencarian kata dan buku bersifat *case-sensitive*.

## Struktur Kode

Program menggunakan variabel global bertipe array paralel untuk menyimpan data, dengan pembagian fungsi sebagai berikut:

| Kelompok | Fungsi |
|----------|--------|
| Utilitas | `cetak_progress_bar`, `clearScreen`, `bacaString`, `pressEnterToContinue`, `getValidInt` |
| Pencarian | `cariIndeksUser`, `cariIndeksKata`, `cariIndeksBuku` |
| Autentikasi | `fungsiRegistrasi`, `fungsiLogin`, `menuLoginRegister` |
| Menu | `menuUtama`, `subMenuKamus`, `subMenuPerpustakaan` |
| Fitur | `fiturKlinik`, `fiturPolaRumah`, `fiturBatuGuntingKertas`, `fiturBendera`, `fiturAuthor` |
| Kamus | `tambahKata`, `cariKata` |
| Perpustakaan | `tambahBuku`, `tampilBuku`, `cariBuku`, `pinjamBuku`, `kembalikanBuku`, `hapusBuku`, `isiDataBuku` |
| Inisialisasi | `inisialisasiDataAwal` |

## Author

| No | Nama | NIM | Kelas |
|----|------|-----|-------|
| 1 | Gunawan Wibi Sono | 672025100 | AST DDP C |
| 2 | Afrizal Hilbran V.D | 672025105 | AST DDP C |

