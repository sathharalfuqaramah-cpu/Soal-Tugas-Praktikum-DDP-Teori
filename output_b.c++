// output_b.c++
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <sstream>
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

    if (cuci[jumlahData].pilihan == 1) // Jika Layanan : Cuci Saja
    {
        cout << setw(5) << jumlahData + 1
             << setw(20) << "Cuci Saja"
             << setw(15) << cuci[jumlahData].kgCuciSaja
             << setw(15) << "Rp. 8000"
             << "Rp." << setw(15) << cuci[jumlahData].totalBiaya << "\n";
    }
    else if (cuci[jumlahData].pilihan == 2) // Jika Layanan : Cuci + Setrika
    {
        cout << setw(5) << jumlahData + 1
             << setw(20) << "Cuci & Setrika"
             << setw(15) << cuci[jumlahData].kgCuciSetrika
             << setw(15) << "Rp. 10000"
             << "Rp." << setw(15) << cuci[jumlahData].totalBiaya << "\n";
    }
    else // Jika Layanan : Cuci Saja & Cuci + Setrika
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

    cout << left << setw(20) << "Status" << ": " << cuci[jumlahData].status << "\n";

    int kerja = 2;
    int d = date[jumlahData].day;
    int m = date[jumlahData].month;
    int y = date[jumlahData].year;
    int jumlahHari = 31;

    if (m == 4 || m == 6 || m == 9 || m == 11)
    {
        jumlahHari = 30;
    }
    else if (m == 2)
    {
        jumlahHari = 29;
    }

    d += kerja;
    if (d > jumlahHari)
    {
        d -= jumlahHari;
        m++;

        if (m > 12)
        {
            m = 1;
            y++;
        }
    }

    cout << left << setfill(' ') << setw(20) << "Estimasi Selesai"
         << ": " << right << setfill('0')
         << setw(2) << d << "-"
         << setw(2) << m << "-"
         << y << setfill(' ') << "\n";

    cout << "================================================================\n";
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

void laporanTanggal(laundry *cuci, tanggal *date, int jumlahData)
{
    if (jumlahData <= 0) // Jika Data Kosong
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

    float totalCS = 0;
    float totalCSS = 0;
    float totalB = 0;
    float totalBY = 0;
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

void cariTransaksi(laundry *cuci, tanggal *date, int jumlahData)
{
    char nmrTransaksi[20];
    bool transaksi = false;
    cout << "Masukkan Nomor Transaksi: ";
    cin >> nmrTransaksi;

    for (int i = 0; i < jumlahData; i++)
    {
        if (strcmp(nmrTransaksi, cuci[i].noTransaksi) == 0)
        {
            fakturLaundry(cuci, date, i);

            transaksi = true;
            break;
        }

        if (!transaksi)
        {
            cout << "Nomor Transaksi Tidak Ditemukan\n";
        }
    }
}

void laporanharian(laundry *cuci, tanggal *date, int jumlahData)
{
    ifstream file("transaksi.dat", ios::binary);

    if(!file)
    {
        cout << "\nGagal membuka file transaksi.dat\n";
        return;
    }

    char tglcari[15];
    cout << "\n---------- Laporan Transaksi Harian ----------\n";
    cout << "Masukkan Tanggal (DD-MM-YYYY) : ";
    cin >> tglcari;
    
    int dcari = 0;
    int mcari = 0;
    int ycari = 0;
    if(sscanf(tglcari, "%d-%d-%d", &dcari, &mcari, &ycari) !=3)
    {
    	cout << "Format Tanggal Tidak Valid, Gunakan Format (DD-MM-YYYY)\n";
    	file.close();
    	return;
	}

    laundry l;
    tanggal t;
    bool adaData = false;
    int jumlahTransaksi = 0;
    double totalomset = 0;
    

    cout << "\n===========================================================================================================";
    cout << "\n                                      Laporan Transaksi Harian                                             \n";
    cout << "===========================================================================================================\n";
	cout << left << setfill(' ');
    cout << left << setw(5) << "No.";
    cout << left << setw(12) << "Tanggal";
    cout << left << setw(18) << "No. Transaksi";
    cout << left << setw(20) << "Pelanggan";
    cout << left << setw(29) << "Layanan";
    cout << left << setw(15) << "Total Belanja";
    cout << left << setw(11) << "Status" << "\n";
    cout << "-----------------------------------------------------------------------------------------------------------\n";
    
    while(file.read((char*)&l, sizeof(laundry)) && file.read((char*)&t, sizeof(tanggal)))
    {
        if(t.day == dcari && t.month == mcari && t.year == ycari)
        {
            adaData = true;
            jumlahTransaksi = jumlahTransaksi + 1;
            totalomset = totalomset + l.totalBiaya;
            
            cout << left << setfill(' ');
            cout << left << setw(5) << jumlahTransaksi;
            
            cout << right << setfill('0') << setw(2) << t.day << "-" << setw(2) << t.month << "-";
            cout << left << setfill(' ') << setw(6) << t.year;
            cout << left << setw(18) << l.noTransaksi;
            cout << left << setw(20) << l.namaPelanggan;
            
            if(l.pilihan == 1)
            {
            	cout << left << setw(29) << "Cuci Saja";
			} else if(l.pilihan == 2)
			{
				cout << left << setw(29) << "Cuci & Setrika";
			} else 
			{
				cout << left << setw(29) << "Cuci + Setrika";
			}
			cout << left << setw(15) << fixed << setprecision(0) << l.totalBiaya;
			cout << left << setw(10) << l.status << "\n";
			cout << "\n-----------------------------------------------------------------------------------------------------------\n";
            
        }
    }
    file.close();
    
	if(!adaData)
    {
        cout << "          Tidak Ada Transaksi Pada Tanggal Tersebut          \n";
        return;
    }
    cout << "Total Transaksi : " << jumlahTransaksi << "\n";
    cout << "Total Omset : Rp " << fixed << setprecision(0) << totalomset << "\n";

}
