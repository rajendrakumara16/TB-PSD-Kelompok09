// laporan.cpp - rekap peminjaman kategori x bulan: F7 (Mahasiswa B)
#include "sipus.h"
#include <iostream>
#include <iomanip>

// Mengisi rekap[kategori][bulan] dengan jumlah peminjaman (berdasarkan tanggal pinjam).
// tahun = 0 berarti semua tahun.
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun) {
    for (int i = 0; i < JML_KATEGORI; i++)
        for (int j = 0; j < JML_BULAN; j++)
            rekap[i][j] = 0;

    for (int i = 0; i < t.n; i++) {
        const Transaksi& tr = t.data[i];
        if (tahun != 0 && tr.tglPinjam.tahun != tahun) continue;
        int idx = cariIndeksKode(b, tr.kodeBuku);
        if (idx < 0) continue;                   // buku sudah dihapus dari katalog
        int kat = b.data[idx].kategori;
        int bln = tr.tglPinjam.bulan - 1;
        if (kat < 0 || kat >= JML_KATEGORI || bln < 0 || bln >= JML_BULAN) continue;
        rekap[kat][bln]++;
    }
}

int totalBaris(const int rekap[][JML_BULAN], int baris) {
    int jumlah = 0;
    for (int j = 0; j < JML_BULAN; j++) jumlah += rekap[baris][j];
    return jumlah;
}

int totalKolom(const int rekap[][JML_BULAN], int kolom) {
    int jumlah = 0;
    for (int i = 0; i < JML_KATEGORI; i++) jumlah += rekap[i][kolom];
    return jumlah;
}

// Indeks kategori dengan total baris terbesar (yang pertama bila seri); -1 bila kosong
int kategoriTerpopuler(const int rekap[][JML_BULAN]) {
    int terbaik = -1, nilaiTerbaik = 0;
    for (int i = 0; i < JML_KATEGORI; i++) {
        int tot = totalBaris(rekap, i);
        if (tot > nilaiTerbaik) {
            nilaiTerbaik = tot;
            terbaik = i;
        }
    }
    return terbaik;
}

void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]) {
    const int lebarNama = 14, lebarSel = 5, lebarTotal = 7;
    cout << "\n" << left << setw(lebarNama) << "Kategori";
    for (int j = 0; j < JML_BULAN; j++) cout << right << setw(lebarSel) << NAMA_BULAN[j];
    cout << right << setw(lebarTotal) << "Total" << '\n';
    cout << string(lebarNama + JML_BULAN * lebarSel + lebarTotal, '-') << '\n';

    int totalSemua = 0;
    for (int i = 0; i < JML_KATEGORI; i++) {            // perulangan bersarang
        cout << left << setw(lebarNama) << namaKategori[i];
        for (int j = 0; j < JML_BULAN; j++) cout << right << setw(lebarSel) << rekap[i][j];
        int tot = totalBaris(rekap, i);
        totalSemua += tot;
        cout << right << setw(lebarTotal) << tot << '\n';
    }
    cout << string(lebarNama + JML_BULAN * lebarSel + lebarTotal, '-') << '\n';
    cout << left << setw(lebarNama) << "Total";
    for (int j = 0; j < JML_BULAN; j++) cout << right << setw(lebarSel) << totalKolom(rekap, j);
    cout << right << setw(lebarTotal) << totalSemua << left << '\n';

    cout << "\n>> Kategori terpopuler: ";
    int terbaik = kategoriTerpopuler(rekap);
    if (terbaik < 0) {
        cout << "- (belum ada peminjaman)\n";
    } else {
        int nilai = totalBaris(rekap, terbaik);
        bool pertama = true;
        for (int i = 0; i < JML_KATEGORI; i++) {         // tampilkan semua yang seri
            if (totalBaris(rekap, i) == nilai) {
                cout << (pertama ? "" : ", ") << namaKategori[i];
                pertama = false;
            }
        }
        cout << " (" << nilai << " peminjaman)\n";
    }
}
