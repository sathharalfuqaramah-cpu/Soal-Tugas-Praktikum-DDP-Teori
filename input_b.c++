// input_b.c++
#include <iostream>
#include <iomanip>
#include <cstring>
#include <fstream>
#include <sstream>
#include "input_h.h++"

using namespace std;

void tanggalCuci(laundry *cuci, tanggal *date, int jumlahData)
{
    cout << "Masukkan Tanggal\n";
    cout << "Tahun   : ";
    cin >> date[jumlahData].year;

    if (jumlahData > 0 && date[jumlahData].year < date[jumlahData - 1].year)
    {
        while (date[jumlahData].year < date[jumlahData - 1].year)
        {
            cout << "\nTahun Tidak Sesuai! Silahkan Masukkan Ulang\n";
            cout << "Tahun   : ";
            cin >> date[jumlahData].year;
        }
    }

    cout << "Bulan (masukkan dengan angka) : ";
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
        while (date[jumlahData].day > 29) // jika Bulan : 2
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
        while (date[jumlahData].day > 30) // Untuk Tanggal 30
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
        while (date[jumlahData].day > 31) // Untuk Tanggal 31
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

    cout << "\nNo: " << jumlahData + 1;

    cout << "\nNo. Transaksi: ";
    ostringstream noTransaksi;
    noTransaksi << "L"
                << date[jumlahData].year
                << setfill('0')
                << setw(2) << date[jumlahData].month
                << setw(2) << date[jumlahData].day
                << setw(3) << jumlahData + 1;
    strcpy(cuci[jumlahData].noTransaksi, noTransaksi.str().c_str());
    cout << cuci[jumlahData].noTransaksi;
    cout << "\n";

    cout << "Nama Pelanggan: ";
    cin.ignore();
    cin.getline(cuci[jumlahData].namaPelanggan, 50);

    cout << "\nLayanan: \n 1 | Cuci Saja\n 2 | Cuci & Setrika\n 3 | Cuci Saja & Cuci + Setrika\nPilih Layanan: ";
    cin >> cuci[jumlahData].pilihan;

    
    if (cuci[jumlahData].pilihan < 1 || cuci[jumlahData].pilihan > 3)
    {
        do
        {
            cout << "\n=== Layanan Tidak Valid! Silahkan masukkan ulang ===\n";
            cout << "Layanan: \n 1 | Cuci Saja\n 2 | Cuci + Setrika\n 3 | Cuci Saja & Cuci + Setrika\nPilih Layanan: ";
            cin >> cuci[jumlahData].pilihan;
        } while (cuci[jumlahData].pilihan < 1 || cuci[jumlahData].pilihan > 3);
    }


    cuci[jumlahData].kgCuciSetrika = 0;
    cuci[jumlahData].kgCuciSaja = 0;
    if (cuci[jumlahData].pilihan == 1) // Output : Cuci Saja
    {
        cout << "Layanan Cuci Saja\n";
        cout << "Masukkan Berat Pakaian (Kg): ";
        cin >> cuci[jumlahData].kgCuciSaja;

        cuci[jumlahData].totalBiaya = cuci[jumlahData].kgCuciSaja * 8000;
    }
    else if (cuci[jumlahData].pilihan == 2) // Output : Cuci + Setrika
    {
        cout << "\nLayanan Cuci + Setrika\n";
        cout << "Masukkan Berat Pakaian (Kg): ";
        cin >> cuci[jumlahData].kgCuciSetrika;

        cuci[jumlahData].totalBiaya = cuci[jumlahData].kgCuciSetrika * 10000;
    }
    else // Output : Cuci Saja & Cuci + Setrika
    {
        cout << "\nLayanan Cuci Saja & Cuci + Setrika\n";
        cout << "Masukkan Berat Pakaian untuk Cuci Saja (Kg): ";
        cin >> cuci[jumlahData].kgCuciSaja;

        cout << "Masukkan Berat Pakaian untuk Cuci Saja & Setrika (Kg): ";
        cin >> cuci[jumlahData].kgCuciSetrika;

        cuci[jumlahData].totalBiaya = (cuci[jumlahData].kgCuciSaja * 8000) + (cuci[jumlahData].kgCuciSetrika * 10000);
    }

    cout << "Total Biaya: Rp. " << cuci[jumlahData].totalBiaya << "\n";
    cout << "Status: ";
    cin >> cuci[jumlahData].status; 
}

void simpanData(laundry *cuci, tanggal *date, int jumlahData)
{
    ofstream file("transaksi.dat", ios::binary | ios::app);

    file.write((char *)&cuci[jumlahData], sizeof(laundry));
    file.write((char *)&date[jumlahData], sizeof(tanggal));

    file.close();
}

void ubahstatus(laundry *cuci, tanggal *date, int jumlahData)
{
    fstream file("transaksi.dat", ios::in | ios::out | ios::binary);

    if(!file)
    {
        cout << "Gagal Membuka file transaksi.dat!\n";
        return;
    }

    char nocari[20];
    cout << "\n----------------------- Mengubah Status -----------------------\n";
    cout << "Masukkan No. Transaksasi yang ingin diubah : ";
    cin >> nocari;

    laundry l;
    bool ketemu = false;
    streampos pos;
    while(true)
    {
    	pos = file.tellg();
    	if(!file.read((char*)&l, sizeof(laundry))) 
    	{
    		break;
		}
		if(strcmp(l.noTransaksi, nocari) == 0)
		{
            ketemu = true;
            cout << "\nDetail Transaksi Saat Ini\n";
            cout << "No. Transaksi : " << l.noTransaksi << endl;
            cout << "Nama Pelanggan : " << l.namaPelanggan << endl;
            cout << "Status Lama : " << l.status;

            if(l.status[0] == 'P' || l.status[0] == 'p')
            {
                cout << " (Proses)\n";
            } else if(l.status[0] == 'S' || l.status[0] == 's')
            {
                cout << " (Selesai)\n";
            } else if(l.status[0] == 'D' || l.status[0] == 'd')
            {
                cout << " (Diambil)\n";
            } else 
            {
                cout << "Anda salah input\n";
            }

            char statusbaru;
            cout << "Masukkan Status Baru (P/S/D) : ";
            cin >> statusbaru;

            l.status[0] = statusbaru;
            l.status[1] = '\0';
            
            file.clear();
            file.seekp(pos, ios::beg);
            file.write((char*)&l, sizeof(laundry));
            cout << "\nTransaksi Status Berhasil Diperbarui\n";
            break;
        }
        file.seekg(sizeof(tanggal), ios::cur);
    }
    if(!ketemu)
    {
        cout << "\nNo. Transaksi " << nocari << " Tidak ditemukan\n";
    }
    file.close();
}
