#include <stdio.h>

void menuKelolaObat(void);
void menuKonsultasi(void);

int main() {
    int pilihan;

    do {
        printf("\n===== APLIKASI ADUHDOK =====\n");
        printf("1. Kelola Obat\n");
        printf("2. Konsultasi\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                menuKelolaObat();
                break;

            case 2:
                menuKonsultasi();
                break;

            case 0:
                printf("Terima kasih telah menggunakan Aduhdok!\n");
                break;

            default:
                printf("Pilihan tidak tersedia!\n");
        }

    } while (pilihan != 0);

    return 0;
}