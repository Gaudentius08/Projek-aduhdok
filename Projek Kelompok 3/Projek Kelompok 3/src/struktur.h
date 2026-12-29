/* ============================================================
   struktur.c  -  konstanta dan tipe data (struct)
   Pemilik : HAA   |  Jangan diubah tanpa kabar ke HAA
   ============================================================ */

/* ukuran maksimal tiap tabel */
#define MAKS_AKUN       50
#define MAKS_SPESIALIS  10
#define MAKS_DOKTER     20
#define MAKS_SUPPLIER   20
#define MAKS_KECAMATAN  12
#define MAKS_OBAT       100
#define MAKS_PESANAN    200
#define MAKS_DETAIL     600
#define MAKS_RESTOCK    100
#define MAKS_KERANJANG  20

/* peran */
#define ADMIN     1
#define MANAGER   2
#define APOTEKER  3
#define DOKTER    4
#define CUSTOMER  5

/* jenis obat */
#define BEBAS 1
#define KERAS 2

/* status stok obat (hasil fungsi statusStok) */
#define STOK_AMAN    1
#define STOK_MENIPIS 2
#define STOK_EXP     3

/* status pesanan */
#define MENUNGGU_BAYAR 1
#define DIBAYAR        2
#define DIKEMAS        3
#define DIKIRIM        4
#define SELESAI        5
#define BATAL          6

/* metode bayar */
#define TRANSFER_BANK 1
#define E_WALLET      2

/* status restock */
#define DIPESAN   1
#define DITERIMA  2

/* status konsultasi (disimpan di file konsultasi.txt) */
#define MENUNGGU_DOKTER 1
#define DISETUJUI       2
#define DITOLAK         3

/* status item keranjang */
#define KRJ_SIAP     1
#define KRJ_MENUNGGU 2

/* ---------------- tipe data ----------------
   Aturan nama: "id" = primary key, "idXxx" = foreign key (sesuai PDM)
   Tanggal disimpan sebagai angka YYYYMMDD, contoh 18 Des 2026 = 20261218 */

typedef struct {
    int  id;
    char username[21];
    char password[21];
    char nama[51];
    char noHp[14];
    int  peran;          /* ADMIN..CUSTOMER */
    int  aktif;          /* 1 aktif, 0 nonaktif */
} Akun;

typedef struct {
    int  id;
    char nama[31];
} Spesialis;

typedef struct {
    int id;
    int idAkun;          /* FK ke Akun (peran DOKTER) */
    int idSpesialis;     /* FK ke Spesialis */
    int online;          /* 1 online, 0 offline */
} Dokter;

typedef struct {
    int  id;
    char nama[51];
    char kontak[14];
} Supplier;

typedef struct {
    int  id;
    char nama[31];
    int  tarif;          /* ongkir (Rp) */
} Kecamatan;

typedef struct {
    int  id;
    char nama[51];
    char deskripsi[101];
    char kategori[21];   /* Tablet, Sirup, dst. */
    int  jenis;          /* BEBAS / KERAS */
    int  idSpesialis;    /* FK, 0 jika obat bebas */
    int  harga;
    int  stok;
    int  batasMin;       /* batas minimum stok */
    int  tglExp;         /* YYYYMMDD */
    int  idSupplier;     /* FK ke Supplier */
} Obat;

typedef struct {
    int  id;
    int  idAkun;         /* FK, customer */
    int  tgl;
    char alamat[101];
    int  idKecamatan;    /* FK ke Kecamatan */
    int  ongkir;         /* salinan tarif saat pesanan dibuat */
    int  total;          /* subtotal + ongkir */
    int  metodeBayar;
    int  status;
    char noResi[15];     /* "-" jika belum ada */
} Pesanan;

typedef struct {
    int id;
    int idPesanan;       /* FK ke Pesanan */
    int idObat;          /* FK ke Obat */
    int qty;
    int harga;           /* salinan harga saat pesanan dibuat */
    int idKonsultasi;    /* FK, 0 jika obat bebas */
} DetailPesanan;

typedef struct {
    int id;
    int idObat;          /* FK ke Obat */
    int idAkun;          /* FK, apoteker */
    int qtyPesan;
    int qtyTerima;
    int tglPesan;
    int tglTerima;
    int status;          /* DIPESAN / DITERIMA */
} Restock;

typedef struct {         /* keranjang: hanya di memori, hilang saat logout */
    int idObat;
    int qty;
    int idKonsultasi;    /* 0 jika obat bebas */
    int status;          /* KRJ_SIAP / KRJ_MENUNGGU */
} ItemKeranjang;

typedef struct {         /* satu baris konsultasi.txt (dibaca/ditulis JYB) */
    int  id;
    int  idAkun;
    char namaCustomer[31];
    int  idDokter;
    int  idObat;
    int  status;         /* MENUNGGU_DOKTER / DISETUJUI / DITOLAK */
} Konsultasi;
