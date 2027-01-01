//output_h.h++
#ifndef OUTPUT_H
#define OUTPUT_H

#include "data_h.h++"

int bukaFile (laundry *cuci, tanggal *date, int jumlahData);
void laporanTanggal(laundry *cuci, tanggal *date, int jumlahData);
void infoTransaksi(laundry *cuci, tanggal *date, int jumlahData);
void cariTransaksi(laundry *cuci, tanggal *date, int jumlahData);
void laporanharian(laundry *cuci, tanggal *date, int jumlahData);
#endif
