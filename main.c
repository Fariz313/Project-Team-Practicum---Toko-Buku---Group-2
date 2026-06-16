#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAKS 100
#define PANJANG 100

// Struktur buku
typedef struct {
    char kode[PANJANG];
    char nama[PANJANG];
    char kategori[PANJANG]; 
    double harga;
} Buku;

// Struktur history
typedef struct {
    char kodeBuku[PANJANG];
    int terjual;
    double totalHarga;
} Histori;

// ========== Variabel global ==========
Buku katalog[MAKS];
int jumlahBuku = 0;
Histori history[MAKS];
int jumlahHistory = 0;

// ========== Fungsi baca/simpan ==========

// Baca data buku dari file teks
void bacaBuku() {
    FILE *fp = fopen("databuku.txt", "r");
    if (!fp) {
        jumlahBuku = 0;
        return;
    }
    jumlahBuku = 0;
    char baris[PANJANG * 4];
    while (fgets(baris, sizeof(baris), fp) && jumlahBuku < MAKS) {
        // hilangkan newline
        baris[strcspn(baris, "\n")] = '\0';
        
        char *potong = strtok(baris, ",");
        if (potong) {
            strcpy(katalog[jumlahBuku].kode, potong);
            potong = strtok(NULL, ",");
            if (potong) {
                strcpy(katalog[jumlahBuku].nama, potong);
                potong = strtok(NULL, ",");
                if (potong) {
                    strcpy(katalog[jumlahBuku].kategori, potong);
                    potong = strtok(NULL, ",");
                    if (potong) {
                        katalog[jumlahBuku].harga = atof(potong);
                        jumlahBuku++;
                    }
                }
            }
        }
    }
    fclose(fp);
}

// Simpan data buku - panggil setiap kali ada perubahan
void simpanBuku() {
    FILE *fp = fopen("databuku.txt", "w");
    if (!fp) {
        printf(" Gagal nyimpen file buku! Cek permission.\n");
        return;
    }
    for (int i = 0; i < jumlahBuku; i++) {
        fprintf(fp, "%s,%s,%s,%.2f\n",
                katalog[i].kode,
                katalog[i].nama,
                katalog[i].kategori,
                katalog[i].harga);
    }
    fclose(fp);
}

// Baca history transaksi
void bacaHistory() {
    // Code History
}

// Simpan history
void simpanHistory() {
    // Code Save History
}

// Clear terminal
void bersihkanLayar() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Tunggu user menekan enter menghindari spam
void waitEnter() {
    printf("\nTekan ENTER buat lanjut... ");
    while (getchar() != '\n');
    getchar();
}

// Fungsi validasi angaka
int mustNumber(int min, int max) {
    char buffer[PANJANG];
    int angka;
    while (1) {
        if (!fgets(buffer, sizeof(buffer), stdin)) continue;
        // buang newline
        buffer[strcspn(buffer, "\n")] = '\0';
        // cek apakah semua digit
        int ok = 1;
        if (strlen(buffer) == 0) ok = 0;
        for (int i = 0; buffer[i] != '\0' && ok; i++) {
            if (!isdigit(buffer[i])) ok = 0;
        }
        if (!ok) {
            printf("Masukkan angka bulat antara %d dan %d: ", min, max);
            continue;
        }
        angka = atoi(buffer);
        if (angka >= min && angka <= max) return angka;
        printf("Angka harus di rentang %d-%d, coba lagi: ", min, max);
    }
}

// ========== Menu-menu ==========
// 1. Tambah buku baru
void tambahBukuBaru() {
    bersihkanLayar();
    puts("=========================================");
    puts("        TAMBAH BUKU BARU");
    puts("=========================================");
    printf("\n");

    if (jumlahBuku >= MAKS) {
        puts("Maaf, kapasitas penuh! Nanti kita upgrade.");
        waitEnter();
        return;
    }

    Buku bukuBaru;
    // Generate kode otomatis, mulai BK001
    sprintf(bukuBaru.kode, "BK%03d", jumlahBuku + 1);
    // Cek kemungkinan kode conflict
    int conflict = 0;
    do {
        conflict = 0;
        for (int i = 0; i < jumlahBuku; i++) {
            if (strcmp(katalog[i].kode, bukuBaru.kode) == 0) {
                conflict = 1;
                int num = atoi(bukuBaru.kode + 2) + 1;
                sprintf(bukuBaru.kode, "BK%03d", num);
                break;
            }
        }
    } while (conflict);

    printf("Kode Buku  : %s (otomatis)\n", bukuBaru.kode);

    printf("Nama Buku  : ");
    fgets(bukuBaru.nama, sizeof(bukuBaru.nama), stdin);
    bukuBaru.nama[strcspn(bukuBaru.nama, "\n")] = '\0';
    if (strlen(bukuBaru.nama) == 0) {
        printf("Nama kosong? Saya isi 'Tanpa Judul' aja.\n");
        strcpy(bukuBaru.nama, "Tanpa Judul");
    }

    printf("Kategori   : ");
    fgets(bukuBaru.kategori, sizeof(bukuBaru.kategori), stdin);
    bukuBaru.kategori[strcspn(bukuBaru.kategori, "\n")] = '\0';
    if (strlen(bukuBaru.kategori) == 0) {
        printf("Kategori kosong, saya tulis 'Umum'.\n");
        strcpy(bukuBaru.kategori, "Umum");
    }

    printf("Harga (Rp) : ");
    char tmp[PANJANG];
    fgets(tmp, sizeof(tmp), stdin);
    tmp[strcspn(tmp, "\n")] = '\0';

    // Cek apakah input harga valid (hanya angka)
    int valid = 1;
    for (int i = 0; tmp[i]; i++) {
        if (!isdigit(tmp[i])) {
            valid = 0;
            break;
        }
    }

    if (!valid || strlen(tmp) == 0) {
        puts("\n  Harga tidak valid! Harus berupa angka.");
        puts("    Buku tidak ditambahkan.\n");
        waitEnter();
        return;
    }

    bukuBaru.harga = atof(tmp);
    if (bukuBaru.harga < 0) {
        bukuBaru.harga = 0;
    }

    katalog[jumlahBuku] = bukuBaru;
    jumlahBuku++;

    // Simpan ke file teks
    simpanBuku();

    puts("\n Buku berhasil ditambahkan ke katalog!");
    printf("Kode   : %s\n", bukuBaru.kode);
    printf("Nama   : %s\n", bukuBaru.nama);
    printf("Kategori: %s\n", bukuBaru.kategori);
    printf("Harga  : Rp%.0f\n", bukuBaru.harga);

    waitEnter();
}

// 2. Lihat history
void tampilkanHistory() {
    // Cek History
}

// 3. Lihat katalog buku
void tampilkanKatalog() {
    bersihkanLayar();
    puts("=========================================");
    puts("        KATALOG BUKU");
    puts("=========================================");
    printf("\n");

    if (jumlahBuku == 0) {
        puts("Katalog masih kosong. Ayo tambah buku!");
        waitEnter();
        return;
    }

    puts("----------------------------------------------------------------------");
    printf("%-5s %-10s %-25s %-15s %-10s\n", "No", "Kode", "Judul Buku", "Kategori", "Harga");
    puts("----------------------------------------------------------------------");
    for (int i = 0; i < jumlahBuku; i++) {
        printf("%-5d %-10s %-25s %-15s Rp%8.0f\n",
               i + 1,
               katalog[i].kode,
               katalog[i].nama,
               katalog[i].kategori,
               katalog[i].harga);
    }
    puts("----------------------------------------------------------------------");
    printf("Total : %d buku\n", jumlahBuku);

    waitEnter();
}

// 4. Hapus history
void hapusHistory() {
    // Delete History
}

// 5. Hapus buku
void hapusBukuKatalog() {
    // Code Hapus Buku
}

// 7. Catat transaksi - bagian favorit saya
void catatPenjualan() {
    // Code transaksi
}

// 6. Keluar - selalu simpan dulu
void keluarProgram() {
    puts("\n Menyimpan data...");
    simpanBuku();
    simpanHistory();
    puts(" Data tersimpan.");
    puts("\n=========================================");
    puts("  Terima kasih telah menggunakan aplikasi");
    puts("  - Toko Buku Literasi Nusantara Jaya -");
    puts("=========================================");
}

// ========== Main ==========
int main() {
    // Muat data dari file
    bacaBuku();
    bacaHistory();

    int pilihan;
    do {
        bersihkanLayar();
        puts("================================================");
        puts("      TOKO BUKU 'LITERASI NUSANTARA JAYA'");
        puts("      Aplikasi Monitoring Transaksi v1.0");
        puts("================================================");
        puts("");
        puts("===== MENU UTAMA =====");
        puts("1.  Tambah Buku Baru");
        puts("2.  Lihat History Penjualan");
        puts("3.  Lihat Katalog Buku");
        puts("4.  Hapus History");
        puts("5.  Hapus Buku");
        puts("6.  KELUAR (simpan otomatis)");
        puts("7.  Catat Penjualan");
        puts("----------------------");
        printf("Pilih (1-7): ");

        pilihan = mustNumber(1, 7);

        switch (pilihan) {
            case 1: tambahBukuBaru(); break;
            case 2: tampilkanHistory(); break;
            case 3: tampilkanKatalog(); break;
            case 4: hapusHistory(); break;
            case 5: hapusBukuKatalog(); break;
            case 6: keluarProgram(); break;
            case 7: catatPenjualan(); break;
        }
    } while (pilihan != 6);

    return 0;
}