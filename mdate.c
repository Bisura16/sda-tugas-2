/* Nama Program : mdate.c
	Deskripsi : Driver untuk menggunakan unit ADT Date
			yang ada di date.h dan date.c
*/

#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include "date.h"

/* P R O G R A M   U T A M A   */
int main(){
	 date D1, D2, D3, D4;
	 char lagi = 'y';

	/* Algoritma : Procedure yang isi bodynya call thd semua feature yang ada */
	for (;;){
		system ("cls");
		printf("=== UJI SEMUA MODUL DATE ===\n\n");

		CreateDate (&D1);
		printf ("\nHasil CreateDate (&D1), maka D1 bernilai : ");
		PrintObj (D1);
		printf("\n----------------------------\n");
		printf("   Hasil input D1: ");
		ReadDate(&D1);
		printf("\n\n");
		printf("3. Pengecekan Tahun Kabisat:\n");
		if (isKabisat(D1)) {
            printf("   Tahun %d adalah KABISAT.\n", GetThn(D1));
        } else {
            printf("   Tahun %d BUKAN Kabisat.\n", GetThn(D1));
        }
		printf("\n");
		printf("4. Manipulasi Tanggal:\n");
		printf("   Besoknya D1 adalah    : ");
		NextDate(D1);
		printf("\n   Kemarinnya D1 adalah  : ");
		DateBefore(D1);
		printf("\n\n");
		// 5. Uji DifferenceDate
        printf("5. Menghitung Selisih:\n");
        printf("   Masukkan tanggal kedua (D2):\n");
        ReadDate(&D2);
        printf("   Selisih D1 dan D2: ");
        DifferenceDate(D1, D2); // Fungsi ini memanggil printf di dalamnya
        printf("\n");

        // 6. Cek pengulangan
        printf("==========================================\n");
        printf("Ingin mengulang pengujian? (y/n): ");
        scanf(" %c", &lagi);

        if (lagi == 'n' || lagi == 'N') {
            printf("\nTerima kasih, Bimo! Program selesai.\n");
            break; // Keluar dari for(;;)
        }
		//lakukan set tanggal, bulan, dan tahun, simpan hasil ke var D2
		//tampilkan D2
		//dan seterusnya uji semua modul yang ada di file body 
		//spesification-nya (date.cpp) dengan cara memanggil dari driver 
		//(modul main) ini
	}
return 0;
}
