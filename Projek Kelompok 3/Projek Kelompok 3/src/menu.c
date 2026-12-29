/* ============================================================
   menu.c  -  menu utama tiap peran
   Pemilik : HAA. Setiap pilihan hanya MEMANGGIL fungsi pintu masuk
   milik modul masing-masing (lihat prototipe.c).
   ============================================================ */

void menuAdmin() {
    int pilih;
    do {
        bersihLayar();
        cetakBanner("DASHBOARD ADMIN");
        cetakSesi();
        printf("\n[1] Kelola Akun\n[2] Data Dokter\n[3] Tarif Ongkir\n[0] Keluar\n");
        cetakGaris();
        pilih = bacaAngka("Pilih menu", 0, 3);
        switch (pilih) {
            case 1: menuKelolaAkun(); break;
            case 2: menuKelolaDokter(); break;
            case 3: menuTarif(); break;
        }
    } while (pilih != 0);
}

void menuManager() {
    int pilih;
    do {
        bersihLayar();
        cetakBanner("MENU MANAGER");
        cetakSesi();
        printf("\n[1] Daftar Stok (hanya lihat)\n[2] Laporan Penjualan\n[3] Laporan Restock\n[0] Keluar\n");
        cetakGaris();
        pilih = bacaAngka("Pilih menu", 0, 3);
        switch (pilih) {
            case 1: tampilDaftarStok(0); break;
            case 2: menuLaporanPenjualan(); break;
            case 3: menuLaporanRestock(); break;
        }
    } while (pilih != 0);
}

void menuApoteker() {
    int pilih;
    do {
        bersihLayar();
        cetakBanner("MENU APOTEKER");
        cetakSesi();
        printf("\n[1] Data Obat\n[2] Data Supplier\n[3] Monitoring Stok & Restock\n");
        printf("[4] Penerimaan Restock\n[5] Pesanan Masuk\n[0] Keluar\n");
        cetakGaris();
        pilih = bacaAngka("Pilih menu", 0, 5);
        switch (pilih) {
            case 1: menuKelolaObat(); break;
            case 2: menuSupplier(); break;
            case 3: menuMonitoringRestock(); break;
            case 4: menuPenerimaanRestock(); break;
            case 5: menuPesananMasuk(); break;
        }
    } while (pilih != 0);
}

void menuDokter() {
    int pilih;
    do {
        bersihLayar();
        cetakBanner("MENU DOKTER");
        cetakSesi();
        printf("\n[1] Antrean Konsultasi\n[2] Riwayat Konsultasi\n[0] Keluar\n");
        cetakGaris();
        pilih = bacaAngka("Pilih menu", 0, 2);
        switch (pilih) {
            case 1: menuAntreanDokter(); break;
            case 2: menuRiwayatKonsultasi(); break;
        }
    } while (pilih != 0);
}

void menuCustomer() {
    int pilih;
    do {
        bersihLayar();
        cetakBanner("MENU CUSTOMER");
        cetakSesi();
        printf("\n[1] Katalog Obat\n[2] Keranjang Belanja   (%d item)\n", jumlahKeranjang);
        printf("[3] Riwayat & Lacak Pesanan\n[4] Riwayat Konsultasi\n[0] Keluar\n");
        cetakGaris();
        pilih = bacaAngka("Pilih menu", 0, 4);
        switch (pilih) {
            case 1: menuKatalog(); break;
            case 2: menuKeranjang(); break;
            case 3: menuRiwayatCustomer(); break;
            case 4: menuRiwayatKonsultasi(); break;
        }
    } while (pilih != 0);
    jumlahKeranjang = 0;          /* keranjang dikosongkan saat keluar */
}

/* dipanggil setelah login berhasil */
void menuSesuaiPeran() {
    switch (peranLogin) {
        case ADMIN:    menuAdmin(); break;
        case MANAGER:  menuManager(); break;
        case APOTEKER: menuApoteker(); break;
        case DOKTER:   menuDokter(); break;
        case CUSTOMER: menuCustomer(); break;
    }
    idAkunLogin = 0;              /* logout */
    peranLogin = 0;
}
