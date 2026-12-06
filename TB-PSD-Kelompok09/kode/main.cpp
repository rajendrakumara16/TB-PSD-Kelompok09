// main.cpp - program utama SiPus: Sistem Peminjaman Perpustakaan Mini
#include <iostream>
#include "sipus.h"
using namespace std;

int main(int argc, char* argv[]) {
    // Berkas data dapat diganti lewat argumen:  ./sipus  data_lain.txt
    string berkas = (argc > 1) ? argv[1] : "sipus_data.txt";

    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, KAPASITAS_AWAL);        // Kapasitas awal kecil agar
    inisialisasi(anggota, KAPASITAS_AWAL);     // fitur pembesaran teruji
    inisialisasi(transaksi, KAPASITAS_AWAL);

    bool bolehSimpanOtomatis = true;
    string pesan;
    HasilMuat hm = muatData(berkas, buku, anggota, transaksi, &pesan);
    if (hm == MUAT_OK) {
        cout << ">> Data dimuat dari " << berkas << ": " << buku.n << " buku, "
             << anggota.n << " anggota, " << transaksi.n << " transaksi.\n";
    } else if (hm == MUAT_RUSAK) {
        cout << ">> PERINGATAN: " << pesan << "\n>> Program dimulai dengan data kosong; "
                "berkas lama tidak akan ditimpa otomatis.\n";
        bolehSimpanOtomatis = false;
    } else {
        cout << ">> Belum ada berkas data; memulai dengan data kosong "
                "(menu 9 -> 3 untuk data contoh).\n";
    }

    int pilihan = 0;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Kelola Buku             5. Kembalikan Buku\n"
             << "2. Kelola Anggota          6. Cari Buku\n"
             << "3. Daftar & Urutkan Buku   7. Laporan Bulanan\n"
             << "4. Pinjam Buku             8. Denda & Riwayat Anggota\n"
             << "9. Penyimpanan Data        0. Keluar\n";
        if (!bacaInt("Pilihan: ", 0, 9, pilihan)) break;     // EOF -> keluar

        switch (pilihan) {
            case 1: menuBuku(buku); break;
            case 2: menuAnggota(anggota); break;
            case 3: menuDaftarBuku(buku); break;
            case 4: menuPinjam(transaksi, buku, anggota); break;
            case 5: menuKembali(transaksi, buku, anggota); break;
            case 6: menuCari(buku); break;
            case 7: menuLaporan(transaksi, buku); break;
            case 8: menuDenda(transaksi, anggota); break;
            case 9: menuData(berkas, buku, anggota, transaksi); break;
            default: break;
        }
    } while (pilihan != 0);

    if (bolehSimpanOtomatis) {
        if (simpanData(berkas, buku, anggota, transaksi))
            cout << ">> Data disimpan ke " << berkas << ".\n";
        else
            cout << ">> PERINGATAN: data gagal disimpan.\n";
    }

    bebaskan(buku);                // Wajib: tidak boleh ada kebocoran
    bebaskan(anggota);
    bebaskan(transaksi);
    cout << "Terima kasih.\n";
    return 0;
}
