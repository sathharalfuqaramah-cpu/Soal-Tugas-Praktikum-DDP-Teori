// input_b.c++
#include <iostream>
#include <string.h>
#include <iomanip>
#include <cstring>
#include <fstream>
#include "input_h.h++"

using namespace std;

void tanggalCuci(laundry *cuci, tanggal *date, int jumlahData)
{
    cout << "Masukkan Tanggal\n";
    cout << "Tahun   : ";
    cin >> date[jumlahData].year;

    cout << "Bulan   : ";
    cin >> date[jumlahData].month;

    if (date[jumlahData].month > 12)
    {
        while (date[jumlahData].month > 12)
        {
            cout << "\nBulan Tidak Sesuai! Silahkan Masukkan Ulang\n";
            cout << "Tahun   : " << date[jumlahData].year << "\n";
            cout << "Bulan   : ";
            cin >> date[jumlahData].month;
        }
    }

    cout << "Tanggal : ";
    cin >> date[jumlahData].day;

    if (date[jumlahData].month == 2 && date[jumlahData].day > 29)
    {
        while (date[jumlahData].day > 29)
        {
            cout << "\nTanggal Tidak Sesuai! Silahkan Masukkan Ulang\n";
            cout << "Tahun   : " << date[jumlahData].year << "\n";
            cout << "Bulan   : " << date[jumlahData].month << "\n";
            cout << "Tanggal : ";
            cin >> date[jumlahData].day;
        } 
    }
    else if ((date[jumlahData].month == 4 || date[jumlahData].month == 6 || date[jumlahData].month == 9 || date[jumlahData].month == 11) && date[jumlahData].day > 30)
    {
        while (date[jumlahData].day > 30)
        {
            cout << "\nTanggal Tidak Sesuai! Silahkan Masukkan Ulang\n";
            cout << "Tahun   : " << date[jumlahData].year << "\n";
            cout << "Bulan   : " << date[jumlahData].month << "\n";
            cout << "Tanggal : ";
            cin >> date[jumlahData].day;
        } 
    }
    else if (date[jumlahData].day > 31)
    {
        while (date[jumlahData].day > 31)
        {
            cout << "\nTanggal Tidak Sesuai! Silahkan Masukkan Ulang\n";
            cout << "Tahun   : " << date[jumlahData].year << "\n";
            cout << "Bulan   : " << date[jumlahData].month << "\n";
            cout << "Tanggal   : ";
            cin >> date[jumlahData].day;
        } 
    }
}

void inputCuci(laundry *cuci, tanggal *date, int jumlahData)
{
    
    if (date[jumlahData].year < date[jumlahData - 1].year)
    {
        while (date[jumlahData].year < date[jumlahData - 1].year)
        {
            cout << "\nTahun Tidak Sesuai! Silahkan Masukkan Ulang\n";
            cout << "Tahun   : ";
            cin >> date[jumlahData].year;
        }
    }

    int totalCuciSaja[jumlahData];
    int totalCuciSetrika[jumlahData];
    cout << "\nNo: " << jumlahData + 1;

    cout << "No. Transaksi: ";
    ostringstream noTransaksi;
    noTransaksi << "L"
                << date[jumlahData].year
                << setfill('0')
                << setw(2) << date[jumlahData].month
                << setw(2) << date[jumlahData].day
                << setw(3) << jumlahData + 1;
    strcpy(cuci[jumlahData].noTransaksi, noTransaksi.str().c_str());
    cout << "\n";
    cout << cuci[jumlahData].noTransaksi;
    cout << "\n";

    cout << "Nama Pelanggan: ";
    cin.ignore();
    cin.getline(cuci[jumlahData].namaPelanggan, 50);

    cout << "\nLayanan: \n 1 | Cuci Saja\n 2 | Cuci & Setrika\n 3 | Cuci Saja + Cuci & Setrika\nPilih Layanan: ";
    cin >> cuci[jumlahData].pilihan;

    if (cuci[jumlahData].pilihan < 1 || cuci[jumlahData].pilihan > 3)
    {
        do
        {
            cout << "\n=== Layanan Tidak Valid! Silahkan masukkan ulang ===\n";
            cout << "Layanan: \n 1 | Cuci Saja\n 2 | Cuci + Setrika\n 3 | Cuci Saja + Cuci & Setrika\nPilih Layanan: ";
            cin >> cuci[jumlahData].pilihan;
        } while (cuci[jumlahData].pilihan < 1 || cuci[jumlahData].pilihan > 3);
    }

    if (cuci[jumlahData].pilihan == 1)
    {
        cout << "Layanan Cuci Saja\n";
        cout << "Masukkan Berat Pakaian (Kg): ";
        cin >> cuci[jumlahData].kgCuciSaja;

        cuci[jumlahData].totalBiaya = cuci[jumlahData].kgCuciSaja * 8000;
    }
    else if (cuci[jumlahData].pilihan == 2)
    {
        cout << "\nLayanan Cuci & Setrika\n";
        cout << "Masukkan Berat Pakaian (Kg): ";
        cin >> cuci[jumlahData].kgCuciSetrika;

        cuci[jumlahData].totalBiaya = cuci[jumlahData].kgCuciSetrika * 10000;
    }
    else
    {
        cout << "\nLayanan Cuci Saja + Cuci & Setrika\n";
        cout << "Masukkan Berat Pakaian untuk Cuci Saja (Kg): ";
        cin >> cuci[jumlahData].kgCuciSaja;

        cout << "Masukkan Berat Pakaian untuk Cuci Saja & Setrika (Kg): ";
        cin >> cuci[jumlahData].kgCuciSetrika;

        cuci[jumlahData].totalBiaya = (cuci[jumlahData].kgCuciSaja * 8000) + (cuci[jumlahData].kgCuciSetrika * 10000);
    }

    cout << "Total Biaya: Rp. " << cuci[jumlahData].totalBiaya;
}

void fakturLaundry(laundry *cuci, tanggal *date, int jumlahData)
{
    cout << "\n\n================================================================\n";
    cout << "                  FAKTUR PENERIMAAN LAUNDRY\n";
    cout << "================================================================\n";

    cout << left << setw(20) << setfill(' ') << "No. Transaksicuci" << ": " << cuci[jumlahData].noTransaksi << "\n";

    cout << left << setw(20) << setfill(' ') << "Tanggal Terima"
         << ": " << right << setfill('0')
         << setw(2) << date[jumlahData].day << "-"
         << setw(2) << date[jumlahData].month << "-"
         << date[jumlahData].year << "\n";

    cout << left << setw(20) << setfill(' ') << "Nama Pelanggan"
         << ": " << cuci[jumlahData].namaPelanggan << "\n";

    cout << "----------------------------------------------------------------\n";

    cout << left
         << setw(5) << " No. "
         << setw(20) << "Layanan"
         << setw(15) << "Berat (Kg)"
         << setw(15) << "Harga/Kg"
         << setw(15) << "Subtotal" << "\n";

    cout << "----------------------------------------------------------------\n";

    if (cuci[jumlahData].pilihan == 1)
    {
        cout << setw(5) << jumlahData + 1
             << setw(20) << "Cuci Saja"
             << setw(15) << cuci[jumlahData].kgCuciSaja
             << setw(15) << "Rp. 8000"
             << "Rp." << setw(15) << cuci[jumlahData].totalBiaya << "\n";
    }
    else if (cuci[jumlahData].pilihan == 2)
    {
        cout << setw(5) << jumlahData + 1
             << setw(20) << "Cuci & Setrika"
             << setw(15) << cuci[jumlahData].kgCuciSetrika
             << setw(15) << "Rp. 10000"
             << "Rp." << setw(15) << cuci[jumlahData].totalBiaya << "\n";
    }
    else
    {
        cout << setw(5) << jumlahData + 1
             << setw(20) << "Cuci Saja"
             << setw(15) << cuci[jumlahData].kgCuciSaja
             << setw(15) << "Rp. 8000"
             << "Rp." << setw(15) << cuci[jumlahData].kgCuciSaja * 8000 << "\n";

        cout << setw(5) << jumlahData + 2
             << setw(20) << "Cuci & Setrika"
             << setw(15) << cuci[jumlahData].kgCuciSetrika
             << setw(15) << "Rp. 10000"
             << "Rp." << setw(15) << cuci[jumlahData].kgCuciSetrika * 10000 << "\n";
    }

    cout << "----------------------------------------------------------------\n";

    cout << setw(25) << "Total Berat: "
         << left << setw(15)
         << cuci[jumlahData].kgCuciSaja + cuci[jumlahData].kgCuciSetrika
         << setw(15) << "Total Biaya: "
         << "Rp." << left << setw(15) << cuci[jumlahData].totalBiaya << "\n";

    cout << "----------------------------------------------------------------\n";

    cout << left << setw(20) << "Status" << ": ";
    cin >> cuci[jumlahData].status;

    cout << left << setw(20) << "Estimasi Selesai"
         << ": " << right << setfill('0')
         << setw(2) << date[jumlahData].day + 2 << "-"
         << setw(2) << date[jumlahData].month << "-"
         << date[jumlahData].year << "\n";

    cout << "================================================================\n";
}

void simpanData(laundry *cuci, tanggal *date, int jumlahData)
{
    ofstream file("transaksi.dat", ios::binary | ios::app);

    file.write((char *)&cuci[jumlahData], sizeof(laundry));
    file.write((char *)&date[jumlahData], sizeof(tanggal));

    file.close();
}