#ifndef BOOKSTORE_H
#define BOOKSTORE_H

#define MAX_BUKU 100
#define MAX_HISTORY 100
#define MAX_STRING 100

// Struktur untuk data buku
typedef struct {
    char kode_buku[MAX_STRING];
    char nama_buku[MAX_STRING];
    char jenis_buku[MAX_STRING];
    double harga_buku;
} Buku;

// Struktur untuk data history transaksi
typedef struct {
    char kode_buku[MAX_STRING];
    int jumlah_terjual;
    double total_harga;
} History;

// Deklarasi global
extern Buku daftar_buku[MAX_BUKU];
extern int jumlah_buku;
extern History daftar_history[MAX_HISTORY];
extern int jumlah_history;

// Fungsi-fungsi
void bacaBuku();
void simpanBuku();
void bacaHistory();
void simpanHistory();
void bersihkanLayar();
void waitEnter();
int mustNumber(int min, int max);
void tambahBukuBaru();
void tampilkanHistory();
void tampilkanKatalog();
void hapusHistory();
void hapusBukuKatalog();
void catatPenjualan();
void keluarProgram();
int main();

#endif
