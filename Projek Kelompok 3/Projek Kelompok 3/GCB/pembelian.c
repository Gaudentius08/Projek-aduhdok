/* ============================================================
   pembelian.c  -  checkout, ongkir, pembayaran, pembatalan
   PIC : GCB   |   Fitur matriks D: 11, 12   |   Plan: "Checkout, ongkir, pembayaran, pembatalan"
   ------------------------------------------------------------
   TODO (check point):
   [ ] menuCheckout()  : alamat tidak kosong, pilih kecamatan dari daftar 12 kecamatan (ongkir otomatis),
                         pilih metode bayar, total = subtotal + ongkir.
                         Buat pesanan MENUNGGU_BAYAR (+ baris detail), kurangi stok,
                         lalu panggil cekStokMenipis(idObat) untuk tiap obat (modul RAL).
   [ ] menuPembayaran(): input nominal HARUS sama dengan total -> status DIBAYAR
   [ ] batalkanPesanan(): hanya jika MENUNGGU_BAYAR -> status BATAL, stok dikembalikan
   Pesanan baru: pesanan[jumlahPesanan] diisi lalu jumlahPesanan++ dan idPesananBerikut++
   ============================================================ */

void menuCheckout()                 { belumDibuat("menuCheckout", "GCB"); }

void menuPembayaran(int idPesanan)  { belumDibuat("menuPembayaran", "GCB"); }

void batalkanPesanan(int idPesanan) { belumDibuat("batalkanPesanan", "GCB"); }
