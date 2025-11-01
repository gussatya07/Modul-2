#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Fungsi untuk membersihkan buffer input
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Fungsi validasi input angka (double)
double validasiDouble()
{
    char input[100];
    double angka;
    char *endptr;

    while (1)
    {
        if (fgets(input, sizeof(input), stdin) != NULL)
        {
            input[strcspn(input, "\n")] = 0; // hapus newline

            angka = strtod(input, &endptr);
            if (*endptr == '\0' && input[0] != '\0')
            {
                return angka;
            }
            else
            {
                printf("Input harus berupa angka, silahkan ulangi kembali: ");
            }
        }
        else
        {
            printf("Terjadi kesalahan input, silahkan ulangi kembali: ");
            clearInputBuffer();
        }
    }
}

// Fungsi menghitung angsuran pinjaman
void hitungAngsuran()
{
    double pinjaman, bunga, lamaCicilan;
    double bungaPerBulan, angsuranPerBulan, totalBayar, totalBunga;

    printf("\n=== PROGRAM MENGHITUNG ANGSURAN PINJAMAN ===\n\n");

    printf("Masukkan jumlah pinjaman (Rp): ");
    pinjaman = validasiDouble();

    printf("Masukkan suku bunga per tahun (%%): ");
    bunga = validasiDouble();

    printf("Masukkan lama cicilan (bulan): ");
    lamaCicilan = validasiDouble();

    // Konversi bunga tahunan ke bunga per bulan
    bungaPerBulan = bunga / 12.0 / 100.0;

    // Rumus anuitas
    angsuranPerBulan = pinjaman * (bungaPerBulan * pow(1 + bungaPerBulan, lamaCicilan)) /
                       (pow(1 + bungaPerBulan, lamaCicilan) - 1);

    totalBayar = angsuranPerBulan * lamaCicilan;
    totalBunga = totalBayar - pinjaman;

    printf("\n================ HASIL PERHITUNGAN ================\n");
    printf("Jumlah Pinjaman      : Rp %.2lf\n", pinjaman);
    printf("Suku Bunga Tahunan   : %.2lf%%\n", bunga);
    printf("Lama Cicilan         : %.0lf bulan\n", lamaCicilan);
    printf("Angsuran per Bulan   : Rp %.2lf\n", angsuranPerBulan);
    printf("Total Bunga Dibayar  : Rp %.2lf\n", totalBunga);
    printf("Total Pembayaran     : Rp %.2lf\n", totalBayar);
    printf("===================================================\n");

    // Tabel angsuran detail
    printf("\nTABEL RINCIAN ANGSURAN\n");
    printf("-------------------------------------------------------------------------------\n");
    printf("| Bulan | Bunga (Rp)     | Pokok (Rp)     | Angsuran (Rp)   | Sisa Pinjaman (Rp) |\n");
    printf("-------------------------------------------------------------------------------\n");

    double sisaPinjaman = pinjaman;
    for (int i = 1; i <= (int)lamaCicilan; i++)
    {
        double bungaBulanIni = sisaPinjaman * bungaPerBulan;
        double pokokBulanIni = angsuranPerBulan - bungaBulanIni;
        sisaPinjaman -= pokokBulanIni;
        if (sisaPinjaman < 0) sisaPinjaman = 0;
        printf("| %5d | Rp %-12.2lf | Rp %-12.2lf | Rp %-13.2lf | Rp %-16.2lf |\n",
               i, bungaBulanIni, pokokBulanIni, angsuranPerBulan, sisaPinjaman);
    }
    printf("-------------------------------------------------------------------------------\n");
}

// Menu utama
void menu()
{
    int pilihan;
    char ulang;

    do
    {
        printf("||====================================================================||\n");
        printf("||                            KELOMPOK 12                             ||\n");
        printf("||====================================================================||\n");
        printf("|| I Gusti Putu Ngurah Diandra Aresta Pramana Putra       (2505551106)||\n");
        printf("|| I Made Mogiyana Sugesta                                (2505551129)||\n");
        printf("|| Frans Andaryadi Bangun                                 (2505551092)||\n");
        printf("|| Ni Luh Angelina Nadia                                  (2505551012)||\n");
        printf("|| Carene Ozora Patricia                                  (2505551093)||\n");
        printf("|| I Putu Satya Prawira Artawan                           (2505551149)||\n");
        printf("|| I Nyoman Adi Dharma Wijaya                             (2505551065)||\n");
        printf("||====================================================================||\n");

        printf("\nTekan ENTER untuk melanjutkan...");
        getchar();
        system("cls || clear"); // bisa di Windows & Linux

        printf("||======================||\n");
        printf("||      MENU PROGRAM    ||\n");
        printf("||======================||\n");
        printf("|| 1. Hitung Angsuran   ||\n");
        printf("|| 2. Keluar            ||\n");
        printf("||======================||\n");
        printf("Pilih menu (1/2): ");
        pilihan = (int)validasiDouble();

        switch (pilihan)
        {
        case 1:
            hitungAngsuran();
            break;
        case 2:
            printf("Terima kasih telah menggunakan program ini.\n");
            return;
        default:
            printf("Pilihan tidak valid.\n");
            break;
        }

        printf("\nApakah Anda ingin mengulang program? (y/n): ");
        scanf(" %c", &ulang);
        clearInputBuffer();

        if (ulang == 'y' || ulang == 'Y')
        {
            system("cls || clear");
        }
        else if (ulang == 'n' || ulang == 'N')
        {
            printf("Anda memilih untuk keluar dari program.\n");
            break;
        }
        else
        {
            printf("Input tidak valid, keluar otomatis.\n");
            break;
        }

    } while (1);
}

int main()
{
    menu();
    return 0;
}
