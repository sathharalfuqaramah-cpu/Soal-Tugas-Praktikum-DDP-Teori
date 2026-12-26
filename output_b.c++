// output_b.c++
#include <iostream>
#include <fstream>
#include <iomanip>
#include "output_h.h++"

using namespace std;

int bukaFile(laundry *cuci, tanggal *date, int jumlahData)
{
    ifstream file("transaksi.dat", ios::binary);
    int Data = 0;

    while (Data < jumlahData && file.read((char *)&cuci[Data], sizeof(laundry)) && file.read((char *)&date[Data], sizeof(tanggal)))
    {
        Data++;
    }

    return Data;
}

void infoTransaksi(laundry *cuci, tanggal *date, int jumlahData)
{
    cout << "Seluruh Transaksi" << "\n\n";
    cout << "===========================================================================================================\n";
    cout << "                                           Transaksi\n";
    cout << "===========================================================================================================\n";
    cout << left << setfill(' ')
         << setw(5) << "No."
         << setw(12) << "Tanggal"
         << setw(18) << "No. Transaksi"
         << setw(20) << "Pelanggan"
         << setw(29) << "Layanan"
         << setw(15) << "Total Biaya"
         << setw(11) << "Status" << "\n";
    cout << "-----------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < jumlahData; i++)
    {
        cout << left << setfill(' ')
             << setw(5) << i + 1;

        cout << right << setfill('0') << setw(2) << date[i].day << "-" << setw(2) << date[i].month << "-";
        cout << left << setfill(' ') << setw(6) << date[i].year
             << setw(18) << cuci[i].noTransaksi
             << setw(20) << cuci[i].namaPelanggan;

        if (cuci[i].pilihan == 1)
        {
            cout << setw(29) << "Cuci Saja";
        }
        else if (cuci[i].pilihan == 2)
        {
            cout << setw(29) << "Cuci & Setrika";
        }
        else
        {
            cout << setw(29) << "Cuci Saja + Cuci & Setrika";
        }

        cout << setw(15) << cuci[i].totalBiaya
             << setw(10) << cuci[i].status << "\n";

        cout << "-----------------------------------------------------------------------------------------------------------\n";
    }
}

// LAPORAN RENTANG TANGGAL
void laporanTanggal(laundry *cuci, tanggal *date, int jumlahData)
{
    if (jumlahData <= 0)
    {
        cout << "Belum ada data transaksi.\n";
        return;
    }

    cout << "=====================================================================================================================\n";
    cout << "                                            LAPORAN TRANSAKSI LAUNDRY\n";
    cout << "=====================================================================================================================\n";

    cout << "Periode: " << setfill('0')
         << setw(2) << date[0].day << "-"
         << setw(2) << date[0].month << "-"
         << setw(4) << date[0].year
         << " s/d "
         << setw(2) << date[jumlahData - 1].day << "-"
         << setw(2) << date[jumlahData - 1].month << "-"
         << setw(4) << date[jumlahData - 1].year << "\n\n";

    cout << "---------------------------------------------------------------------------------------------------------------------\n";

    cout << left << setfill(' ')
         << setw(5) << "No."
         << setw(18) << "No. Transaksi"
         << setw(15) << "Pelanggan"
         << setw(17) << "Cuci Saja (Kg)"
         << setw(29) << "Cuci Saja & Setrika (Kg)"
         << setw(20) << "Total Berat (Kg)"
         << setw(14) << "Total Biaya" << "\n";

    cout << "---------------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < jumlahData; i++)
    {
        cout << left << setfill(' ')
             << setw(5) << i + 1
             << setw(18) << cuci[i].noTransaksi
             << setw(15) << cuci[i].namaPelanggan
             << right
             << setw(10) << cuci[i].kgCuciSaja << " Kg"
             << setw(24) << cuci[i].kgCuciSetrika << " Kg"
             << setw(16) << cuci[i].kgCuciSaja + cuci[i].kgCuciSetrika << " Kg"
             << setw(10) << "Rp. " << cuci[i].totalBiaya << "\n";
    }
    cout << "---------------------------------------------------------------------------------------------------------------------\n";

    int totalCS = 0;
    int totalCSS = 0;
    int totalB = 0;
    int totalBY = 0;
    for (int i = 0; i < jumlahData; i++)
    {
        totalCS += cuci[i].kgCuciSaja;
        totalCSS += cuci[i].kgCuciSetrika;
        totalB += cuci[i].kgCuciSaja + cuci[i].kgCuciSetrika;
        totalBY += cuci[i].totalBiaya;
    }

    cout << left << setfill(' ') << setw(38) << "TOTAL : "
         << right
         << setw(10) << totalCS << " Kg"
         << setw(24) << totalCSS << " Kg"
         << setw(16) << totalB << " Kg"
         << setw(10) << "Rp. " << totalBY << "\n";

    cout << "---------------------------------------------------------------------------------------------------------------------\n";
}
