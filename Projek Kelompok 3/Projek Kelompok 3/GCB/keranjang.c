/* ============================================================
   keranjang.c  -  keranjang belanja (customer)
   PIC : GCB   |   Fitur matriks D: 11 (bagian keranjang)   |   Plan: "Keranjang"
   ------------------------------------------------------------
   Keranjang disimpan di array keranjang[] (data.c), hilang saat logout.
   TODO (check point):
   [ ] menuKeranjang()   : tabel item, ubah qty, hapus item, kosongkan, total keranjang, ke checkout.
                           Item obat keras berstatus KRJ_MENUNGGU sampai cekKeputusanKonsultasi() = DISETUJUI
                           lalu jadi KRJ_SIAP. Hanya KRJ_SIAP yang ikut checkout.
   [ ] tambahKeKeranjang(): return 1 jika berhasil, 0 jika gagal (penuh atau qty melebihi stok)
   [ ] kosongkanKeranjang()
   ============================================================ */

void menuKeranjang() { belumDibuat("menuKeranjang", "GCB"); }

int tambahKeKeranjang(int idObat, int qty, int idKonsul) {
    return 0;
}

void kosongkanKeranjang() {
    jumlahKeranjang = 0;
}
