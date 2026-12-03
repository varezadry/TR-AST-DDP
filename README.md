# TR-AST-DDP
# Aplikasi Menu Multifitur

Program konsol berbahasa C dengan sistem login/registrasi dan empat fitur: kalkulator biaya klinik, pola grafis rumah, game Batu Gunting Kertas, dan kamus sederhana.

## Daftar Isi

- [Kelompok](#fitur)
- [Fitur](#fitur)
- [Persyaratan](#persyaratan)
- [Kompilasi dan Menjalankan](#kompilasi-dan-menjalankan)
- [Akun Bawaan](#akun-bawaan)
- [Cara Penggunaan](#cara-penggunaan)
- [Struktur Kode](#struktur-kode)
- [Batasan Program](#batasan-program)

<<<<<<< HEAD
## Kelompok
=======
## Kelompok G30SPPG
>>>>>>> e12398460c3ab4033a166877a248bacb2eff63ae
| No | Nama | NIM |
|----|------|-----|
| 1 | Gunawan Wibi | 672025100 |
| 2 | Afrizal Hilbran | 672025105 |

## Fitur

| Fitur | Keterangan |
|---|---|
| Login & Registrasi | Masuk dengan akun yang ada atau mendaftarkan akun baru |
| Klinik | Menghitung total biaya konsultasi dan estimasi waktu tunggu |
| Pola Rumah | Menggambar rumah berwarna dari karakter pilihan pengguna |
| Batu Gunting Kertas | Bermain melawan komputer |
| Kamus Sederhana | Menambah dan mencari kata beserta definisinya |

## Persyaratan

- Compiler C yang mendukung C99 atau lebih baru, misalnya GCC atau Clang
- Linux, macOS, atau Windows dengan MinGW (program memakai `unistd.h`)
- Terminal yang mendukung kode warna ANSI

## Kompilasi dan Menjalankan

Contoh berikut menganggap file kode bernama `main.c`.

**Linux / macOS**

```bash
gcc main.c -o aplikasi
./aplikasi
```

**Windows (MinGW)**

```bash
gcc main.c -o aplikasi.exe
.\aplikasi.exe
```

## Akun Bawaan

| Username | Password |
|---|---|
| `reza` | `456` |
| `wibi` | `111` |

## Cara Penggunaan

### Alur Program

1. Program menampilkan progress bar pemuatan. Tekan **Enter** untuk lanjut.
2. Pada menu awal, pilih:
   - `1` Login
   - `2` Registrasi akun baru
   - `0` Keluar
3. Setelah login berhasil, menu utama tampil:
   - `1` Fitur Klinik
   - `2` Fitur Pola Rumah
   - `3` Game Batu Gunting Kertas
   - `4` Kamus Sederhana
   - `5` Logout

### Login dan Registrasi

- Kesempatan login adalah **3 kali**. Jika semuanya gagal, program berhenti.
- Username dan password tidak boleh kosong.
- Username harus unik.
- Kapasitas maksimal 10 akun, termasuk 3 akun bawaan.

### Fitur Klinik

| No | Dokter | Tarif per Pasien |
|---|---|---|
| 1 | Dr. Budi | Rp 150.000 |
| 2 | Dr. Ani | Rp 175.000 |
| 3 | Dr. Citra | Rp 200.000 |

Pilih dokter, lalu masukkan jumlah pasien (1-1000).

- Total biaya = tarif dokter × jumlah pasien
- Estimasi waktu tunggu = jumlah pasien × 15 menit

Contoh: Dr. Ani dengan 4 pasien menghasilkan total Rp 700.000 dan waktu tunggu 60 menit.

### Fitur Pola Rumah

Masukkan tinggi (5-30) dan satu karakter penyusun, misalnya `#` atau `*`. Nilai tinggi dipakai untuk atap dan juga dinding, sehingga jumlah baris gambar adalah dua kali tinggi.

- Atap berwarna merah
- Dinding berwarna kuning
- Pintu berwarna biru

### Game Batu Gunting Kertas

Pilih `1` (Batu), `2` (Gunting), atau `3` (Kertas). Komputer memilih secara acak.

- Batu mengalahkan Gunting
- Gunting mengalahkan Kertas
- Kertas mengalahkan Batu

Ketik `y` untuk bermain lagi.

### Kamus Sederhana

- `1` Tambah kata dan definisi baru
- `2` Cari kata
- `3` Kembali ke menu utama

Kamus menampung maksimal 100 kata. Pencarian membedakan huruf besar dan kecil, dan kata harus sama persis.

## Struktur Kode

| Fungsi | Kegunaan |
|---|---|
| `main` | Titik awal program |
| `cetak_progress_bar` | Menampilkan progress bar |
| `inisialisasiDataAwal` | Mengisi akun bawaan |
| `clearScreen` | Membersihkan layar |
| `pressEnterToContinue` | Menunggu pengguna menekan Enter |
| `bacaString` | Membaca input teks dengan batas panjang |
| `getValidInt` | Membaca dan memvalidasi input angka |
| `cariIndeksUser` | Mencari posisi username |
| `cariIndeksKata` | Mencari posisi kata di kamus |
| `menuLoginRegister` | Menu awal |
| `fungsiRegistrasi` | Pendaftaran akun |
| `fungsiLogin` | Proses login |
| `menuUtama` | Menu setelah login |
| `fiturKlinik` | Perhitungan biaya konsultasi |
| `fiturPolaRumah` | Menggambar rumah |
| `fiturBatuGuntingKertas` | Permainan |
| `subMenuKamus` | Menu kamus |
| `tambahKata` | Menambah kata |
| `cariKata` | Mencari kata |

## Batasan Program

- Data akun baru dan isi kamus hanya tersimpan di memori, sehingga hilang saat program ditutup. Logout tidak menghapusnya.
- Password disimpan dan ditampilkan saat diketik sebagai teks biasa. Program ini ditujukan untuk pembelajaran.
- Username, password, dan kata maksimal 49 byte; definisi maksimal 254 byte. Kelebihan input dipotong.
- Kamus dipakai bersama oleh semua akun.
