//data_h.h++
#ifndef DATA_H
#define DATA_H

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

#endif