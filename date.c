/* File        : date.c */
/* Deskripsi   : Unit untuk keperluan ADT Date */

/***************************/
/*  BODY PRIMITIF DATE     */
/***************************/

#include <stdio.h>
#include <math.h>
#include "date.h"

/*********** Operasi Primitif ************/
/* Constructor Membentuk sebuah DATE, dengan nilai default adalah 01/01/1900 */
void CreateDate(date *D)
{
	SetTgl(01, &(*D));
	SetBln(01, &(*D));
	SetThn(1900, &(*D));
}

/******* Selector komponen **********/
/* Mengambil bagian Tgl dari date */
int GetTgl(date D)
{
	return (D.Tgl);
}

/* Mengambil bagian Bln dari date */
int GetBln(date D)
{
	return (D.Bln);
}

/* Mengambil bagian Thn dari date */
int GetThn(date D)
{
	return (D.Thn);
}

/****** Pengubah komponen ******/
/* Memberi nilai untuk Tgl */
void SetTgl(int NewTgl, date *D)
{
	(*D).Tgl = NewTgl;
}

/* Memberi nilai untuk Bln */
void SetBln(int NewBln, date *D)
{
	(*D).Bln = NewBln;
}

/* Memberi nilai untuk Thn */
void SetThn(int NewThn, date *D)
{
	(*D).Thn = NewThn;
}

/****** Kelompok Interaksi dengan I/O device, BACA/TULIS ******/
/* Membentuk DATE dari iTgl, iBln dan iThn yang dibaca dari keyboard */
void ReadDate(date *D)
{
	int hari, bulan, tahun;
	boolean status = false;
	while (!status)
	{
		printf("Masukkan Tanggal (dd mm yyyy): ");
        scanf("%d %d %d", &hari, &bulan, &tahun);
		SetTgl(hari, D);
    	SetBln(bulan, D);
    	SetThn(tahun, D);
		if (isValid(*D)){
			status = true;
		} else {
			printf("Tanggal tidak valid! Silakan ulangi.\n");
		}
	}
}

/* Memeriksa apakah suatu tanggal valid, yaitu dengan memperhatikan batas akhir per bulan */
boolean isValid(date D)
{
	if ((GetThn(D) < 1900) || (GetThn(D) > 30000) || (GetBln(D) < 1) || (GetBln(D) > 12) || (GetTgl(D) < 1) || (GetTgl(D) > getEndDate(D)))
		return (false);
	else
		return (true);
}

/* Print nilai D dengan format dd/mm/yyyy */
void PrintObj(date D)
{
	printf("%d/%d/%d\n", GetTgl(D), GetBln(D), GetThn(D));
}

/****** Operator Relasional ******/
/* Memeriksa apakah suatu tanggal adalah kabisat; Dipakai untuk bulan == 2 saja
Harusnya kabisat adalah thn yang habis dibagi 4, atau habis dibagi 100 dan 400, tapi implementasinya seringkali hanya menggunakan 4 sebagai pembagi */
boolean isKabisat(date D)
{
	int year = GetThn(D);
	if (year % 400 == 0 || year % 4 == 0 && year % 100 != 0)
	{
		return true;
	}
	else
	{
		return false;
	}
}

/***** Predikat lain *******/
/* Memberikan tanggal terakhir dari sebuah bulan */
int getEndDate(date D)
{
	int month = GetBln(D);
	switch (month)
	{
	case 1:
	case 3:
	case 5:
	case 7:
	case 8:
	case 10:
	case 12:
		return 31;
	case 4:
	case 6:
	case 9:
	case 11:
		return 30;
	case 2:
		if (isKabisat(D))
		{
			return 29;
		}
		else
		{
			return 28;
		}
	default:
		return 0;
	}
}

/* Menampilkan tanggal sebelumnya dari sebuah Date
	I.S = Tanggal tertentu diketahui
	F.S = Tanggal sebelumnya diketahui
	Hal yang perlu diketahui : Batas akhir tiap bulan dan jika jan, thn-1 */
void DateBefore(date D)
{
	int day = GetTgl(D);
	int month = GetBln(D);
	int year = GetThn(D);
	if (day > 1)
	{
		day = day - 1;
	}
	else
	{
		if (month == 1)
		{
			day = 31;
			month = 12;
			year = year - 1;
		}
		else
		{
			month = month - 1;
			date temp;
			SetBln(month, &temp);
			SetThn(year, &temp);
			day = getEndDate(temp);
		}
	}
	date prevD;
	SetBln(month, &prevD);
	SetTgl(day, &prevD);
	SetThn(year, &prevD);

	PrintObj(prevD);
}

/* Menampilkan tanggal berikutnya dari sebuah Date
	I.S = Tanggal tertentu diketahui
	F.S = Tanggal berikutnya diketahui
	Hal yang perlu diketahui : Batas akhir tiap bulan dan jika des, thn+1 */
void NextDate(date D)
{
	int day = GetTgl(D);
	int month = GetBln(D);
	int year = GetThn(D);
	if (day == 31 && month == 12)
	{
		day = 1;
		month = 1;
		year = year + 1;
	}
	else if (day == getEndDate(D))
	{
		day = 1;
		month = month + 1;
	}
	else
	{
		day = day + 1;
	}
	date nextD;
	SetTgl(day, &nextD);
	SetBln(month, &nextD);
	SetThn(year, &nextD);

	PrintObj(nextD);
}

/* Menampilkan selisih dua tanggal
	I.S = 2 buah Tanggal tertentu diketahui
	F.S = Tampil selisih dua buah tanggal
	Asumsi : 1 tahun = 365 hari */
void DifferenceDate(date D1, date D2)
{
	long TotalHari1, TotalHari2, selisih;

	TotalHari1 = GetThn(D1) * 365;
	for (int i = 1; i < GetBln(D1); i++)
	{
		date temp;
		SetBln(i, &temp);
		SetThn(GetThn(D1), &temp);
		TotalHari1 += getEndDate(temp);
	}
	TotalHari1 = TotalHari1 + GetTgl(D1);

	TotalHari2 = GetThn(D2) * 365;
	for (int i = 1; i < GetBln(D2); i++)
	{
		date temp;
		SetBln(i, &temp);
		SetThn(GetThn(D2), &temp);
		TotalHari2 += getEndDate(temp);
	}
	TotalHari2 = TotalHari2 + GetTgl(D2);

	if (TotalHari1 > TotalHari2)
	{
		selisih = TotalHari1 - TotalHari2;
	}
	else
	{
		selisih = TotalHari2 - TotalHari1;
	}

	printf("selisih kedua tanggal adalah: %ld hari\n", selisih);
}
