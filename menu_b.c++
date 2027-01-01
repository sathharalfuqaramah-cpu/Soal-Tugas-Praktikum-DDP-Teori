// menu_b.c++
#include <iostream>
#include "menu_h.h++"
#include "output_h.h++"
#include "input_h.h++"
using namespace std;

void tampilkanMenu()
{
    int pilihan;
    laundry cuci[100];
    tanggal date[100];
    int jumlahData = bukaFile(cuci, date, 100);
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
        while (pilihan < 0 || pilihan > 6)
        {
            cout << "Pilihan Salah! Silahkan Masukkan kembali"<<"\n";
            cin >> pilihan;
        }
        cout << "\n";

        switch (pilihan)
        {
        case 1:
            tanggalCuci(cuci, date, jumlahData);
            inputCuci(cuci, date, jumlahData);
            fakturLaundry(cuci, date, jumlahData);
            simpanData(cuci, date, jumlahData);
            jumlahData++;
            break;

        case 2:
            infoTransaksi(cuci, date, jumlahData);
            break;

        case 3:
            cariTransaksi(cuci, date, jumlahData);
            break;
        case 4:
            ubahstatus(cuci, date, jumlahData);
            jumlahData = bukaFile(cuci, date, 100);
            break;
        case 5:
            laporanharian(cuci, date, jumlahData);
            break;

        case 6:
            laporanTanggal(cuci, date, jumlahData);
            break;

        case 0:
            break;
        }
    } while (pilihan != 0);
}
