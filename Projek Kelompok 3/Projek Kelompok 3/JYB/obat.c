/* ============================================================
   obat.c  -  data obat dan daftar stok
   PIC : JYB   |   Fitur matriks D: 7, 9   |   Plan: "Kelola data obat dan pencarian", "Lihat daftar stok obat"
   ------------------------------------------------------------
   TODO (check point):
   [ ] menuKelolaObat()      : lihat, cari (kode/nama), tambah, ubah (id tidak boleh diubah), hapus
                               Tambah: nama, deskripsi, kategori, jenis (Bebas/Keras), spesialis (jika keras),
                               harga > 0, stok >= 0, batas minimum, tgl kedaluwarsa belum lewat, supplier.
                               Hapus: wajib konfirmasi, TIDAK boleh jika stok masih ada.
   [ ] tampilDaftarStok(bisaUbah) : tabel id, nama, stok, min, status (pakai statusStok()).
                               bisaUbah = 0 untuk Manager (hanya lihat).
   Obat baru: obat[jumlahObat] diisi lalu jumlahObat++ dan idObatBerikut++
   ============================================================ */

void menuKelolaObat()               { belumDibuat("menuKelolaObat", "JYB"); }

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_OBAT 100

// STRUKTUR DATA OBAT
typedef struct {
    char kode[20];
    char nama[50];
    char kategori[20];
    char jenis[20];
    int harga;
    int stok;
    int minimum;
    int expired;
} Obat;

// DATA OBAT
Obat daftarObat[MAX_OBAT] = {
    {"OBT-001", "Paracetamol 500 mg", "Tablet", "Bebas", 8000, 86, 10, 0},
    {"OBT-002", "Antasida DOEN", "Tablet", "Bebas", 6500, 12, 15, 0},
    {"SIM-001", "Simvastatin 10 mg", "Tablet", "Keras", 24000, 40, 10, 0},
    {"OBT-004", "Sirup batuk 60 ml", "Sirup", "Bebas", 19500, 8, 10, 0},
    {"OBT-005", "Obat lama", "Sirup", "Bebas", 11000, 0, 5, 1}
};

int jumlahObat = 5;
int idBerikutnya = 6;


// PROTOTYPE FUNGSI
void menuKelolaObat();
void tampilDaftarStok();
void tambahObat();
void editObat();
void hapusObat();
void cariObat();
void statusStok(int index);
void bersihkanInput();


// FUNGSI MEMBERSIHKAN INPUT
void bersihkanInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


// FUNGSI STATUS STOK
void statusStok(int index) {

    if (daftarObat[index].expired == 1) {
        printf("EXP");
    }
    else if (daftarObat[index].stok <= daftarObat[index].minimum) {
        printf("MENIPIS");
    }
    else {
        printf("AMAN");
    }
}


// MENAMPILKAN DAFTAR STOK
void tampilDaftarStok() {

    printf("\n");
    printf("ADUHDOK - APOTEK CLI v1.0 / KELOLA DATA OBAT\n");
    printf("17/12/2026 | Harga dalam rupiah\n\n");

    printf("+---------+--------------------+----------+---------+------+-------+----------+\n");
    printf("| Kode    | Nama               | Kategori | Harga   | Stok | Jenis | Status   |\n");
    printf("+---------+--------------------+----------+---------+------+-------+----------+\n");

    for (int i = 0; i < jumlahObat; i++) {

        printf("| %-7s | %-18s | %-8s | %7d | %4d | %-5s | ",
            daftarObat[i].kode,
            daftarObat[i].nama,
            daftarObat[i].kategori,
            daftarObat[i].harga,
            daftarObat[i].stok,
            daftarObat[i].jenis
        );

        statusStok(i);

        printf(" |\n");
    }

    printf("+---------+--------------------+----------+---------+------+-------+----------+\n");

    // PERINGATAN OBAT KEDALUWARSA
    for (int i = 0; i < jumlahObat; i++) {

        if (daftarObat[i].expired == 1) {
            printf("\n[PERINGATAN] %s kedaluwarsa. Jangan dijual.\n",
                daftarObat[i].kode);
        }
    }
}


// FUNGSI TAMBAH OBAT
void tambahObat() {

    if (jumlahObat >= MAX_OBAT) {
        printf("Data obat sudah penuh!\n");
        return;
    }

    Obat baru;

    printf("\n=== TAMBAH DATA OBAT ===\n");

    printf("Masukkan kode obat: ");
    scanf("%19s", baru.kode);

    for (int i = 0; i < jumlahObat; i++) {
        if (strcmp(daftarObat[i].kode, baru.kode) == 0) {
            printf("Kode obat sudah digunakan!\n");
            bersihkanInput();
            return;
        }
    }

    bersihkanInput();

    printf("Masukkan nama obat: ");
    fgets(baru.nama, sizeof(baru.nama), stdin);
    baru.nama[strcspn(baru.nama, "\n")] = '\0';

    printf("Masukkan kategori: ");
    scanf("%19s", baru.kategori);

    printf("Masukkan harga: ");
    if (scanf("%d", &baru.harga) != 1 || baru.harga <= 0) {
        printf("Harga tidak valid!\n");
        bersihkanInput();
        return;
    }

    printf("Masukkan stok: ");
    if (scanf("%d", &baru.stok) != 1 || baru.stok < 0) {
        printf("Stok tidak valid!\n");
        bersihkanInput();
        return;
    }

    printf("Masukkan stok minimum: ");
    if (scanf("%d", &baru.minimum) != 1 || baru.minimum < 0) {
        printf("Stok minimum tidak valid!\n");
        bersihkanInput();
        return;
    }

    printf("Jenis obat (Bebas/Keras): ");
    scanf("%19s", baru.jenis);

    baru.expired = 0;

    daftarObat[jumlahObat] = baru;
    jumlahObat++;

    bersihkanInput();

    printf("\nObat berhasil ditambahkan!\n");
}


// FUNGSI EDIT OBAT
void editObat() {

    char kode[20];
    int ditemukan = -1;

    printf("\n=== EDIT DATA OBAT ===\n");

    printf("Masukkan kode obat: ");
    scanf("%19s", kode);

    for (int i = 0; i < jumlahObat; i++) {

        if (strcmp(daftarObat[i].kode, kode) == 0) {
            ditemukan = i;
            break;
        }
    }

    if (ditemukan == -1) {
        printf("Obat tidak ditemukan!\n");
        bersihkanInput();
        return;
    }

    bersihkanInput();

    printf("Nama obat baru: ");
    fgets(daftarObat[ditemukan].nama,
        sizeof(daftarObat[ditemukan].nama), stdin);

    daftarObat[ditemukan].nama[
        strcspn(daftarObat[ditemukan].nama, "\n")] = '\0';

    printf("Stok baru: ");
    if (scanf("%d", &daftarObat[ditemukan].stok) != 1 ||
        daftarObat[ditemukan].stok < 0) {
        printf("Stok tidak valid!\n");
        bersihkanInput();
        return;
    }

    bersihkanInput();

    printf("\nData obat berhasil diubah!\n");
}


// FUNGSI HAPUS OBAT
void hapusObat() {

    char kode[20];
    int ditemukan = -1;
    char konfirmasi;

    printf("\n=== HAPUS DATA OBAT ===\n");

    printf("Masukkan kode obat: ");
    scanf("%19s", kode);

    for (int i = 0; i < jumlahObat; i++) {

        if (strcmp(daftarObat[i].kode, kode) == 0) {
            ditemukan = i;
            break;
        }
    }

    if (ditemukan == -1) {
        printf("Obat tidak ditemukan!\n");
        bersihkanInput();
        return;
    }

    if (daftarObat[ditemukan].stok > 0) {
        printf("Obat tidak bisa dihapus karena stok masih ada!\n");
        bersihkanInput();
        return;
    }

    printf("Yakin ingin menghapus obat? (Y/N): ");
    scanf(" %c", &konfirmasi);

    if (konfirmasi == 'Y' || konfirmasi == 'y') {

        for (int i = ditemukan; i < jumlahObat - 1; i++) {
            daftarObat[i] = daftarObat[i + 1];
        }

        jumlahObat--;

        printf("Obat berhasil dihapus!\n");
    }
    else {
        printf("Penghapusan dibatalkan.\n");
    }

    bersihkanInput();
}


// FUNGSI CARI OBAT
void cariObat() {

    char kode[50];
    int ditemukan = 0;

    printf("\n=== CARI DATA OBAT ===\n");

    printf("Masukkan kode obat: ");
    scanf("%49s", kode);

    for (int i = 0; i < jumlahObat; i++) {

        if (strcmp(daftarObat[i].kode, kode) == 0) {

            printf("\nObat ditemukan!\n");
            printf("Kode     : %s\n", daftarObat[i].kode);
            printf("Nama     : %s\n", daftarObat[i].nama);
            printf("Kategori : %s\n", daftarObat[i].kategori);
            printf("Harga    : %d\n", daftarObat[i].harga);
            printf("Stok     : %d\n", daftarObat[i].stok);
            printf("Jenis    : %s\n", daftarObat[i].jenis);
            printf("Status   : ");
            statusStok(i);
            printf("\n");

            ditemukan = 1;
            break;
        }
    }

    if (ditemukan == 0) {
        printf("Obat tidak ditemukan!\n");
    }

    bersihkanInput();
}


// MENU KELOLA OBAT
void menuKelolaObat() {

    int pilihan;

    do {

        tampilDaftarStok();

        printf("\n");
        printf("[1] Tambah   [2] Edit   [3] Hapus   [4] Cari   [0] Kembali\n");
        printf("Pilih menu > ");

        if (scanf("%d", &pilihan) != 1) {
            printf("Input harus berupa angka!\n");
            bersihkanInput();
            continue;
        }

        switch (pilihan) {

            case 1:
                tambahObat();
                break;

            case 2:
                editObat();
                break;

            case 3:
                hapusObat();
                break;

            case 4:
                cariObat();
                break;

            case 0:
                printf("Kembali ke menu sebelumnya...\n");
                break;

            default:
                printf("Pilihan menu tidak tersedia!\n");
        }

    } while (pilihan != 0);
}


// PROGRAM UTAMA
int main() {

    menuKelolaObat();

    return 0;
}


void tampilDaftarStok(int bisaUbah) { belumDibuat("tampilDaftarStok", "JYB"); }

#include <stdio.h>
#include <string.h>

// Menyimpan data obat
struct Obat {
    char id[10];
    char nama[50];
    char kategori[20];
    char jenis[15];
    int harga;
    int stok;
    int batas_min;
};

// Data obat
struct Obat obat[6] = {
    {"OBT001", "Paracetamol 500 mg", "Tablet", "Bebas", 8000, 86, 20},
    {"OBT002", "Amoxicillin 500 mg", "Kapsul", "Keras", 14000, 6, 15},
    {"SIM001", "Simvastatin 10 mg", "Tablet", "Keras", 24000, 40, 10},
    {"OBT004", "Sirup batuk 60 ml", "Sirup", "Bebas", 19500, 8, 10},
    {"OBT005", "Antasida DOEN", "Tablet", "Bebas", 6500, 52, 15},
    {"OBT006", "Obat Lama 100 ml", "Sirup", "Bebas", 11000, 0, 10}
};

int jumlah = 6;

// Menampilkan daftar obat
void tampilObat() {
    int i;

    printf("\n========== DAFTAR STOK OBAT ==========\n");
    printf("ID       Nama                 Jenis    Harga    Stok\n");

    for (i = 0; i < jumlah; i++) {
        printf("%-8s %-20s %-8s %-8d %d\n",
            obat[i].id,
            obat[i].nama,
            obat[i].jenis,
            obat[i].harga,
            obat[i].stok);
    }
}

// Filter obat
void filterObat() {
    int pilihan;
    int i;

    printf("\n1. Obat Bebas");
    printf("\n2. Obat Keras");
    printf("\nPilih jenis: ");
    scanf("%d", &pilihan);

    for (i = 0; i < jumlah; i++) {
        if ((pilihan == 1 && strcmp(obat[i].jenis, "Bebas") == 0) ||
            (pilihan == 2 && strcmp(obat[i].jenis, "Keras") == 0)) {

            printf("%s - %s - %s\n",
                obat[i].id, obat[i].nama, obat[i].jenis);
        }
    }
}

// Mencari obat berdasarkan ID
void cariObat() {
    char id[10];
    int i, ditemukan = 0;

    printf("\nMasukkan ID obat: ");
    scanf("%9s", id);

    for (i = 0; i < jumlah; i++) {
        if (strcmp(obat[i].id, id) == 0) {
            printf("\nNama  : %s", obat[i].nama);
            printf("\nJenis : %s", obat[i].jenis);
            printf("\nStok  : %d\n", obat[i].stok);
            ditemukan = 1;
        }
    }

    if (ditemukan == 0) {
        printf("\nObat tidak ditemukan!\n");
    }
}

// Menampilkan detail obat
void detailObat() {
    int nomor;

    printf("\nMasukkan nomor obat (1-6): ");
    scanf("%d", &nomor);

    if (nomor >= 1 && nomor <= jumlah) {
        nomor--;

        printf("\nID          : %s", obat[nomor].id);
        printf("\nNama        : %s", obat[nomor].nama);
        printf("\nKategori    : %s", obat[nomor].kategori);
        printf("\nJenis       : %s", obat[nomor].jenis);
        printf("\nHarga       : %d", obat[nomor].harga);
        printf("\nStok        : %d", obat[nomor].stok);
        printf("\nBatas Min   : %d\n", obat[nomor].batas_min);
    } else {
        printf("\nNomor obat tidak tersedia!\n");
    }
}

// Mengajukan restock
void restockObat() {
    int nomor, jumlahRestock;

    printf("\nMasukkan nomor obat (1-6): ");
    scanf("%d", &nomor);

    if (nomor < 1 || nomor > jumlah) {
        printf("\nNomor obat tidak tersedia!\n");
        return;
    }

    nomor--;

    if (obat[nomor].stok <= obat[nomor].batas_min) {
        printf("\nNama obat: %s\n", obat[nomor].nama);

        printf("Jumlah restock: ");
        scanf("%d", &jumlahRestock);

        if (jumlahRestock > 0) {
            printf("\nPengajuan restock berhasil!\n");
            printf("Jumlah: %d\n", jumlahRestock);
        } else {
            printf("\nJumlah tidak valid!\n");
        }
    } else {
        printf("\nStok obat masih mencukupi!\n");
    }
}

// Menu utama stok obat
void menuKelolaObat() {
    int pilihan;

    do {
        tampilObat();

        printf("\n========== MENU APOTEKER ==========\n");
        printf("1. Filter jenis obat\n");
        printf("2. Cari obat\n");
        printf("3. Detail obat\n");
        printf("4. Ajukan restock\n");
        printf("0. Kembali\n");
        printf("Pilih menu: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                filterObat();
                break;

            case 2:
                cariObat();
                break;

            case 3:
                detailObat();
                break;

            case 4:
                restockObat();
                break;

            case 0:
                printf("\nKembali ke menu utama.\n");
                break;

            default:
                printf("\nPilihan tidak tersedia!\n");
        }

    } while (pilihan != 0);
}
