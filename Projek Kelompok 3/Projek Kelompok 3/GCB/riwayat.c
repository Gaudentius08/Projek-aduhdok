/* ============================================================
   riwayat.c  -  riwayat pesanan, detail, konfirmasi diterima (customer)
   PIC : GCB   |   Fitur matriks D: 16, 17   |   Plan: "Konfirmasi diterima dan riwayat customer"
   ------------------------------------------------------------
   TODO (check point):
   [ ] menuRiwayatCustomer(): tabel pesanan MILIK customer yang login (idAkunLogin), pilih nomor pesanan
   [ ] menuDetailPesanan(id): item, ongkir, total, status, resi; menu bayar (jika MENUNGGU_BAYAR)
                              atau konfirmasi diterima (jika DIKIRIM)
   [ ] konfirmasiDiterima(id): hanya status DIKIRIM -> SELESAI
   ============================================================ */

void menuRiwayatCustomer()          { belumDibuat("menuRiwayatCustomer", "GCB"); }

void menuDetailPesanan(int idPesanan)   { belumDibuat("menuDetailPesanan", "GCB"); }

void konfirmasiDiterima(int idPesanan)  { belumDibuat("konfirmasiDiterima", "GCB"); }
