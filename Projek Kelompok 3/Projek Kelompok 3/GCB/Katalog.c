/* ============================================================
   katalog.c  -  katalog dan cari obat (customer)
   PIC : GCB   |   Fitur matriks D: 10   |   Plan: "Katalog dan cari obat"
   ------------------------------------------------------------
   TODO (check point):
   [ ] menuKatalog(): tampilkan obat yang BELUM kedaluwarsa (statusStok != STOK_EXP)
                      label: stok sedikit ([STOK SEDIKIT]), stok 0 ([HABIS], tidak bisa dipilih),
                      obat keras ([OBAT KERAS - PERLU KONSULTASI])
                      cari berdasarkan nama, pilih obat + jumlah (angka > 0 dan tidak melebihi stok)
                      obat bebas -> tambahKeKeranjang(id, qty, 0
                      obat keras -> mulaiKonsultasi(id) lalu tambahKeKeranjang dengan idKonsul
   ============================================================ */

void menuKatalog()

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#include "struktur.h"
#include "katalog.h"

// Mengakses data obat dari data.c
extern Obat obat[MAKS_OBAT];
extern int jumlahObat;

// ==========================================
// 1. VALIDASI OBAT
// ==========================================

int obatLayakDitampilkan(const Obat *data)
{
    if (data == NULL)
        return 0;

    // Obat dengan stok kosong tidak ditampilkan
    if (data->stok <= 0)
        return 0;

    // Mengambil tanggal hari ini
    time_t sekarang = time(NULL);
    struct tm *waktu = localtime(&sekarang);

    if (waktu == NULL)
        return 0;

    int hariIni = (waktu->tm_year + 1900) * 10000 + (waktu->tm_mon + 1) * 100 + waktu->tm_mday;

    // Obat kedaluwarsa tidak ditampilkan
    if (data->tglExp < hariIni)
        return 0;

    return 1;
}

// ==========================================
// 2. LABEL KETERANGAN OBAT
// ==========================================

const char *labelObat(const Obat *data)
{
    if (data->jenis == KERAS)
        return "[OBAT KERAS - PERLU KONSULTASI]";

    if (data->stok <= data->min)
        return "[STOK MENIPIS]";

    return "-";
}

// ==========================================
// 3. MENAMPILKAN SATU BARIS OBAT
// ==========================================

void tampilkanBarisObat(const Obat *data)
{
    char id[20];

    sprintf(id, "OB-%03d", data->id);

    printf("| %-8s | %-26.26s | %10d | %6d | %-30.30s |\n",
           id,
           data->nama,
           data->harga,
           data->stok,
           labelObat(data));
}

// ==========================================
// 4. MENAMPILKAN HEADER TABEL
// ==========================================

void headerKatalog(void)
{
    printf("+----------+----------------------------+------------+--------+--------------------------------+\n");
    printf("| ID       | Nama                       | Harga      | Stok   | Keterangan                     |\n");
    printf("+----------+----------------------------+------------+--------+--------------------------------+\n");
}

// ==========================================
// 5. MENAMPILKAN KATALOG OBAT
// ==========================================

void tampilkanKatalog(void)
{
    int ditemukan = 0;

    printf("\n");
    printf("================================================================================\n");
    printf("              ADUHDOK - APOTEK CLI v1.0 / KATALOG OBAT\n");
    printf("================================================================================\n");

    printf("\n");

    headerKatalog();

    for (int i = 0; i < jumlahObat; i++)
    {
        if (!obatLayakDitampilkan(&obat[i]))
            continue;

        tampilkanBarisObat(&obat[i]);

        ditemukan = 1;
    }

    printf("+----------+----------------------------+------------+--------+--------------------------------+\n");

    if (!ditemukan)
        printf("Tidak ada obat yang tersedia.\n");

    printf("\nHarga dalam rupiah.\n");
    printf("Obat kedaluwarsa dan stok habis tidak ditampilkan.\n");
    printf("Obat keras memerlukan persetujuan konsultasi dokter.\n");

    printf("\n[1] Cari   [2] Filter   [3] Pilih Obat   [0] Kembali\n");
}

// ==========================================
// 6. FUNGSI PENCARIAN OBAT
// ==========================================

int cocokPencarian(const char *teks, const char *keyword)
{
    char nama[200];
    char cari[100];

    int i;

    for (i = 0; teks[i] != '\0' && i < 199; i++)
        nama[i] = tolower((unsigned char)teks[i]);

    nama[i] = '\0';

    for (i = 0; keyword[i] != '\0' && i < 99; i++)
        cari[i] = tolower((unsigned char)keyword[i]);

    cari[i] = '\0';

    return strstr(nama, cari) != NULL;
}

void cariObat(void)
{
    char keyword[100];
    char id[20];

    int ditemukan = 0;

    printf("\n========== CARI OBAT ==========\n");
    printf("Masukkan nama atau ID obat: ");

    scanf(" %99[^\n]", keyword);

    headerKatalog();

    for (int i = 0; i < jumlahObat; i++)
    {
        if (!obatLayakDitampilkan(&obat[i]))
            continue;

        sprintf(id, "OB-%03d", obat[i].id);

        if (cocokPencarian(obat[i].nama, keyword) ||
            cocokPencarian(id, keyword))
        {
            tampilkanBarisObat(&obat[i]);
            ditemukan = 1;
        }
    }

    printf("+----------+----------------------------+------------+--------+--------------------------------+\n");

    if (!ditemukan)
        printf("Obat tidak ditemukan.\n");
}

// ==========================================
// 7. FILTER OBAT
// ==========================================

void filterObat(void)
{
    int pilihan;
    int ditemukan = 0;

    printf("\n========== FILTER OBAT ==========\n");
    printf("[1] Obat Bebas\n");
    printf("[2] Obat Keras\n");
    printf("[3] Stok Menipis\n");
    printf("[0] Kembali\n");

    printf("Pilih filter: ");
    scanf("%d", &pilihan);

    if (pilihan == 0)
        return;

    if (pilihan < 1 || pilihan > 3)
    {
        printf("Pilihan tidak valid.\n");
        return;
    }

    headerKatalog();

    for (int i = 0; i < jumlahObat; i++)
    {
        if (!obatLayakDitampilkan(&obat[i]))
            continue;

        int sesuai = 0;

        if (pilihan == 1 && obat[i].jenis == BEBAS)
            sesuai = 1;

        else if (pilihan == 2 && obat[i].jenis == KERAS)
            sesuai = 1;

        else if (pilihan == 3 &&
                 obat[i].stok <= obat[i].min)
            sesuai = 1;

        if (sesuai)
        {
            tampilkanBarisObat(&obat[i]);
            ditemukan = 1;
        }
    }

    printf("+----------+----------------------------+------------+--------+--------------------------------+\n");

    if (!ditemukan)
        printf("Tidak ada obat yang sesuai.\n");
}

