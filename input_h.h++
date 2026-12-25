#ifndef INPUT_H
#define INPUT_H

struct laundry
{  
    int no;
    char noTransaksi[20];
    char tanggal[11];
    char namaPelanggan[50];
    float kgCuciSaja = 0;
    float kgCuciSetrika = 0;
    double totalBiaya;
    char status[10];
    int pilihan;
};

struct tanggal
{
    int day;
    int month;
    int year;
};

void tanggalCuci(laundry *cuci, tanggal *date, int jumlahData);
void inputCuci(laundry *cuci, tanggal *date, int jumlahData);
void fakturLaundry(laundry *cuci, tanggal *date, int jumlahData);
#endif 