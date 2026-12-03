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

static char usernames[MAX_USERS][MAX_STR_LEN];
static char passwords[MAX_USERS][MAX_STR_LEN];
static int jumlahUserTerdaftar = 0;

const char namaDokter[JUMLAH_DOKTER][MAX_STR_LEN] = {"Dr. Budi", "Dr. Ani", "Dr. Citra"};
const int tarifDokter[JUMLAH_DOKTER] = {150000, 175000, 200000};

char daftarKata[MAX_KATA][MAX_STR_LEN];
char daftarDefinisi[MAX_KATA][MAX_DEF_LEN];
int jumlahKata = 0;

void cetak_progress_bar(int progres, int total);
void inisialisasiDataAwal(void);
void clearScreen(void);
void pressEnterToContinue(void);
void bacaString(const char *prompt, char *tujuan, int ukuran);
int getValidInt(const char *prompt);
int cariIndeksUser(const char *username);
int cariIndeksKata(const char *kata);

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
        /* Valid hanya jika ada angka tanpa karakter lain di belakangnya */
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
                    return; /* gagal 3 kali, program berhenti */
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
        printf("|      PROGRAM MENU UTAMA (KELOMPOK 4)       |\n");
        printf("==============================================\n");
        printf("1. Fitur Klinik (Biaya Konsultasi)\n");
        printf("2. Fitur Pola Grafis (Rumah)\n");
        printf("3. Fitur Game (Batu Gunting Kertas)\n");
        printf("4. Fitur Kamus Sederhana\n");
        printf("5. Logout & Kembali ke Menu Login\n");
        printf("----------------------------------------------\n");

        pilihan = getValidInt("Masukkan pilihan Anda (1-5): ");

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
                printf("\nAnda telah logout. Kembali ke menu login/registrasi.\n");
                pressEnterToContinue();
                break;
            default:
                printf("\nPilihan tidak valid. Silakan coba lagi.\n");
                pressEnterToContinue();
                break;
        }
    } while (pilihan != 5);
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
