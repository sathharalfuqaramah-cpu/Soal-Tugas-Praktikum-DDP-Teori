#include <iostream>
#include "menu_h.h++"
#include "input_h.h++"
using namespace std;

void tampilkanMenu()
{
    int pilihan;
    int jumlahData = 0;
    laundry cuci[100];
    tanggal date[100];
    do
    {
        cout << "\n\n=== SISTEM LAUNDRY ===\n";
        cout << "1. Penerimaan Cucian Baru\n";
        cout << "2. Tampilkan Semua Transaksi\n";
        cout << "3. Cari Transaksi (Berdasarkan No. Transaksi)\n";
        cout << "4. Ubah Status Pengerjaan\n";
        cout << "5. Laporan Harian\n";
        cout << "6. Laporan Rentang Tunggal\n";
        cout << "0. Keluar\n";
        cout << "Pilih Menu: ";
        cin >> pilihan;
        cout << "\n";

        switch (pilihan)
        {
        case 1: 
            tanggalCuci(&cuci[jumlahData],&date[jumlahData], jumlahData);
            inputCuci(&cuci[jumlahData],&date[jumlahData], jumlahData);
            fakturLaundry(&cuci[jumlahData],&date[jumlahData], jumlahData);
            jumlahData++;
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            break;
        case 0:
            break;
        }
    } while (pilihan != 0);
}