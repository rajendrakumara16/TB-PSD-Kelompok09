// antarmuka.cpp - masukan tervalidasi dan menu konsol
//
// Semua masukan dibaca per baris (getline) lalu di-parse sendiri, sehingga masukan
// salah (huruf pada isian angka, baris kosong, dsb.) tidak pernah merusak keadaan
// cin dan program tidak berhenti mendadak. Fungsi baca* mengembalikan false bila
// pengguna membatalkan (baris kosong) atau masukan berakhir (EOF).
#include "sipus.h"
#include <iostream>
#include <iomanip>

// ===============================================================
// Masukan
// ===============================================================
bool bacaBaris(const string& prompt, string& hasil) {
    cout << prompt;
    if (!getline(cin, hasil)) return false;           // EOF
    if (!hasil.empty() && hasil[hasil.size() - 1] == '\r') hasil.erase(hasil.size() - 1);
    return true;
}

// Mengulang sampai bilangan bulat dalam [minv, maxv]; false hanya pada EOF.
bool bacaInt(const string& prompt, int minv, int maxv, int& hasil) {
    while (true) {
        string s;
        if (!bacaBaris(prompt, s)) return false;
        int nilai = 0;
        if (keInt(s, nilai) && nilai >= minv && nilai <= maxv) {
            hasil = nilai;
            return true;
        }
        cout << ">> Masukan tidak valid. Masukkan bilangan bulat " << minv << " s.d. "
             << maxv << ".\n";
    }
}

// Kode berformat awalan-nnn (huruf kecil diubah menjadi kapital). Kosong = batal.
static bool bacaKode(const string& prompt, const string& awalan, string& hasil) {
    while (true) {
        string s;
        if (!bacaBaris(prompt, s)) return false;
        s = keHurufBesar(pangkas(s));
        if (s.empty()) return false;
        if (formatKodeValid(s, awalan)) {
            hasil = s;
            return true;
        }
        cout << ">> Format salah. Gunakan " << awalan << "-xxx (xxx = 3 angka), contoh "
             << awalan << "-001.\n";
    }
}

// Teks tanpa karakter '|' dan tidak kosong. Kosong = batal.
static bool bacaTeks(const string& prompt, string& hasil) {
    while (true) {
        string s;
        if (!bacaBaris(prompt, s)) return false;
        s = pangkas(s);
        if (s.empty()) return false;
        if (teksValid(s)) {
            hasil = s;
            return true;
        }
        cout << ">> Teks tidak valid (maks. 100 karakter dan tanpa karakter '|').\n";
    }
}

static bool bacaTanggalInput(const string& prompt, Tanggal& hasil) {
    while (true) {
        string s;
        if (!bacaBaris(prompt, s)) return false;
        if (pangkas(s).empty()) return false;
        if (bacaTanggal(s, hasil)) return true;
        cout << ">> Tanggal tidak valid. Format: hari bulan tahun (mis. 3 11 2026), "
                "tahun " << TAHUN_MIN << "-" << TAHUN_MAKS << ".\n";
    }
}

static bool bacaYaTidak(const string& prompt, bool& ya) {
    while (true) {
        string s;
        if (!bacaBaris(prompt + " (y/t): ", s)) return false;
        s = keHurufKecil(pangkas(s));
        if (s == "y" || s == "ya") { ya = true; return true; }
        if (s == "t" || s == "tidak" || s == "n") { ya = false; return true; }
        cout << ">> Jawab dengan y atau t.\n";
    }
}

static void tampilDaftarKategori() {
    cout << "Kategori:";
    for (int i = 0; i < JML_KATEGORI; i++) cout << "  " << i << "=" << NAMA_KATEGORI[i];
    cout << '\n';
}

static void infoPembesaran(int kapasitasLama, int kapasitasBaru) {
    if (kapasitasBaru != kapasitasLama)
        cout << "   (array membesar: kapasitas " << kapasitasLama << " -> " << kapasitasBaru << ")\n";
}

// ===============================================================
// 1. Kelola Buku (F1)
// ===============================================================
static bool bacaDataBuku(Buku& b) {
    if (!bacaTeks("Judul               : ", b.judul)) return false;
    if (!bacaTeks("Penulis             : ", b.penulis)) return false;
    tampilDaftarKategori();
    if (!bacaInt("Kategori (0-4)       : ", 0, JML_KATEGORI - 1, b.kategori)) return false;
    if (!bacaInt("Tahun terbit         : ", TAHUN_BUKU_MIN, TAHUN_BUKU_MAKS, b.tahun)) return false;
    if (!bacaInt("Stok (eksemplar)     : ", 0, STOK_MAKS, b.stok)) return false;
    return true;
}

static void tambahBukuUI(DaftarBuku& d) {
    cout << "\n-- Tambah Buku (baris kosong = batal) --\n";
    Buku b = {};
    if (!bacaKode("Kode buku (BK-xxx)  : ", "BK", b.kode)) return;
    if (cariIndeksKode(d, b.kode) >= 0) {
        cout << ">> Gagal: kode " << b.kode << " sudah dipakai.\n";
        return;
    }
    if (!bacaDataBuku(b)) return;
    int kapLama = d.kapasitas;
    if (tambahBuku(d, b)) {
        cout << ">> Buku " << b.kode << " berhasil ditambahkan.\n";
        infoPembesaran(kapLama, d.kapasitas);
    } else {
        cout << ">> Gagal menambahkan buku (data tidak valid).\n";
    }
}

static void ubahBukuUI(DaftarBuku& d) {
    cout << "\n-- Ubah Buku (baris kosong = batal) --\n";
    string kode;
    if (!bacaKode("Kode buku (BK-xxx)  : ", "BK", kode)) return;
    int idx = cariIndeksKode(d, kode);
    if (idx < 0) {
        cout << ">> Buku " << kode << " tidak ditemukan.\n";
        return;
    }
    cout << "Data saat ini: " << d.data[idx].judul << " / " << d.data[idx].penulis << '\n';
    cout << "Masukkan data baru:\n";
    Buku baru = {};
    if (!bacaDataBuku(baru)) return;
    if (ubahBuku(d, kode, baru)) cout << ">> Data buku " << kode << " berhasil diubah.\n";
    else cout << ">> Gagal mengubah buku (data tidak valid).\n";
}

static void hapusBukuUI(DaftarBuku& d) {
    cout << "\n-- Hapus Buku (baris kosong = batal) --\n";
    string kode;
    if (!bacaKode("Kode buku (BK-xxx)  : ", "BK", kode)) return;
    int idx = cariIndeksKode(d, kode);
    if (idx < 0) {
        cout << ">> Buku " << kode << " tidak ditemukan.\n";
        return;
    }
    if (d.data[idx].dipinjam > 0) {
        cout << ">> Ditolak: buku " << kode << " masih dipinjam (" << d.data[idx].dipinjam
             << " eksemplar), tidak boleh dihapus.\n";
        return;
    }
    bool ya = false;
    if (!bacaYaTidak("Hapus \"" + d.data[idx].judul + "\"?", ya) || !ya) {
        cout << ">> Dibatalkan.\n";
        return;
    }
    if (hapusBuku(d, kode)) cout << ">> Buku " << kode << " dihapus.\n";
    else cout << ">> Gagal menghapus buku.\n";
}

void menuBuku(DaftarBuku& buku) {
    int p = -1;
    do {
        cout << "\n== Kelola Buku ==\n1. Tambah  2. Ubah  3. Hapus  4. Tampilkan  0. Kembali\n";
        if (!bacaInt("Pilihan: ", 0, 4, p)) return;
        switch (p) {
            case 1: tambahBukuUI(buku); break;
            case 2: ubahBukuUI(buku); break;
            case 3: hapusBukuUI(buku); break;
            case 4: tampilBuku(buku); break;
            default: break;
        }
    } while (p != 0);
}

// ===============================================================
// 2. Kelola Anggota (F2)
// ===============================================================
static void tambahAnggotaUI(DaftarAnggota& d) {
    cout << "\n-- Tambah Anggota (baris kosong = batal) --\n";
    Anggota a = {};
    if (!bacaKode("ID anggota (AG-xxx) : ", "AG", a.id)) return;
    if (cariIndeksAnggota(d, a.id) >= 0) {
        cout << ">> Gagal: ID " << a.id << " sudah dipakai.\n";
        return;
    }
    if (!bacaTeks("Nama                : ", a.nama)) return;
    if (!bacaTeks("Program studi       : ", a.prodi)) return;
    a.sedangPinjam = 0;
    int kapLama = d.kapasitas;
    if (tambahAnggota(d, a)) {
        cout << ">> Anggota " << a.id << " berhasil ditambahkan.\n";
        infoPembesaran(kapLama, d.kapasitas);
    } else {
        cout << ">> Gagal menambahkan anggota (data tidak valid).\n";
    }
}

static void ubahAnggotaUI(DaftarAnggota& d) {
    cout << "\n-- Ubah Anggota (baris kosong = batal) --\n";
    string id, nama, prodi;
    if (!bacaKode("ID anggota (AG-xxx) : ", "AG", id)) return;
    int idx = cariIndeksAnggota(d, id);
    if (idx < 0) {
        cout << ">> Anggota " << id << " tidak ditemukan.\n";
        return;
    }
    cout << "Data saat ini: " << d.data[idx].nama << " / " << d.data[idx].prodi << '\n';
    if (!bacaTeks("Nama baru            : ", nama)) return;
    if (!bacaTeks("Program studi baru   : ", prodi)) return;
    if (ubahAnggota(d, id, nama, prodi)) cout << ">> Data anggota " << id << " berhasil diubah.\n";
    else cout << ">> Gagal mengubah anggota.\n";
}

void menuAnggota(DaftarAnggota& anggota) {
    int p = -1;
    do {
        cout << "\n== Kelola Anggota ==\n1. Tambah  2. Ubah  3. Tampilkan  0. Kembali\n";
        if (!bacaInt("Pilihan: ", 0, 3, p)) return;
        switch (p) {
            case 1: tambahAnggotaUI(anggota); break;
            case 2: ubahAnggotaUI(anggota); break;
            case 3: tampilAnggota(anggota); break;
            default: break;
        }
    } while (p != 0);
}

// ===============================================================
// 3. Daftar & Urutkan Buku (F1 tampil, F6 urut, fitur tambahan merge sort)
// ===============================================================
void menuDaftarBuku(DaftarBuku& buku) {
    tampilBuku(buku);
    if (buku.n < 2) return;
    cout << "\nUrutkan daftar?  0. Tidak  1. Kode  2. Judul  3. Jumlah dipinjam (terbanyak)\n";
    int p = 0;
    if (!bacaInt("Pilihan: ", 0, 3, p) || p == 0) return;
    KriteriaUrut k = (p == 1) ? URUT_KODE : (p == 2) ? URUT_JUDUL : URUT_DIPINJAM;

    DaftarBuku salinan = salinDaftar(buku);              // uji algoritma sederhana pada salinan
    long cmpSeleksi = urutkanSederhana(salinan, k);
    bebaskan(salinan);
    long cmpMerge = urutkanMerge(buku, k);               // daftar asli diurutkan dengan merge sort
    tampilBuku(buku);
    cout << "Jumlah perbandingan -> selection sort: " << cmpSeleksi
         << " | merge sort rekursif: " << cmpMerge << '\n';
}

// ===============================================================
// 4. Pinjam Buku (F3)
// ===============================================================
void menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    cout << "\n-- Pinjam Buku (baris kosong = batal) --\n";
    string idAg, kodeBk;
    Tanggal tgl = {0, 0, 0};
    if (!bacaKode("ID anggota (AG-xxx) : ", "AG", idAg)) return;
    if (!bacaKode("Kode buku (BK-xxx)  : ", "BK", kodeBk)) return;
    if (!bacaTanggalInput("Tanggal (h b t)      : ", tgl)) return;

    string pesan;
    if (pinjamBuku(t, b, a, idAg, kodeBk, tgl, &pesan)) {
        cout << ">> " << pesan << '\n';
        cout << ">> Batas kembali: " << formatTanggal(tambahHari(tgl, LAMA_PINJAM))
             << " (" << LAMA_PINJAM << " hari)\n";
    } else {
        cout << ">> " << pesan << '\n';
    }
}

// ===============================================================
// 5. Kembalikan Buku (F4)
// ===============================================================
void menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    cout << "\n-- Kembalikan Buku --\n";
    if (tampilTransaksiAktif(t) == 0) return;
    int nomor = 0;
    cout << "(isi 0 untuk batal)\n";
    if (!bacaInt("Nomor transaksi      : ", 0, 999999, nomor) || nomor == 0) return;
    Tanggal tgl = {0, 0, 0};
    if (!bacaTanggalInput("Tanggal kembali (h b t): ", tgl)) return;

    string pesan;
    if (kembalikanBuku(t, b, a, nomor, tgl, &pesan)) cout << ">> " << pesan << '\n';
    else cout << ">> Gagal: " << pesan << '\n';
}

// ===============================================================
// 6. Cari Buku (F5)
// ===============================================================
void menuCari(DaftarBuku& buku) {
    cout << "\n== Cari Buku ==\n1. Berdasarkan potongan judul  2. Berdasarkan kode  0. Kembali\n";
    int p = 0;
    if (!bacaInt("Pilihan: ", 0, 2, p) || p == 0) return;
    if (p == 1) {
        string kata;
        if (!bacaTeks("Kata kunci judul (tidak peka huruf besar/kecil): ", kata)) return;
        cariJudul(buku, kata);
    } else {
        string kode;
        if (!bacaKode("Kode buku (BK-xxx)  : ", "BK", kode)) return;
        Buku* hasil = cariKode(buku, kode);                // binary search rekursif
        if (hasil == nullptr) {
            cout << ">> Buku " << kode << " tidak ditemukan.\n";
        } else {
            cout << ">> Ditemukan pada indeks " << (hasil - buku.data)
                 << " (binary search rekursif).\n";
            tampilSatuBuku(*hasil);
        }
    }
}

// ===============================================================
// 7. Laporan Bulanan (F7)
// ===============================================================
void menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b) {
    cout << "\n-- Laporan Rekap Peminjaman --\n";
    int tahun = 0;
    if (!bacaInt("Tahun laporan (0 = semua tahun): ", 0, TAHUN_MAKS, tahun)) return;
    if (tahun != 0 && tahun < TAHUN_MIN) {
        cout << ">> Tahun tidak valid.\n";
        return;
    }
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap, tahun);
    cout << "\nREKAP PEMINJAMAN ";
    if (tahun == 0) cout << "(SEMUA TAHUN)\n";
    else cout << tahun << '\n';
    tampilRekap(rekap, NAMA_KATEGORI);
}

// ===============================================================
// 8. Denda & Riwayat Anggota (F8)
// ===============================================================
void menuDenda(const DaftarTransaksi& t, const DaftarAnggota& a) {
    cout << "\n== Denda & Riwayat ==\n1. Total denda seluruh transaksi  "
            "2. Riwayat transaksi anggota  0. Kembali\n";
    int p = 0;
    if (!bacaInt("Pilihan: ", 0, 2, p) || p == 0) return;
    if (p == 1) {
        cout << ">> Total denda seluruh transaksi: "
             << formatRupiah(totalDendaRekursif(t.data, t.n)) << " (dari " << t.n
             << " transaksi)\n";
        return;
    }
    string id;
    if (!bacaKode("ID anggota (AG-xxx) : ", "AG", id)) return;
    int idx = cariIndeksAnggota(a, id);
    if (idx < 0) {
        cout << ">> Anggota " << id << " tidak ditemukan.\n";
        return;
    }
    int jumlah = hitungTransaksiAnggota(t.data, t.n, id);
    cout << "\nRiwayat " << id << " - " << a.data[idx].nama << " (" << jumlah << " transaksi)\n";
    if (jumlah == 0) {
        cout << ">> Belum ada transaksi.\n";
        return;
    }
    cout << right << setw(5) << "No" << "  " << left << setw(8) << "Anggota" << setw(8) << "Buku"
         << setw(12) << "Pinjam" << setw(12) << "Batas" << setw(12) << "Kembali"
         << setw(10) << "Status" << right << setw(10) << "Denda" << left << '\n';
    cout << string(79, '-') << '\n';
    riwayatAnggotaRekursif(t.data, t.n, id);
    cout << string(79, '-') << '\n';
    cout << ">> Total denda anggota ini: "
         << formatRupiah(dendaAnggotaRekursif(t.data, t.n, id)) << '\n';
}

// ===============================================================
// 9. Penyimpanan Data (fitur tambahan)
// ===============================================================
void menuData(const string& berkas, DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t) {
    cout << "\n== Penyimpanan Data (" << berkas << ") ==\n"
            "1. Simpan  2. Muat ulang  3. Isi data contoh  0. Kembali\n";
    int p = 0;
    if (!bacaInt("Pilihan: ", 0, 3, p) || p == 0) return;
    if (p == 1) {
        if (simpanData(berkas, b, a, t)) cout << ">> Data tersimpan.\n";
        else cout << ">> Gagal menulis berkas.\n";
    } else if (p == 2) {
        string pesan;
        HasilMuat hm = muatData(berkas, b, a, t, &pesan);
        if (hm == MUAT_OK) cout << ">> Data dimuat: " << b.n << " buku, " << a.n
                                << " anggota, " << t.n << " transaksi.\n";
        else cout << ">> " << pesan << " Data yang sedang dipakai tidak diubah.\n";
    } else {
        if (isiDataContoh(b, a, t))
            cout << ">> Data contoh dimuat: " << b.n << " buku, " << a.n << " anggota, "
                 << t.n << " transaksi.\n";
        else
            cout << ">> Data contoh hanya dapat dimuat saat semua daftar masih kosong.\n";
    }
}
