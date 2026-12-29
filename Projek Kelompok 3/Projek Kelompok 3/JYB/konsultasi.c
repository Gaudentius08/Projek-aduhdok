/* ============================================================
   konsultasi.c  -  konsultasi dokter (live chat 2 terminal)
   PIC : JYB   |   Fitur matriks D: 13, 14, 20   |   Plan: "Konsultasi dokter", "Riwayat konsultasi"
   ------------------------------------------------------------
   Satu-satunya modul yang memakai FILE (agar 2 terminal bisa berbagi data):
     konsultasi.txt : satu baris per konsultasi -> id idAkun idDokter idObat status namaCustomer
     chat.txt       : satu baris per pesan      -> idKonsultasi pengirim pesan
                      (pengirim: 1 customer, 2 dokter, 3 keputusan "SETUJU"/"TOLAK")
   Refresh = baca ulang file lalu tampilkan lagi (ENTER kosong).
   Dibuat otomatis saat pertama dipakai (fopen "a").

   TODO (check point):
   [ ] mulaiKonsultasi(idObat): tampilkan HANYA dokter yang spesialisnya = obat[].idSpesialis dan online,
                                customer pilih dokter + keluhan awal, simpan ke file, masuk ruang chat.
                                Return id konsultasi (0 jika dibatalkan atau tidak ada dokter online).
   [ ] ruang chat customer     : kirim pesan, refresh, selesai
   [ ] cekKeputusanKonsultasi(id): baca chat.txt, return DISETUJUI / DITOLAK / 0 (belum ada keputusan)
   [ ] menuAntreanDokter()     : dokter lihat antrean miliknya (cariDokterByAkun(idAkunLogin)),
                                 masuk ruang chat, /setujui atau /tolak + alasan
   [ ] menuRiwayatKonsultasi() : customer lihat miliknya, dokter lihat yang ditujukan kepadanya
   ============================================================ */

int mulaiKonsultasi(int idObat) {
    belumDibuat("mulaiKonsultasi", "JYB");
    return 0;
}

int cekKeputusanKonsultasi(int idKonsul) {
    return 0;
}

void menuAntreanDokter()      { belumDibuat("menuAntreanDokter", "JYB"); }

void menuRiwayatKonsultasi()  { belumDibuat("menuRiwayatKonsultasi", "JYB"); }
