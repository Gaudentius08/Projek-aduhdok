Akun akun[MAKS_AKUN] = {
    {1, "admin",        "admin123",    "Raka Pratama",     "081200000001", ADMIN,    1},
    {2, "manager",      "manager123",  "Dimas Saputra",    "081200000002", MANAGER,  1},
    {3, "apoteker",     "apoteker123", "Maya Sari",        "081200000003", APOTEKER, 1},
    {4, "dokter.arif",  "dokter123",   "dr. Arif Pratama", "081200000201", DOKTER,   1},
    {5, "dokter.rina",  "dokter123",   "dr. Rina Amalia",  "081200000202", DOKTER,   1},
    {6, "dokter.laila", "dokter123",   "drg. Laila Putri", "081200000203", DOKTER,   1},
    {7, "dokter.bima",  "dokter123",   "dr. Bima Satria",  "081200000204", DOKTER,   1},
    {8, "customer",     "customer123", "Nabila Putri",     "081200000102", CUSTOMER, 1},
    {9, "tari",         "tari123",     "Tari Wulandari",   "081200000103", CUSTOMER, 0}
};
int jumlahAkun = 9, idAkunBerikut = 10;

Spesialis spesialis[MAKS_SPESIALIS] = {
    {1, "Umum"}, {2, "Anak"}, {3, "Gigi"}, {4, "Kulit"}
};
int jumlahSpesialis = 4;

Dokter dokter[MAKS_DOKTER] = {      /* id, idAkun, idSpesialis, online */
    {1, 4, 1, 1}, {2, 5, 2, 0}, {3, 6, 3, 1}, {4, 7, 4, 0}
};
int jumlahDokter = 4, idDokterBerikut = 5;

Supplier supplier[MAKS_SUPPLIER] = {
    {1, "PT Medika Sejahtera",  "021-555-0101"},
    {2, "PT Farmasi Nusantara", "021-555-0102"},
    {3, "CV Sumber Obat",       "021-555-0103"}
};
int jumlahSupplier = 3, idSupplierBerikut = 4;

Kecamatan kecamatan[MAKS_KECAMATAN] = {
    {1, "Bekasi Barat", 10000},  {2, "Bekasi Selatan", 12000},
    {3, "Bekasi Timur", 14000},  {4, "Bekasi Utara", 15000},
    {5, "Rawalumbu", 15000},     {6, "Medan Satria", 12000},
    {7, "Pondok Gede", 15000},   {8, "Pondok Melati", 15000},
    {9, "Jatiasih", 17000},      {10, "Jatisampurna", 20000},
    {11, "Mustika Jaya", 18000}, {12, "Bantargebang", 20000}
};
int jumlahKecamatan = 12;

Obat obat[MAKS_OBAT] = {
 /* id, nama, deskripsi, kategori, jenis, idSpesialis, harga, stok, min, tglExp, idSupplier */
 {1, "Parasetamol 500 mg",     "Pereda demam dan nyeri",    "Tablet", BEBAS, 0,  8000, 86, 20, 20270820, 1},
 {2, "Antasida DOEN",          "Pereda sakit maag",         "Tablet", BEBAS, 0,  6500, 12, 15, 20270719, 1},
 {3, "Oralit 200 mL",          "Pengganti cairan saat diare","Sachet", BEBAS, 0,  2500, 52, 10, 20270330, 2},
 {4, "Vitamin C 500 mg",       "Suplemen daya tahan tubuh", "Tablet", BEBAS, 0, 15000,  7, 10, 20270902, 2},
 {5, "Sirup Batuk 60 mL",      "Pereda batuk",              "Sirup",  BEBAS, 0, 19500,  8,  5, 20261130, 3},
 {6, "Povidon Iodin 15 mL",    "Antiseptik luka",           "Cairan", BEBAS, 0, 11000, 23,  8, 20271015, 3},
 {7, "Amoxicillin 500 mg",     "Antibiotik kapsul",         "Kapsul", KERAS, 1, 24000, 10,  5, 20280520, 1},
 {8, "Sirup Antibiotik Anak",  "Antibiotik sirup anak",     "Sirup",  KERAS, 2, 32000, 15,  5, 20270601, 2}
};
int jumlahObat = 8, idObatBerikut = 9;

Pesanan pesanan[MAKS_PESANAN] = {
 /* id, idAkun, tgl, alamat, idKec, ongkir, total, metode, status, resi */
 {1, 8, 20261214, "Jl. Melati No. 12, Bekasi", 2, 12000, 38000, TRANSFER_BANK, SELESAI,       "BKS-0001"},
 {2, 8, 20261216, "Jl. Melati No. 12, Bekasi", 2, 12000, 33500, E_WALLET,      DIKIRIM,       "BKS-0002"},
 {3, 8, 20261218, "Jl. Melati No. 12, Bekasi", 2, 12000, 34500, TRANSFER_BANK, MENUNGGU_BAYAR, "-"},
 {4, 8, 20261218, "Jl. Melati No. 12, Bekasi", 2, 12000, 23000, TRANSFER_BANK, DIBAYAR,        "-"}
};
int jumlahPesanan = 4, idPesananBerikut = 5;

DetailPesanan detail[MAKS_DETAIL] = {   /* id, idPesanan, idObat, qty, harga, idKonsul */
    {1, 1, 1, 2,  8000, 0}, {2, 1, 3, 4,  2500, 0},
    {3, 2, 2, 1,  6500, 0}, {4, 2, 4, 1, 15000, 0},
    {5, 3, 1, 2,  8000, 0}, {6, 3, 2, 1,  6500, 0},
    {7, 4, 6, 1, 11000, 0}
};
int jumlahDetail = 7, idDetailBerikut = 8;

Restock restock[MAKS_RESTOCK] = {  /* id, idObat, idAkun, qtyPesan, qtyTerima, tglPesan, tglTerima, status */
    {1, 1, 3, 50, 50, 20261210, 20261212, DITERIMA},
    {2, 2, 3, 40,  0, 20261218,        0, DIPESAN}
};
int jumlahRestock = 2, idRestockBerikut = 3;

/* runtime (mulai kosong) */
ItemKeranjang keranjang[MAKS_KERANJANG];
int jumlahKeranjang = 0;
int hariIni = 0, idAkunLogin = 0, peranLogin = 0;