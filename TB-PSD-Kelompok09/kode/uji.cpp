// uji.cpp - pengujian otomatis SiPus (pola cek() seperti Sub-bab 9.9 buku ajar)
// Mencakup F1-F8, kasus batas, dan fitur tambahan (berkas + merge sort).
// Pengujian silang: tiap blok ditulis agar dapat dipahami oleh kedua anggota.
#include <iostream>
#include <cstdio>
#include <fstream>
#include <sstream>
#include "sipus.h"
using namespace std;

int lulus = 0, gagal = 0;

void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

// ---------- pembantu ----------
Buku mk(const char* kode, const char* judul, int kat, int stok, int total = 0) {
    Buku b = {kode, judul, "Penulis", kat, 2024, stok, total, 0};
    return b;
}

Anggota mkAg(const char* id, const char* nama) {
    Anggota a = {id, nama, "Informatika", 0};
    return a;
}

Tanggal tg(int h, int b, int t) {
    Tanggal x = {h, b, t};
    return x;
}

// ===============================================================
// F1: kelola buku (array dinamis)
// ===============================================================
void ujiF1() {
    cout << "\n--- F1: kelola buku ---\n";
    DaftarBuku d;
    inisialisasi(d, 2);
    cek(d.n == 0 && d.kapasitas == 2 && d.data != nullptr, "F1 inisialisasi kapasitas awal 2");

    tambahBuku(d, mk("BK-002", "Struktur Data", 0, 3));
    tambahBuku(d, mk("BK-001", "Algoritma", 0, 1));
    tambahBuku(d, mk("BK-003", "Basis Data", 1, 2));       // memicu pembesaran
    cek(d.n == 3 && d.kapasitas >= 3, "F1 array membesar saat penuh");
    cek(d.data[0].kode == "BK-002" && d.data[1].kode == "BK-001" && d.data[2].kode == "BK-003",
        "F1 isi tetap utuh setelah pembesaran");

    cek(!tambahBuku(d, mk("BK-001", "X", 0, 1)), "F1 kode ganda ditolak");
    cek(!tambahBuku(d, mk("BX-004", "X", 0, 1)) && !tambahBuku(d, mk("BK-4", "X", 0, 1)),
        "F1 format kode salah ditolak");
    cek(!tambahBuku(d, mk("BK-004", "X", JML_KATEGORI, 1)) && !tambahBuku(d, mk("BK-004", "X", -1, 1)),
        "F1 kategori di luar rentang ditolak");
    cek(!tambahBuku(d, mk("BK-004", "X", 0, -1)), "F1 stok negatif ditolak");
    cek(!tambahBuku(d, mk("BK-004", "", 0, 1)) && !tambahBuku(d, mk("BK-004", "A|B", 0, 1)),
        "F1 judul kosong / mengandung '|' ditolak");

    Buku baru = mk("BK-999", "Judul Baru", 2, 9);
    cek(ubahBuku(d, "BK-001", baru) && d.data[1].judul == "Judul Baru" &&
        d.data[1].kode == "BK-001" && d.data[1].stok == 9, "F1 ubah buku (kode tetap)");
    cek(!ubahBuku(d, "BK-777", baru), "F1 ubah buku yang tidak ada ditolak");

    cek(hapusBuku(d, "BK-002") && d.n == 2 && d.data[0].kode == "BK-001", "F1 hapus buku");
    cek(!hapusBuku(d, "BK-555"), "F1 hapus kode yang tidak ada ditolak");

    bebaskan(d);
    cek(d.data == nullptr && d.n == 0 && d.kapasitas == 0, "F1 memori dibebaskan");

    // Banyak elemen dari kapasitas 1: beberapa kali pembesaran, tidak ada data hilang
    DaftarBuku besar;
    inisialisasi(besar, 1);
    bool semua = true;
    for (int i = 1; i <= 50; i++) {
        string kode = "BK-0" + string(i < 10 ? "0" : "") + to_string(i);
        semua = semua && tambahBuku(besar, mk(kode.c_str(), "Judul", i % JML_KATEGORI, 1));
    }
    cek(semua && besar.n == 50 && besar.kapasitas >= 50 && besar.data[49].kode == "BK-050",
        "F1 50 buku dari kapasitas awal 1 (pembesaran berulang)");
    bebaskan(besar);
}

// ===============================================================
// F2: kelola anggota
// ===============================================================
void ujiF2() {
    cout << "\n--- F2: kelola anggota ---\n";
    DaftarAnggota a;
    inisialisasi(a, 2);
    cek(tambahAnggota(a, mkAg("AG-001", "Ani")) && a.n == 1, "F2 tambah anggota");
    cek(!tambahAnggota(a, mkAg("AG-001", "Lain")), "F2 ID ganda ditolak");
    cek(!tambahAnggota(a, mkAg("AX-002", "Salah")) && !tambahAnggota(a, mkAg("AG-12", "Salah")),
        "F2 format ID salah ditolak");
    tambahAnggota(a, mkAg("AG-002", "Budi"));
    tambahAnggota(a, mkAg("AG-003", "Citra"));
    cek(a.n == 3 && a.kapasitas >= 3 && a.data[2].id == "AG-003", "F2 array anggota membesar");
    cek(ubahAnggota(a, "AG-002", "Budi Baru", "Sistem Informasi") &&
        a.data[1].nama == "Budi Baru" && a.data[1].prodi == "Sistem Informasi", "F2 ubah anggota");
    cek(!ubahAnggota(a, "AG-099", "X", "Y") && !ubahAnggota(a, "AG-001", "", "Y"),
        "F2 ubah anggota tidak ada / data kosong ditolak");
    Anggota* p = cariAnggota(a, "AG-003");
    cek(p != nullptr && p->nama == "Citra" && cariAnggota(a, "AG-404") == nullptr,
        "F2 cariAnggota mengembalikan pointer / nullptr");
    bebaskan(a);
    cek(a.data == nullptr, "F2 memori anggota dibebaskan");
}

// ===============================================================
// F3 & F4: peminjaman, pengembalian, denda
// ===============================================================
void ujiF3F4() {
    cout << "\n--- F3: peminjaman ---\n";
    DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
    inisialisasi(b, 2); inisialisasi(a, 2); inisialisasi(t, 2);
    for (int i = 1; i <= 5; i++) {
        string kode = "BK-00" + to_string(i);
        tambahBuku(b, mk(kode.c_str(), "Buku", 0, 2));
    }
    tambahBuku(b, mk("BK-009", "Stok Nol", 1, 0));
    tambahAnggota(a, mkAg("AG-001", "Ani"));
    tambahAnggota(a, mkAg("AG-002", "Budi"));
    string pesan;

    cek(pinjamBuku(t, b, a, "AG-001", "BK-001", tg(3, 11, 2026), &pesan) && t.n == 1 &&
        t.data[0].nomor == 1 && !t.data[0].selesai, "F3 peminjaman berhasil tercatat");
    Buku* bk = cariKode(b, "BK-001");
    Anggota* ag = cariAnggota(a, "AG-001");
    cek(bk->stok == 1 && bk->totalDipinjam == 1 && ag->sedangPinjam == 1,
        "F3 stok turun, statistik & jumlah pinjaman anggota naik");

    pinjamBuku(t, b, a, "AG-001", "BK-002", tg(3, 11, 2026));
    pinjamBuku(t, b, a, "AG-001", "BK-003", tg(3, 11, 2026));
    cek(cariAnggota(a, "AG-001")->sedangPinjam == MAKS_PINJAM && t.n == 3 && t.kapasitas >= 3,
        "F3 anggota mencapai 3 buku; array transaksi membesar");
    cek(!pinjamBuku(t, b, a, "AG-001", "BK-004", tg(3, 11, 2026), &pesan) && t.n == 3 &&
        cariKode(b, "BK-004")->stok == 2, "F3 [batas] buku ke-4 ditolak, data tidak berubah");
    cek(!pinjamBuku(t, b, a, "AG-002", "BK-009", tg(3, 11, 2026), &pesan) && t.n == 3,
        "F3 [batas] buku stok 0 ditolak");
    cek(!pinjamBuku(t, b, a, "AG-777", "BK-004", tg(3, 11, 2026)) && t.n == 3,
        "F3 anggota tidak terdaftar ditolak");
    cek(!pinjamBuku(t, b, a, "AG-002", "BK-888", tg(3, 11, 2026)) && t.n == 3,
        "F3 buku tidak terdaftar ditolak");
    cek(!pinjamBuku(t, b, a, "AG-002", "BK-004", tg(31, 2, 2026)) &&
        !pinjamBuku(t, b, a, "AG-002", "BK-004", tg(1, 13, 2026)) && t.n == 3,
        "F3 tanggal tidak valid ditolak");
    cek(!hapusBuku(b, "BK-001"), "F3 buku yang sedang dipinjam tidak boleh dihapus");

    cout << "\n--- F4: pengembalian & denda ---\n";
    // Transaksi 1: pinjam 3/11/2026, batas 10/11/2026
    cek(kembalikanBuku(t, b, a, 1, tg(10, 11, 2026), &pesan) && t.data[0].denda == 0 &&
        t.data[0].selesai, "F4 [batas] kembali tepat hari ke-7 -> denda 0");
    cek(cariKode(b, "BK-001")->stok == 2 && cariAnggota(a, "AG-001")->sedangPinjam == 2 &&
        cariKode(b, "BK-001")->dipinjam == 0, "F4 stok & jumlah pinjaman pulih setelah kembali");
    cek(hapusBuku(b, "BK-001"), "F4 buku yang sudah kembali boleh dihapus");

    // Transaksi 2: terlambat 3 hari (hari ke-10)
    cek(kembalikanBuku(t, b, a, 2, tg(13, 11, 2026), &pesan) && t.data[1].denda == 3 * DENDA_HARIAN &&
        t.data[1].tglKembali.hari == 13, "F4 terlambat 3 hari -> denda Rp3.000");
    cek(!kembalikanBuku(t, b, a, 2, tg(14, 11, 2026)), "F4 pengembalian ganda ditolak");
    cek(!kembalikanBuku(t, b, a, 99, tg(14, 11, 2026)), "F4 nomor transaksi tidak ada ditolak");
    cek(!kembalikanBuku(t, b, a, 3, tg(2, 11, 2026)) && !t.data[2].selesai,
        "F4 tanggal kembali sebelum tanggal pinjam ditolak");

    int telat = -1;
    int denda = hitungDenda(tg(25, 12, 2026), tg(5, 1, 2027), telat);   // 11 hari -> telat 4
    cek(denda == 4000 && telat == 4, "F4 hitungDenda lintas tahun + parameter keluaran");
    denda = hitungDenda(tg(1, 1, 2026), tg(5, 1, 2026), telat);
    cek(denda == 0 && telat == 0, "F4 hitungDenda tanpa keterlambatan");

    cout << "\n--- Tanggal ---\n";
    cek(selisihHari(tg(28, 2, 2024), tg(1, 3, 2024)) == 2 &&
        selisihHari(tg(28, 2, 2025), tg(1, 3, 2025)) == 1, "Tanggal tahun kabisat (2024) vs biasa (2025)");
    cek(selisihHari(tg(31, 12, 2025), tg(1, 1, 2026)) == 1 && selisihHari(tg(5, 3, 2026), tg(5, 3, 2026)) == 0,
        "Tanggal selisih lintas tahun & hari yang sama");
    Tanggal x = tambahHari(tg(3, 11, 2026), 7);
    Tanggal y = tambahHari(tg(25, 12, 2026), 7);
    Tanggal z = tambahHari(tg(25, 2, 2024), 5);
    cek(x.hari == 10 && x.bulan == 11 && y.hari == 1 && y.bulan == 1 && y.tahun == 2027 &&
        z.hari == 1 && z.bulan == 3 && z.tahun == 2024, "Tanggal tambahHari (batas 7 hari, tahun & bulan baru)");
    cek(tanggalValid(tg(29, 2, 2024)) && !tanggalValid(tg(29, 2, 2025)) && !tanggalValid(tg(0, 1, 2026)),
        "Tanggal validasi (29 Feb hanya di tahun kabisat)");
    Tanggal r;
    cek(bacaTanggal("3 11 2026", r) && r.hari == 3 && bacaTanggal("3/11/2026", r) && r.tahun == 2026 &&
        !bacaTanggal("3 11", r) && !bacaTanggal("abc", r) && !bacaTanggal("3 11 2026 7", r),
        "Tanggal bacaTanggal menerima 2 format & menolak masukan salah");
    cek(formatTanggal(tg(3, 1, 2026)) == "03/01/2026" && formatRupiah(1234567) == "Rp1.234.567" &&
        formatRupiah(0) == "Rp0", "Format tanggal & rupiah");

    bebaskan(b); bebaskan(a); bebaskan(t);
}

// ===============================================================
// F5: pencarian
// ===============================================================
void ujiF5() {
    cout << "\n--- F5: pencarian ---\n";
    DaftarBuku d;
    inisialisasi(d, 2);
    tambahBuku(d, mk("BK-005", "Struktur Data", 0, 3));
    tambahBuku(d, mk("BK-002", "Basis DATA Lanjut", 1, 1));
    tambahBuku(d, mk("BK-009", "Jaringan Komputer", 2, 2));
    tambahBuku(d, mk("BK-001", "Algoritma", 0, 4));

    Buku* p = cariKode(d, "BK-009");               // d belum terurut -> diurutkan otomatis
    cek(p != nullptr && p->judul == "Jaringan Komputer" && terurutKode(d),
        "F5 cariKode pada daftar tak terurut (diurutkan lalu binary search)");
    p->stok = 77;                                  // ubah lewat pointer
    cek(cariKode(d, "BK-009")->stok == 77, "F5 pointer hasil cariKode dapat mengubah record");
    cek(cariKode(d, "BK-404") == nullptr, "F5 [batas] kode tidak ada -> nullptr");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-001") == 0 &&
        binarySearchKode(d.data, 0, d.n - 1, "BK-009") == d.n - 1,
        "F5 binary search rekursif: elemen pertama & terakhir");
    cek(binarySearchKode(d.data, 0, d.n - 1, "BK-003") == -1 &&
        binarySearchKode(d.data, 0, -1, "BK-001") == -1, "F5 binary search: tidak ada / array kosong -> -1");

    cek(hitungCocokJudul(d, "data") == 2 && hitungCocokJudul(d, "DATA") == 2 &&
        hitungCocokJudul(d, "  dAtA ") == 2, "F5 cari judul tidak peka huruf besar/kecil");
    cek(hitungCocokJudul(d, "komp") == 1 && hitungCocokJudul(d, "xyz") == 0 &&
        hitungCocokJudul(d, "") == 0, "F5 cari judul: sebagian kata / tidak ada / kosong");
    cek(cocokJudul("Pemrograman C++", "c++") && !cocokJudul("Pemrograman", "java"),
        "F5 cocokJudul");
    bebaskan(d);

    DaftarBuku kosong;
    inisialisasi(kosong, 1);
    cek(cariKode(kosong, "BK-001") == nullptr && hitungCocokJudul(kosong, "a") == 0,
        "F5 pencarian pada daftar kosong");
    bebaskan(kosong);
}

// ===============================================================
// F6: pengurutan (+ merge sort rekursif)
// ===============================================================
bool urutBerdasarkan(const DaftarBuku& d, KriteriaUrut k) {
    for (int i = 1; i < d.n; i++) {
        const Buku& a = d.data[i - 1];
        const Buku& b = d.data[i];
        if (k == URUT_KODE && a.kode > b.kode) return false;
        if (k == URUT_JUDUL && keHurufKecil(a.judul) > keHurufKecil(b.judul)) return false;
        if (k == URUT_DIPINJAM && a.totalDipinjam < b.totalDipinjam) return false;
    }
    return true;
}

bool sama(const DaftarBuku& a, const DaftarBuku& b) {
    if (a.n != b.n) return false;
    for (int i = 0; i < a.n; i++)
        if (a.data[i].kode != b.data[i].kode) return false;
    return true;
}

void ujiF6() {
    cout << "\n--- F6: pengurutan ---\n";
    DaftarBuku d;
    inisialisasi(d, 4);
    tambahBuku(d, mk("BK-003", "delta", 0, 1, 5));
    tambahBuku(d, mk("BK-001", "Charlie", 0, 1, 9));
    tambahBuku(d, mk("BK-004", "alpha", 0, 1, 5));
    tambahBuku(d, mk("BK-002", "Bravo", 0, 1, 0));

    urutkanKode(d);
    cek(d.data[0].kode == "BK-001" && d.data[3].kode == "BK-004" && urutBerdasarkan(d, URUT_KODE),
        "F6 urutkan berdasarkan kode");
    urutkanJudul(d);
    cek(d.data[0].judul == "alpha" && d.data[1].judul == "Bravo" && d.data[3].judul == "delta" &&
        urutBerdasarkan(d, URUT_JUDUL), "F6 urutkan judul (tidak peka huruf besar/kecil)");
    urutkanDipinjam(d);
    cek(d.data[0].kode == "BK-001" && d.data[3].kode == "BK-002" && urutBerdasarkan(d, URUT_DIPINJAM),
        "F6 urutkan jumlah dipinjam (terbanyak dulu)");
    cek(d.data[1].kode == "BK-003" && d.data[2].kode == "BK-004",
        "F6 jumlah dipinjam sama -> diurutkan menurut kode");
    cek(d.data[0].judul == "Charlie" && d.data[0].totalDipinjam == 9,
        "F6 record ditukar utuh (judul ikut berpindah)");

    // Daftar kosong dan satu elemen tidak boleh bermasalah
    DaftarBuku kosong, satu;
    inisialisasi(kosong, 1); inisialisasi(satu, 1);
    tambahBuku(satu, mk("BK-001", "Satu", 0, 1));
    urutkanKode(kosong); urutkanJudul(satu);
    cek(urutkanMerge(kosong, URUT_KODE) == 0 && urutkanMerge(satu, URUT_KODE) == 0 && satu.n == 1,
        "F6 [batas] daftar kosong / satu elemen");
    bebaskan(kosong); bebaskan(satu);
    bebaskan(d);

    // Merge sort vs seleksi pada 40 buku dengan urutan acak (deterministik)
    DaftarBuku e;
    inisialisasi(e, 4);
    int n = 40;
    for (int i = 0; i < n; i++) {
        int nilai = (i * 37 + 11) % 101;                      // 40 nilai unik, urutan teracak (37 koprima dengan 101)
        string kode = "BK-" + string(nilai < 10 ? "00" : nilai < 100 ? "0" : "") + to_string(nilai);
        tambahBuku(e, mk(kode.c_str(), ("Judul " + to_string((nilai * 7) % 13)).c_str(), 0, 1, nilai % 6));
    }
    DaftarBuku f = salinDaftar(e);
    DaftarBuku g = salinDaftar(e);
    long cmpSeleksi = urutkanSederhana(f, URUT_JUDUL);
    long cmpMerge = urutkanMerge(g, URUT_JUDUL);
    cek(e.n == 40 && sama(f, g) && urutBerdasarkan(g, URUT_JUDUL), "F6 merge sort & selection sort menghasilkan urutan sama (40 buku)");
    cek(cmpSeleksi == static_cast<long>(e.n) * (e.n - 1) / 2 && cmpMerge < cmpSeleksi,
        "F6 merge sort rekursif memakai lebih sedikit perbandingan");
    cout << "      (n=" << e.n << ": seleksi " << cmpSeleksi << " perbandingan, merge " << cmpMerge << ")\n";
    bebaskan(e); bebaskan(f); bebaskan(g);
}

// ===============================================================
// F7: rekap array 2D
// ===============================================================
void ujiF7() {
    cout << "\n--- F7: rekap kategori x bulan ---\n";
    DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
    inisialisasi(b, 2); inisialisasi(a, 2); inisialisasi(t, 2);
    tambahBuku(b, mk("BK-001", "Prog", 0, 9));
    tambahBuku(b, mk("BK-002", "DB", 1, 9));
    tambahBuku(b, mk("BK-003", "Umum", 4, 9));
    tambahAnggota(a, mkAg("AG-001", "Ani"));
    tambahAnggota(a, mkAg("AG-002", "Budi"));
    tambahAnggota(a, mkAg("AG-003", "Citra"));

    pinjamBuku(t, b, a, "AG-001", "BK-001", tg(5, 1, 2026));    // Prog, Jan
    pinjamBuku(t, b, a, "AG-002", "BK-001", tg(9, 1, 2026));    // Prog, Jan
    pinjamBuku(t, b, a, "AG-003", "BK-001", tg(2, 3, 2026));    // Prog, Mar
    pinjamBuku(t, b, a, "AG-001", "BK-002", tg(7, 3, 2026));    // DB, Mar
    pinjamBuku(t, b, a, "AG-002", "BK-003", tg(1, 12, 2026));   // Umum, Des
    pinjamBuku(t, b, a, "AG-003", "BK-002", tg(1, 1, 2025));    // DB, Jan 2025

    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(t, b, rekap, 2026);
    cek(rekap[0][0] == 2 && rekap[0][2] == 1 && rekap[1][2] == 1 && rekap[4][11] == 1 && rekap[1][0] == 0,
        "F7 sel rekap benar (filter tahun 2026)");
    cek(totalBaris(rekap, 0) == 3 && totalBaris(rekap, 1) == 1 && totalBaris(rekap, 2) == 0,
        "F7 total baris");
    cek(totalKolom(rekap, 0) == 2 && totalKolom(rekap, 2) == 2 && totalKolom(rekap, 5) == 0,
        "F7 total kolom");
    cek(kategoriTerpopuler(rekap) == 0, "F7 kategori terpopuler = Pemrograman");

    isiRekap(t, b, rekap);                                       // semua tahun
    cek(rekap[1][0] == 1 && totalBaris(rekap, 1) == 2, "F7 tanpa filter tahun mencakup semua tahun");

    int kosong[JML_KATEGORI][JML_BULAN];
    DaftarTransaksi tk;
    inisialisasi(tk, 1);
    isiRekap(tk, b, kosong, 0);
    cek(kategoriTerpopuler(kosong) == -1 && totalBaris(kosong, 0) == 0,
        "F7 [batas] tanpa transaksi -> semua nol, tidak ada kategori terpopuler");
    bebaskan(tk);
    bebaskan(b); bebaskan(a); bebaskan(t);
}

// ===============================================================
// F8: fungsi rekursif pada array of struct
// ===============================================================
void ujiF8() {
    cout << "\n--- F8: denda & riwayat rekursif ---\n";
    DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
    inisialisasi(b, 2); inisialisasi(a, 2); inisialisasi(t, 2);
    tambahBuku(b, mk("BK-001", "Buku", 0, 9));
    tambahAnggota(a, mkAg("AG-001", "Ani"));
    tambahAnggota(a, mkAg("AG-002", "Budi"));

    cek(totalDendaRekursif(t.data, t.n) == 0, "F8 [batas] n = 0 -> total denda 0");

    pinjamBuku(t, b, a, "AG-001", "BK-001", tg(1, 1, 2026));   // no 1
    pinjamBuku(t, b, a, "AG-002", "BK-001", tg(1, 1, 2026));   // no 2
    pinjamBuku(t, b, a, "AG-001", "BK-001", tg(1, 2, 2026));   // no 3
    pinjamBuku(t, b, a, "AG-001", "BK-001", tg(1, 3, 2026));   // no 4 (tetap dipinjam)
    kembalikanBuku(t, b, a, 1, tg(10, 1, 2026));               // 9 hari -> telat 2 -> 2000
    kembalikanBuku(t, b, a, 2, tg(20, 1, 2026));               // 19 hari -> telat 12 -> 12000
    kembalikanBuku(t, b, a, 3, tg(5, 2, 2026));                // 4 hari -> 0

    cek(totalDendaRekursif(t.data, t.n) == 14000, "F8 total denda seluruh transaksi (rekursif) = Rp14.000");
    cek(dendaAnggotaRekursif(t.data, t.n, "AG-001") == 2000 &&
        dendaAnggotaRekursif(t.data, t.n, "AG-002") == 12000 &&
        dendaAnggotaRekursif(t.data, t.n, "AG-123") == 0, "F8 denda per anggota (rekursif)");
    cek(hitungTransaksiAnggota(t.data, t.n, "AG-001") == 3 &&
        hitungTransaksiAnggota(t.data, t.n, "AG-002") == 1 &&
        hitungTransaksiAnggota(t.data, t.n, "AG-123") == 0, "F8 jumlah riwayat transaksi anggota (rekursif)");
    cek(totalDendaRekursif(t.data, 1) == 2000, "F8 total denda sebagian array (n = 1)");

    // Riwayat dicetak rekursif; hasil dicek lewat penangkapan keluaran
    streambuf* asli = cout.rdbuf();
    ostringstream tangkap;
    cout.rdbuf(tangkap.rdbuf());
    riwayatAnggotaRekursif(t.data, t.n, "AG-001");
    cout.rdbuf(asli);
    string keluaran = tangkap.str();
    size_t p1 = keluaran.find("01/01/2026"), p2 = keluaran.find("01/02/2026"),
           p3 = keluaran.find("01/03/2026");
    cek(p1 != string::npos && p1 < p2 && p2 < p3 && keluaran.find("AG-002") == string::npos,
        "F8 riwayat anggota tercetak berurutan & hanya milik anggota tsb");

    bebaskan(b); bebaskan(a); bebaskan(t);
}

// ===============================================================
// Fitur tambahan: penyimpanan berkas
// ===============================================================
void ujiBerkas() {
    cout << "\n--- Fitur tambahan: penyimpanan berkas ---\n";
    const string nama = "uji_sementara.txt";
    DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
    inisialisasi(b, 2); inisialisasi(a, 2); inisialisasi(t, 2);
    cek(isiDataContoh(b, a, t) && b.n == 7 && a.n == 4 && t.n == 18, "Berkas: data contoh terisi");
    cek(!isiDataContoh(b, a, t), "Berkas: data contoh tidak menimpa data yang ada");
    cek(simpanData(nama, b, a, t), "Berkas: simpan data");

    DaftarBuku b2; DaftarAnggota a2; DaftarTransaksi t2;
    inisialisasi(b2, 4); inisialisasi(a2, 4); inisialisasi(t2, 4);
    string pesan;
    HasilMuat hm = muatData(nama, b2, a2, t2, &pesan);
    bool sama2 = (hm == MUAT_OK) && b2.n == b.n && a2.n == a.n && t2.n == t.n;
    for (int i = 0; sama2 && i < b.n; i++)
        sama2 = b.data[i].kode == b2.data[i].kode && b.data[i].judul == b2.data[i].judul &&
                b.data[i].stok == b2.data[i].stok && b.data[i].dipinjam == b2.data[i].dipinjam &&
                b.data[i].totalDipinjam == b2.data[i].totalDipinjam;
    for (int i = 0; sama2 && i < a.n; i++)
        sama2 = a.data[i].id == a2.data[i].id && a.data[i].sedangPinjam == a2.data[i].sedangPinjam;
    for (int i = 0; sama2 && i < t.n; i++)
        sama2 = t.data[i].nomor == t2.data[i].nomor && t.data[i].denda == t2.data[i].denda &&
                t.data[i].selesai == t2.data[i].selesai &&
                selisihHari(t.data[i].tglPinjam, t2.data[i].tglPinjam) == 0;
    cek(sama2, "Berkas: simpan lalu muat menghasilkan data identik");
    cek(totalDendaRekursif(t2.data, t2.n) == 25000, "Berkas: total denda data contoh = Rp25.000");

    // Data hasil muat tetap konsisten untuk transaksi lanjutan
    cek(pinjamBuku(t2, b2, a2, "AG-004", "BK-006", tg(1, 12, 2026)) && t2.data[t2.n - 1].nomor == 19,
        "Berkas: transaksi baru setelah muat dilanjutkan dengan nomor 19");

    DaftarBuku b3; DaftarAnggota a3; DaftarTransaksi t3;
    inisialisasi(b3, 4); inisialisasi(a3, 4); inisialisasi(t3, 4);
    cek(muatData("berkas_tidak_ada_xyz.txt", b3, a3, t3, &pesan) == MUAT_TIDAK_ADA,
        "Berkas: berkas tidak ada -> MUAT_TIDAK_ADA");

    // Berkas rusak: data lama harus tetap utuh
    {
        ofstream f(nama.c_str());
        f << "SIPUS-DATA-V1\n[BUKU]\nBK-001|Judul|Penulis|0|2024|abc|0|0\n";
    }
    int nLama = b2.n;
    cek(muatData(nama, b2, a2, t2, &pesan) == MUAT_RUSAK && b2.n == nLama,
        "Berkas: berkas rusak ditolak, data lama tidak berubah");
    {
        ofstream f(nama.c_str());
        f << "bukan berkas sipus\n";
    }
    cek(muatData(nama, b3, a3, t3, &pesan) == MUAT_RUSAK && b3.n == 0,
        "Berkas: kepala berkas salah ditolak");

    remove(nama.c_str());
    bebaskan(b); bebaskan(a); bebaskan(t);
    bebaskan(b2); bebaskan(a2); bebaskan(t2);
    bebaskan(b3); bebaskan(a3); bebaskan(t3);
}

int main() {
    ujiF1();
    ujiF2();
    ujiF3F4();
    ujiF5();
    ujiF6();
    ujiF7();
    ujiF8();
    ujiBerkas();

    cout << "\n=====================================\n";
    cout << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}
