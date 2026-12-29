/* ============================================================
   main.c  -  titik masuk program (pemilik: HAA)
   Compile : gcc src/main.c -o aduhdok_NAMA.exe
   Jalankan dari folder utama AduhDok (bukan dari src/)
   ============================================================ */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "struktur.c"
#include "data.c"
#include "prototipe.c"
#include "util.c"

#include "akun.c"
#include "master.c"
#include "obat.c"
#include "restock.c"
#include "katalog.c"
#include "keranjang.c"
#include "pembelian.c"
#include "riwayat.c"
#include "pesanan.c"
#include "konsultasi.c"
#include "laporan.c"
#include "menu.c"

/* HANYA UNTUK PENGEMBANGAN: masuk langsung ke peran tertentu tanpa login.
   Pakai akun dummy (id akun: 1 admin, 2 manager, 3 apoteker, 4 dokter arif, 8 customer).
   HAPUS pilihan [9] sebelum demo sidang. */
void loginPintas() {
    int id = bacaAngka("Masukkan id akun dummy (1-9)", 1, 9);
    idAkunLogin = id;
    peranLogin = akun[cariAkun(id)].peran;
    menuSesuaiPeran();
}

int main() {
    int pilih;

    bersihLayar();
    cetakBanner("MULAI");
    hariIni = bacaTanggal("Masukkan tanggal hari ini");

    do {
        bersihLayar();
        cetakBanner("MASUK");
        printf("\n[1] Masuk\n[2] Daftar\n[3] Lupa Password\n[9] Masuk pintas (DEV)\n[0] Keluar\n");
        cetakGaris();
        pilih = bacaAngka("Pilih menu", 0, 9);
        switch (pilih) {
            case 1: if (login()) menuSesuaiPeran(); break;
            case 2: registrasi(); break;
            case 3: resetPassword(); break;
            case 9: loginPintas(); break;
        }
    } while (pilih != 0);

    printf("\nTerima kasih. Sampai jumpa!\n");
    return 0;
}
