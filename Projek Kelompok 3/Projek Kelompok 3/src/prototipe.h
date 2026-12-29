/* ============================================================
   prototipe.c  -  daftar semua fungsi (supaya urutan #include bebas)
   Pemilik : HAA. Fungsi baru yang dipanggil modul lain wajib
   didaftarkan di sini.
   ============================================================ */

/* ---------- util.c (HAA) : tampilan ---------- */
void bersihLayar();
void tekanEnter();
void cetakGaris();
void cetakBanner(char judul[]);
void cetakSesi();
void belumDibuat(char fungsi[], char pic[]);
void cetakAngkaRibuan(int n);
void cetakRupiah(int n);
void cetakTanggal(int tgl);
void teksAngkaRibuan(int n, char hasil[]);
void teksRupiah(int n, char hasil[]);
void teksTanggal(int tgl, char hasil[]);
void teksId(char awalan[], int id, char hasil[]);
void teksNoPesanan(int idPesanan, int tgl, char hasil[]);
void teksPeran(int peran, char hasil[]);
void teksStatusPesanan(int status, char hasil[]);
void teksMetodeBayar(int metode, char hasil[]);
void teksJenisObat(int jenis, char hasil[]);
void teksStatusStok(int status, char hasil[]);
void teksStatusRestock(int status, char hasil[]);
void teksStatusKonsultasi(int status, char hasil[]);

/* ---------- util.c (HAA) : input dan validasi ---------- */
void bersihBuffer();
int  bacaAngka(char label[], int min, int maks);
void bacaKata(char label[], char hasil[], int panjang);
void bacaTeks(char label[], char hasil[], int panjang);
int  bacaYaTidak(char label[]);
int  bacaTanggal(char label[]);
int  tanggalValid(int d, int m, int y);

/* ---------- util.c (HAA) : pencarian (hasil = nomor indeks array, -1 jika tidak ada) ---------- */
int cariAkun(int id);
int cariAkunByUsername(char username[]);
int cariSpesialis(int id);
int cariDokter(int id);
int cariDokterByAkun(int idAkun);
int cariSupplier(int id);
int cariKecamatan(int id);
int cariObat(int id);
int cariPesanan(int id);
int cariRestock(int id);
int statusStok(int indeksObat);

/* ---------- menu.c (HAA) ---------- */
void menuSesuaiPeran();
void menuAdmin();
void menuManager();
void menuApoteker();
void menuDokter();
void menuCustomer();

/* ---------- master.c (HAA) ---------- */
void menuKelolaDokter();
void menuSupplier();
void menuTarif();

/* ---------- laporan.c (HAA) ---------- */
void menuLaporanPenjualan();
void menuLaporanRestock();

/* ---------- akun.c (RAL) ---------- */
int  login();                 /* 1 = berhasil (isi idAkunLogin dan peranLogin), 0 = gagal */
void registrasi();
void resetPassword();
void menuKelolaAkun();

/* ---------- restock.c (RAL) ---------- */
void cekStokMenipis(int idObat);   /* dipanggil GCB setelah stok berkurang */
void menuMonitoringRestock();
void menuPenerimaanRestock();

/* ---------- obat.c (JYB) ---------- */
void menuKelolaObat();
void tampilDaftarStok(int bisaUbah);

/* ---------- konsultasi.c (JYB) ---------- */
int  mulaiKonsultasi(int idObat);          /* hasil: id konsultasi, 0 jika dibatalkan */
int  cekKeputusanKonsultasi(int idKonsul); /* 0 belum, DISETUJUI, atau DITOLAK */
void menuAntreanDokter();
void menuRiwayatKonsultasi();

/* ---------- katalog.c (GCB) ---------- */
void menuKatalog();

/* ---------- keranjang.c (GCB) ---------- */
void menuKeranjang();
int  tambahKeKeranjang(int idObat, int qty, int idKonsul);
void kosongkanKeranjang();

/* ---------- pembelian.c (GCB) ---------- */
void menuCheckout();
void menuPembayaran(int idPesanan);
void batalkanPesanan(int idPesanan);

/* ---------- riwayat.c (GCB) ---------- */
void menuRiwayatCustomer();
void menuDetailPesanan(int idPesanan);
void konfirmasiDiterima(int idPesanan);

/* ---------- pesanan.c (GCB) ---------- */
void menuPesananMasuk();
