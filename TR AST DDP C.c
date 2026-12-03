#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_USERS 10
#define MAX_STR_LEN 50
#define MAX_KATA 100
#define MAX_DEF_LEN 255
#define JUMLAH_DOKTER 3
#define MAX_BUKU 100
#define TINGGI_BENDERA 8
#define LEBAR_BENDERA 30
#define JUMLAH_AUTHOR 3

static char usernames[MAX_USERS][MAX_STR_LEN];
static char passwords[MAX_USERS][MAX_STR_LEN];
static int jumlahUserTerdaftar = 0;

const char namaDokter[JUMLAH_DOKTER][MAX_STR_LEN] = {"Dr. Budi", "Dr. Ani", "Dr. Citra"};
const int tarifDokter[JUMLAH_DOKTER] = {150000, 175000, 200000};

char daftarKata[MAX_KATA][MAX_STR_LEN];
char daftarDefinisi[MAX_KATA][MAX_DEF_LEN];
int jumlahKata = 0;
char kodeBuku[MAX_BUKU][10];
char judulBuku[MAX_BUKU][50];
char penulisBuku[MAX_BUKU][30];
int tahunBuku[MAX_BUKU];
int stokBuku[MAX_BUKU];
int dipinjamBuku[MAX_BUKU];
int jumlahBuku = 0;

void cetak_progress_bar(int progres, int total);
void inisialisasiDataAwal(void);
void clearScreen(void);
void pressEnterToContinue(void);
void bacaString(const char *prompt, char *tujuan, int ukuran);
int getValidInt(const char *prompt);
int cariIndeksUser(const char *username);
int cariIndeksKata(const char *kata);
int cariIndeksBuku(const char *kode);

void fungsiRegistrasi(void);
int fungsiLogin(void);
void menuLoginRegister(void);

void menuUtama(void);
void fiturKlinik(void);
void fiturPolaRumah(void);
void fiturBatuGuntingKertas(void);
void subMenuKamus(void);
void tambahKata(void);
void cariKata(void);

void subMenuPerpustakaan(void);
void tambahBuku(void);
void tampilBuku(void);
void cariBuku(void);
void pinjamBuku(void);
void kembalikanBuku(void);
void hapusBuku(void);
void isiDataBuku(void);
void fiturBendera(void);
void fiturAuthor(void);

void cetak_progress_bar(int progres, int total) {
    int bar = 25;
    int jumlah = (progres * bar) / total;
    int persentase = (progres * 100) / total;

    printf("\r[");
    for (int i = 0; i < bar; i++) {
        printf("%c", i < jumlah ? '=' : ' ');
    }
    printf("] %d%%", persentase);
    fflush(stdout);
}

void inisialisasiDataAwal(void) {
    strcpy(usernames[0], "admin");
    strcpy(passwords[0], "123");
    strcpy(usernames[1], "reza");
    strcpy(passwords[1], "456");
    strcpy(usernames[2], "wibi");
    strcpy(passwords[2], "111");
    jumlahUserTerdaftar = 3;

    isiDataBuku();
}

void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}

void bacaString(const char *prompt, char *tujuan, int ukuran) {
    printf("%s", prompt);
    fflush(stdout);

    if (fgets(tujuan, ukuran, stdin) == NULL) {
        exit(0);
    }

    if (strchr(tujuan, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    tujuan[strcspn(tujuan, "\n")] = '\0';
}

void pressEnterToContinue(void) {
    char buffer[8];
    bacaString("\nTekan Enter untuk melanjutkan...", buffer, sizeof(buffer));
}

int getValidInt(const char *prompt) {
    char buffer[256];
    char sisa;
    int nilai;

    while (1) {
        bacaString(prompt, buffer, sizeof(buffer));
        if (sscanf(buffer, "%d %c", &nilai, &sisa) == 1) {
            return nilai;
        }
        printf("Input tidak valid. Harap masukkan angka saja.\n");
    }
}

int cariIndeksUser(const char *username) {
    for (int i = 0; i < jumlahUserTerdaftar; i++) {
        if (strcmp(username, usernames[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int cariIndeksKata(const char *kata) {
    for (int i = 0; i < jumlahKata; i++) {
        if (strcmp(kata, daftarKata[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int cariIndeksBuku(const char *kode) {
    for (int i = 0; i < jumlahBuku; i++) {
        if (strcmp(kode, kodeBuku[i]) == 0) {
            return i;
        }
    }
    return -1;
}

void fungsiRegistrasi(void) {
    char inputUser[MAX_STR_LEN];
    char inputPass[MAX_STR_LEN];

    clearScreen();
    printf("=====================================\n");
    printf("|           REGISTRASI AKUN         |\n");
    printf("=====================================\n");

    if (jumlahUserTerdaftar >= MAX_USERS) {
        printf("\nMaaf, kuota pendaftaran (%d user) sudah penuh!\n", MAX_USERS);
        return;
    }

    bacaString("Masukkan Username Baru (Maks. 49 karakter): ", inputUser, sizeof(inputUser));
    if (inputUser[0] == '\0') {
        printf("\nERROR: Username tidak boleh kosong.\n");
        return;
    }
    if (cariIndeksUser(inputUser) != -1) {
        printf("\nERROR: Username '%s' sudah terdaftar. Pendaftaran gagal.\n", inputUser);
        return;
    }

    bacaString("Masukkan Password Baru (Maks. 49 karakter): ", inputPass, sizeof(inputPass));
    if (inputPass[0] == '\0') {
        printf("\nERROR: Password tidak boleh kosong.\n");
        return;
    }

    strcpy(usernames[jumlahUserTerdaftar], inputUser);
    strcpy(passwords[jumlahUserTerdaftar], inputPass);
    jumlahUserTerdaftar++;

    printf("\nREGISTRASI BERHASIL!\n");
    printf("Username '%s' telah ditambahkan. Silakan Login.\n", inputUser);
}

int fungsiLogin(void) {
    char inputUser[MAX_STR_LEN];
    char inputPass[MAX_STR_LEN];
    const int maksPercobaan = 3;

    for (int percobaan = 1; percobaan <= maksPercobaan; percobaan++) {
        clearScreen();
        printf("=====================================\n");
        printf("|            LOGIN AKUN             |\n");
        printf("=====================================\n");
        printf("Percobaan ( %d / %d ) | Total User Terdaftar: %d\n\n",
               percobaan, maksPercobaan, jumlahUserTerdaftar);

        bacaString("Masukkan Username: ", inputUser, sizeof(inputUser));
        bacaString("Masukkan Password: ", inputPass, sizeof(inputPass));

        int indeks = cariIndeksUser(inputUser);
        if (indeks != -1 && strcmp(inputPass, passwords[indeks]) == 0) {
            printf("\nLogin berhasil! Selamat datang, %s.\n", inputUser);
            pressEnterToContinue();
            return 1;
        }

        printf("\nERROR: Username atau password salah!\n");
        if (percobaan < maksPercobaan) {
            pressEnterToContinue();
        }
    }

    printf("\nAnda gagal login %d kali. Program berhenti.\n", maksPercobaan);
    pressEnterToContinue();
    return 0;
}

void menuLoginRegister(void) {
    int pilihan;

    do {
        clearScreen();
        printf("=====================================\n");
        printf("|   APLIKASI - LOGIN & REGISTRASI   |\n");
        printf("=====================================\n");
        printf("Total User Terdaftar: %d/%d\n", jumlahUserTerdaftar, MAX_USERS);
        printf("1. Login Akun\n");
        printf("2. Registrasi Akun Baru\n");
        printf("0. Keluar Aplikasi\n");
        printf("-------------------------------------\n");

        pilihan = getValidInt("Masukkan pilihan Anda (0-2): ");

        switch (pilihan) {
            case 1:
                if (!fungsiLogin()) {
                    return;
                }
                menuUtama();
                break;
            case 2:
                fungsiRegistrasi();
                pressEnterToContinue();
                break;
            case 0:
                printf("\nProgram berakhir.\n");
                break;
            default:
                printf("\nMenu tidak valid.\n");
                pressEnterToContinue();
                break;
        }
    } while (pilihan != 0);
}

void menuUtama(void) {
    int pilihan;

    do {
        clearScreen();
        printf("==============================================\n");
        printf("|      PROGRAM MENU UTAMA (G30SPPG)          |\n");
        printf("==============================================\n");
        printf("1. Fitur Klinik (Biaya Konsultasi)\n");
        printf("2. Fitur Pola Grafis (Rumah)\n");
        printf("3. Fitur Game (Batu Gunting Kertas)\n");
        printf("4. Fitur Kamus Sederhana\n");
        printf("5. Fitur Perpustakaan\n");
        printf("6. Fitur Bendera\n");
        printf("7. Fitur Author\n");
        printf("8. Logout & Kembali ke Menu Login\n");
        printf("----------------------------------------------\n");

        pilihan = getValidInt("Masukkan pilihan Anda (1-8): ");

        switch (pilihan) {
            case 1:
                fiturKlinik();
                pressEnterToContinue();
                break;
            case 2:
                fiturPolaRumah();
                pressEnterToContinue();
                break;
            case 3:
                fiturBatuGuntingKertas();
                break;
            case 4:
                subMenuKamus();
                break;
            case 5:
                subMenuPerpustakaan();
                break;
            case 6:
                fiturBendera();
                pressEnterToContinue();
                break;
            case 7:
                fiturAuthor();
                pressEnterToContinue();
                break;
            case 8:
                printf("\nAnda telah logout. Kembali ke menu login/registrasi.\n");
                pressEnterToContinue();
                break;
            default:
                printf("\nPilihan tidak valid. Silakan coba lagi.\n");
                pressEnterToContinue();
                break;
        }
    } while (pilihan != 8);
}

void fiturKlinik(void) {
    const int WAKTU_PER_PASIEN = 15;
    int pilihanDokter, jumlahPasien;

    clearScreen();
    printf("==============================================\n");
    printf("|       Fitur Klinik - Biaya Konsultasi      |\n");
    printf("==============================================\n");
    printf("Daftar Dokter (Nama & Tarif):\n");
    for (int i = 0; i < JUMLAH_DOKTER; i++) {
        printf("%d. %s - Rp %d\n", i + 1, namaDokter[i], tarifDokter[i]);
    }
    printf("----------------------------------------------\n");

    while (1) {
        pilihanDokter = getValidInt("Pilih dokter (1-3): ");
        if (pilihanDokter >= 1 && pilihanDokter <= JUMLAH_DOKTER) break;
        printf("Pilihan tidak valid. Harap pilih antara 1 dan %d.\n", JUMLAH_DOKTER);
    }

    while (1) {
        jumlahPasien = getValidInt("Masukkan jumlah pasien (1-1000): ");
        if (jumlahPasien >= 1 && jumlahPasien <= 1000) break;
        printf("Jumlah pasien harus antara 1 dan 1000.\n");
    }

    int indeks = pilihanDokter - 1;
    long long totalBiaya = (long long)tarifDokter[indeks] * jumlahPasien;

    printf("\n--- Hasil Perhitungan ---\n");
    printf("Dokter yang dipilih   : %s\n", namaDokter[indeks]);
    printf("Jumlah pasien         : %d\n", jumlahPasien);
    printf("Total Biaya           : Rp %lld\n", totalBiaya);
    printf("Estimasi Waktu Tunggu : %d menit\n", jumlahPasien * WAKTU_PER_PASIEN);
}

void fiturPolaRumah(void) {
    int tinggi;
    char input[16];

    clearScreen();
    printf("==============================================\n");
    printf("|          Fitur Pola Grafis (Rumah)         |\n");
    printf("==============================================\n");

    while (1) {
        tinggi = getValidInt("Masukkan tinggi rumah (5-30): ");
        if (tinggi >= 5 && tinggi <= 30) break;
        printf("Tinggi harus antara 5 dan 30.\n");
    }

    do {
        bacaString("Masukkan karakter penyusun (misal: # atau *): ", input, sizeof(input));
    } while (input[0] == '\0' || input[0] == ' ');
    char karakter = input[0];

    printf("\n--- Pola Rumah ---\n");
    printf("\033[31m");
    for (int i = 0; i < tinggi; i++) {
        for (int j = 0; j < tinggi - i - 1; j++) printf(" ");
        for (int k = 0; k < 2 * i + 1; k++) printf("%c", karakter);
        printf("\n");
    }

    int lebar = 2 * tinggi - 3;
    int tengah = lebar / 2;
    int setengahPintu = tinggi / 4;

    printf("\033[33m");
    for (int i = 0; i < tinggi; i++) {
        printf(" ");
        for (int j = 0; j < lebar; j++) {
            if (i >= tinggi / 2 && abs(j - tengah) <= setengahPintu) {
                printf("\033[34m%c\033[33m", karakter);
            } else {
                printf("%c", karakter);
            }
        }
        printf("\n");
    }
    printf("\033[0m");
}

void fiturBatuGuntingKertas(void) {
    const char *namaPilihan[] = {"", "Batu", "Gunting", "Kertas"};
    char jawaban[16];

    do {
        int pilihanUser;

        clearScreen();
        printf("==============================================\n");
        printf("|        Game Batu - Gunting - Kertas        |\n");
        printf("==============================================\n");
        printf("1. Batu\n2. Gunting\n3. Kertas\n");
        printf("----------------------------------------------\n");

        while (1) {
            pilihanUser = getValidInt("Masukkan pilihan Anda (1-3): ");
            if (pilihanUser >= 1 && pilihanUser <= 3) break;
            printf("Pilihan tidak valid. Harap pilih antara 1 dan 3.\n");
        }

        int pilihanKomp = (rand() % 3) + 1;
        printf("\nAnda memilih    : %s\n", namaPilihan[pilihanUser]);
        printf("Komputer memilih: %s\n", namaPilihan[pilihanKomp]);

        if (pilihanUser == pilihanKomp) {
            printf("\n--- HASIL: SERI! ---\n");
        } else if (pilihanKomp == pilihanUser % 3 + 1) {
            printf("\n--- HASIL: Anda MENANG! ---\n");
        } else {
            printf("\n--- HASIL: Anda KALAH! ---\n");
        }

        bacaString("\nApakah Anda ingin bermain lagi? (y/n): ", jawaban, sizeof(jawaban));
    } while (jawaban[0] == 'y' || jawaban[0] == 'Y');
}

void subMenuKamus(void) {
    int pilihan;

    do {
        clearScreen();
        printf("==============================================\n");
        printf("|           Fitur Kamus Sederhana            |\n");
        printf("==============================================\n");
        printf("Jumlah Kata Terdaftar: %d/%d\n", jumlahKata, MAX_KATA);
        printf("1. Tambah Kata dan Definisi Baru\n");
        printf("2. Cari Kata\n");
        printf("3. Kembali ke Menu Utama\n");
        printf("----------------------------------------------\n");

        pilihan = getValidInt("Masukkan pilihan Anda (1-3): ");

        switch (pilihan) {
            case 1:
                tambahKata();
                pressEnterToContinue();
                break;
            case 2:
                cariKata();
                pressEnterToContinue();
                break;
            case 3:
                break;
            default:
                printf("\nPilihan tidak valid. Silakan coba lagi.\n");
                pressEnterToContinue();
                break;
        }
    } while (pilihan != 3);
}

void tambahKata(void) {
    char kataBaru[MAX_STR_LEN];
    char definisiBaru[MAX_DEF_LEN];

    clearScreen();
    printf("--- Tambah Kata Baru ---\n");

    if (jumlahKata >= MAX_KATA) {
        printf("Maaf, kamus sudah penuh.\n");
        return;
    }

    bacaString("Masukkan kata baru: ", kataBaru, sizeof(kataBaru));
    if (kataBaru[0] == '\0') {
        printf("Kata tidak boleh kosong.\n");
        return;
    }
    if (cariIndeksKata(kataBaru) != -1) {
        printf("Kata '%s' sudah ada di kamus.\n", kataBaru);
        return;
    }

    bacaString("Masukkan definisi: ", definisiBaru, sizeof(definisiBaru));
    if (definisiBaru[0] == '\0') {
        printf("Definisi tidak boleh kosong.\n");
        return;
    }

    strcpy(daftarKata[jumlahKata], kataBaru);
    strcpy(daftarDefinisi[jumlahKata], definisiBaru);
    jumlahKata++;

    printf("\nKata '%s' berhasil ditambahkan ke kamus.\n", kataBaru);
}

void cariKata(void) {
    char kataCari[MAX_STR_LEN];

    clearScreen();
    printf("--- Cari Kata di Kamus ---\n");

    if (jumlahKata == 0) {
        printf("Kamus masih kosong. Silakan tambah kata terlebih dahulu.\n");
        return;
    }

    bacaString("Masukkan kata yang ingin dicari: ", kataCari, sizeof(kataCari));

    printf("\n--- Hasil Pencarian ---\n");
    int indeks = cariIndeksKata(kataCari);
    if (indeks != -1) {
        printf("Kata     : %s\n", daftarKata[indeks]);
        printf("Definisi : %s\n", daftarDefinisi[indeks]);
    } else {
        printf("Kata '%s' tidak ditemukan dalam kamus.\n", kataCari);
    }
}

void isiDataBuku(void) {
    const char kodeAwal[][10]    = {"B001", "B002", "B003"};
    const char judulAwal[][50]   = {"Pemrograman C Dasar", "Struktur Data", "Algoritma dan Logika"};
    const char penulisAwal[][30] = {"Budi Santoso", "Siti Aminah", "Andi Wijaya"};
    const int tahunAwal[]        = {2020, 2019, 2021};
    const int stokAwal[]         = {3, 2, 1};
    int n = sizeof(tahunAwal) / sizeof(tahunAwal[0]);

    for (int i = 0; i < n; i++) {
        strcpy(kodeBuku[jumlahBuku], kodeAwal[i]);
        strcpy(judulBuku[jumlahBuku], judulAwal[i]);
        strcpy(penulisBuku[jumlahBuku], penulisAwal[i]);
        tahunBuku[jumlahBuku] = tahunAwal[i];
        stokBuku[jumlahBuku] = stokAwal[i];
        dipinjamBuku[jumlahBuku] = 0;
        jumlahBuku++;
    }
}

void subMenuPerpustakaan(void) {
    int pilihan;

    do {
        clearScreen();
        printf("==============================================\n");
        printf("|             Fitur Perpustakaan             |\n");
        printf("==============================================\n");
        printf("Jumlah Judul Buku: %d/%d\n", jumlahBuku, MAX_BUKU);
        printf("1. Tambah Buku\n");
        printf("2. Tampilkan Semua Buku\n");
        printf("3. Cari Buku\n");
        printf("4. Pinjam Buku\n");
        printf("5. Kembalikan Buku\n");
        printf("6. Hapus Buku\n");
        printf("7. Kembali ke Menu Utama\n");
        printf("----------------------------------------------\n");

        pilihan = getValidInt("Masukkan pilihan Anda (1-7): ");

        switch (pilihan) {
            case 1:
                tambahBuku();
                pressEnterToContinue();
                break;
            case 2:
                tampilBuku();
                pressEnterToContinue();
                break;
            case 3:
                cariBuku();
                pressEnterToContinue();
                break;
            case 4:
                pinjamBuku();
                pressEnterToContinue();
                break;
            case 5:
                kembalikanBuku();
                pressEnterToContinue();
                break;
            case 6:
                hapusBuku();
                pressEnterToContinue();
                break;
            case 7:
                break;
            default:
                printf("\nPilihan tidak valid. Silakan coba lagi.\n");
                pressEnterToContinue();
                break;
        }
    } while (pilihan != 7);
}

void tambahBuku(void) {
    char kode[10];

    clearScreen();
    printf("--- Tambah Buku Baru ---\n");

    if (jumlahBuku >= MAX_BUKU) {
        printf("Rak penuh, tidak bisa menambah buku.\n");
        return;
    }

    bacaString("Kode buku    : ", kode, sizeof(kode));
    if (kode[0] == '\0') {
        printf("Kode tidak boleh kosong.\n");
        return;
    }
    if (cariIndeksBuku(kode) != -1) {
        printf("Kode sudah dipakai!\n");
        return;
    }

    char judul[50], penulis[30];
    bacaString("Judul        : ", judul, sizeof(judul));
    bacaString("Penulis      : ", penulis, sizeof(penulis));
    if (judul[0] == '\0' || penulis[0] == '\0') {
        printf("Judul dan penulis tidak boleh kosong.\n");
        return;
    }

    int tahun = getValidInt("Tahun terbit : ");
    int stok;
    while (1) {
        stok = getValidInt("Jumlah stok  : ");
        if (stok >= 1) break;
        printf("Stok minimal 1.\n");
    }

    strcpy(kodeBuku[jumlahBuku], kode);
    strcpy(judulBuku[jumlahBuku], judul);
    strcpy(penulisBuku[jumlahBuku], penulis);
    tahunBuku[jumlahBuku] = tahun;
    stokBuku[jumlahBuku] = stok;
    dipinjamBuku[jumlahBuku] = 0;
    jumlahBuku++;

    printf("\nBuku berhasil ditambahkan.\n");
}

void tampilBuku(void) {
    clearScreen();
    printf("--- Daftar Buku ---\n");

    if (jumlahBuku == 0) {
        printf("Belum ada data buku.\n");
        return;
    }

    printf("\n%-4s %-8s %-30s %-20s %-6s %-9s\n",
           "No", "Kode", "Judul", "Penulis", "Tahun", "Tersedia");
    printf("------------------------------------------------------------------------------------\n");
    for (int i = 0; i < jumlahBuku; i++) {
        printf("%-4d %-8s %-30s %-20s %-6d %d/%d\n",
               i + 1, kodeBuku[i], judulBuku[i], penulisBuku[i],
               tahunBuku[i], stokBuku[i] - dipinjamBuku[i], stokBuku[i]);
    }
}

void cariBuku(void) {
    char kata[50];
    int ketemu = 0;

    clearScreen();
    printf("--- Cari Buku ---\n");

    if (jumlahBuku == 0) {
        printf("Belum ada data buku.\n");
        return;
    }

    bacaString("Cari judul (kata kunci): ", kata, sizeof(kata));

    printf("\n--- Hasil Pencarian ---\n");
    for (int i = 0; i < jumlahBuku; i++) {
        if (strstr(judulBuku[i], kata) != NULL) {
            printf("[%s] %s - %s (%d), tersedia %d\n",
                   kodeBuku[i], judulBuku[i], penulisBuku[i],
                   tahunBuku[i], stokBuku[i] - dipinjamBuku[i]);
            ketemu = 1;
        }
    }
    if (!ketemu) {
        printf("Buku tidak ditemukan.\n");
    }
}

void pinjamBuku(void) {
    char kode[10];

    clearScreen();
    printf("--- Pinjam Buku ---\n");

    bacaString("Kode buku yang dipinjam: ", kode, sizeof(kode));
    int i = cariIndeksBuku(kode);

    if (i == -1) {
        printf("\nBuku tidak ditemukan.\n");
    } else if (dipinjamBuku[i] >= stokBuku[i]) {
        printf("\nMaaf, stok buku sedang habis dipinjam.\n");
    } else {
        dipinjamBuku[i]++;
        printf("\nBerhasil meminjam \"%s\".\n", judulBuku[i]);
    }
}

void kembalikanBuku(void) {
    char kode[10];

    clearScreen();
    printf("--- Kembalikan Buku ---\n");

    bacaString("Kode buku yang dikembalikan: ", kode, sizeof(kode));
    int i = cariIndeksBuku(kode);

    if (i == -1) {
        printf("\nBuku tidak ditemukan.\n");
    } else if (dipinjamBuku[i] == 0) {
        printf("\nTidak ada peminjaman untuk buku ini.\n");
    } else {
        dipinjamBuku[i]--;
        printf("\nBuku \"%s\" berhasil dikembalikan.\n", judulBuku[i]);
    }
}

void hapusBuku(void) {
    char kode[10];

    clearScreen();
    printf("--- Hapus Buku ---\n");

    bacaString("Kode buku yang dihapus: ", kode, sizeof(kode));
    int i = cariIndeksBuku(kode);

    if (i == -1) {
        printf("\nBuku tidak ditemukan.\n");
        return;
    }

    for (int j = i; j < jumlahBuku - 1; j++) {
        strcpy(kodeBuku[j], kodeBuku[j + 1]);
        strcpy(judulBuku[j], judulBuku[j + 1]);
        strcpy(penulisBuku[j], penulisBuku[j + 1]);
        tahunBuku[j] = tahunBuku[j + 1];
        stokBuku[j] = stokBuku[j + 1];
        dipinjamBuku[j] = dipinjamBuku[j + 1];
    }
    jumlahBuku--;
    printf("\nBuku berhasil dihapus.\n");
}

void fiturBendera(void) {
    char bendera[TINGGI_BENDERA][LEBAR_BENDERA + 1];
    int i, j;

    clearScreen();
    printf("==============================================\n");
    printf("|              Fitur Bendera                 |\n");
    printf("==============================================\n");

    for (i = 0; i < TINGGI_BENDERA; i++) {
        for (j = 0; j < LEBAR_BENDERA; j++) {
            bendera[i][j] = (i < TINGGI_BENDERA / 2) ? 'M' : 'P';
        }
        bendera[i][LEBAR_BENDERA] = '\0';
    }

    printf("\n=== BENDERA INDONESIA ===\n");
    for (i = 0; i < TINGGI_BENDERA; i++) {
        printf("\033[33m|\033[0m");                    
        for (j = 0; j < LEBAR_BENDERA; j++) {
            if (bendera[i][j] == 'M') {
                printf("\033[41m \033[0m");             
            } else {
                printf("\033[47m \033[0m");             
            }
        }
        printf("\n");
    }
    for (i = 0; i < 5; i++) {                           
        printf("\033[33m|\033[0m\n");
    }
    printf("\nKeterangan: \033[41m  \033[0m = merah, \033[47m  \033[0m = putih\n");
}

void fiturAuthor(void) {
    const char nama[JUMLAH_AUTHOR][50]  = {"Gunawan Wibi Sono", "Afrizal Hilbran V.D", "Dihina saya diam"};
    const char nim[JUMLAH_AUTHOR][20]   = {"672025100", "672025105", "992025999"};
    const char kelas[JUMLAH_AUTHOR][20] = {"AST DDP C", "AST DDP C", "PERHUTANAN"};

    clearScreen();
    printf("==============================================\n");
    printf("|               Fitur Author                 |\n");
    printf("==============================================\n");

    printf("\n=== DAFTAR AUTHOR ===\n");
    printf("%-4s %-20s %-10s %-8s\n", "No", "Nama", "NIM", "Kelas");
    for (int i = 0; i < JUMLAH_AUTHOR; i++) {
        printf("%-4d %-20s %-10s %-8s\n", i + 1, nama[i], nim[i], kelas[i]);
    }
}

int main(void) {
    printf("Memuat Data...\n");
    for (int i = 0; i <= 100; i++) {
        cetak_progress_bar(i, 100);
        Sleep(10);
    }
    printf("\nSelesai Memuat!\n");
    pressEnterToContinue();

    inisialisasiDataAwal();
    srand((unsigned)time(NULL));

    menuLoginRegister();

    return 0;
}