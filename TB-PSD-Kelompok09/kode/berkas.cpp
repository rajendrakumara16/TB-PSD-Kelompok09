// berkas.cpp - fitur tambahan: penyimpanan/pemuatan data dengan <fstream>
//
// Format berkas teks (pemisah '|'):
//   SIPUS-DATA-V1
//   [BUKU]
//   kode|judul|penulis|kategori|tahun|stok|totalDipinjam|dipinjam
//   [ANGGOTA]
//   id|nama|prodi|sedangPinjam
//   [TRANSAKSI]
//   nomor|idAnggota|kodeBuku|hari|bulan|tahun|hari|bulan|tahun|selesai|denda
#include "sipus.h"
#include <fstream>

static const char* KEPALA_BERKAS = "SIPUS-DATA-V1";

bool simpanData(const string& namaBerkas, const DaftarBuku& b,
                const DaftarAnggota& a, const DaftarTransaksi& t) {
    ofstream out(namaBerkas.c_str());
    if (!out) return false;

    out << KEPALA_BERKAS << '\n' << "[BUKU]\n";
    for (int i = 0; i < b.n; i++) {
        const Buku& x = b.data[i];
        out << x.kode << '|' << x.judul << '|' << x.penulis << '|' << x.kategori << '|'
            << x.tahun << '|' << x.stok << '|' << x.totalDipinjam << '|' << x.dipinjam << '\n';
    }
    out << "[ANGGOTA]\n";
    for (int i = 0; i < a.n; i++) {
        const Anggota& x = a.data[i];
        out << x.id << '|' << x.nama << '|' << x.prodi << '|' << x.sedangPinjam << '\n';
    }
    out << "[TRANSAKSI]\n";
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        out << x.nomor << '|' << x.idAnggota << '|' << x.kodeBuku << '|'
            << x.tglPinjam.hari << '|' << x.tglPinjam.bulan << '|' << x.tglPinjam.tahun << '|'
            << x.tglKembali.hari << '|' << x.tglKembali.bulan << '|' << x.tglKembali.tahun << '|'
            << (x.selesai ? 1 : 0) << '|' << x.denda << '\n';
    }
    out.close();
    return !out.fail();
}

// Memecah baris menjadi bagian-bagian; mengembalikan jumlah bagian sebenarnya
// (bisa melebihi 'maks', tetapi hanya 'maks' bagian pertama yang disimpan).
static int pecah(const string& s, char pemisah, string bagian[], int maks) {
    int jumlah = 0;
    size_t awal = 0;
    while (true) {
        size_t pos = s.find(pemisah, awal);
        string potongan = (pos == string::npos) ? s.substr(awal) : s.substr(awal, pos - awal);
        if (jumlah < maks) bagian[jumlah] = potongan;
        jumlah++;
        if (pos == string::npos) break;
        awal = pos + 1;
    }
    return jumlah;
}

static bool bacaTgl(const string& h, const string& b, const string& t, Tanggal& hasil) {
    return keInt(h, hasil.hari) && keInt(b, hasil.bulan) && keInt(t, hasil.tahun);
}

static bool parseBuku(const string& baris, DaftarBuku& d) {
    string f[8];
    if (pecah(baris, '|', f, 8) != 8) return false;
    Buku x;
    x.kode = f[0];
    x.judul = f[1];
    x.penulis = f[2];
    if (!keInt(f[3], x.kategori) || !keInt(f[4], x.tahun) || !keInt(f[5], x.stok) ||
        !keInt(f[6], x.totalDipinjam) || !keInt(f[7], x.dipinjam))
        return false;
    return tambahBuku(d, x);      // validasi isi + kode unik
}

static bool parseAnggota(const string& baris, DaftarAnggota& d) {
    string f[4];
    if (pecah(baris, '|', f, 4) != 4) return false;
    Anggota x;
    x.id = f[0];
    x.nama = f[1];
    x.prodi = f[2];
    if (!keInt(f[3], x.sedangPinjam)) return false;
    return tambahAnggota(d, x);
}

static bool parseTransaksi(const string& baris, DaftarTransaksi& d) {
    string f[11];
    if (pecah(baris, '|', f, 11) != 11) return false;
    Transaksi x = {};
    int selesai = 0;
    if (!keInt(f[0], x.nomor) || x.nomor < 1) return false;
    x.idAnggota = f[1];
    x.kodeBuku = f[2];
    if (!formatKodeValid(x.idAnggota, "AG") || !formatKodeValid(x.kodeBuku, "BK")) return false;
    if (!bacaTgl(f[3], f[4], f[5], x.tglPinjam) || !tanggalValid(x.tglPinjam)) return false;
    if (!bacaTgl(f[6], f[7], f[8], x.tglKembali)) return false;
    if (!keInt(f[9], selesai) || (selesai != 0 && selesai != 1)) return false;
    if (!keInt(f[10], x.denda) || x.denda < 0) return false;
    x.selesai = (selesai == 1);
    if (x.selesai && !tanggalValid(x.tglKembali)) return false;
    tambahTransaksi(d, x);
    return true;
}

// Data dibaca ke daftar sementara; daftar asli baru diganti bila SELURUH berkas valid,
// sehingga berkas rusak tidak merusak data yang sedang dipakai.
HasilMuat muatData(const string& namaBerkas, DaftarBuku& b, DaftarAnggota& a,
                   DaftarTransaksi& t, string* pesan) {
    ifstream in(namaBerkas.c_str());
    if (!in) {
        if (pesan) *pesan = "Berkas " + namaBerkas + " tidak ditemukan.";
        return MUAT_TIDAK_ADA;
    }

    DaftarBuku tb;
    DaftarAnggota ta;
    DaftarTransaksi tt;
    inisialisasi(tb, KAPASITAS_AWAL);
    inisialisasi(ta, KAPASITAS_AWAL);
    inisialisasi(tt, KAPASITAS_AWAL);

    string baris;
    int nomorBaris = 1;
    bool ok = getline(in, baris) && pangkas(baris) == KEPALA_BERKAS;
    int bagian = 0;                                   // 0 = belum ada, 1/2/3 = seksi
    while (ok && getline(in, baris)) {
        nomorBaris++;
        if (!baris.empty() && baris[baris.size() - 1] == '\r') baris.erase(baris.size() - 1);
        if (pangkas(baris).empty()) continue;
        if (baris == "[BUKU]") bagian = 1;
        else if (baris == "[ANGGOTA]") bagian = 2;
        else if (baris == "[TRANSAKSI]") bagian = 3;
        else if (bagian == 1) ok = parseBuku(baris, tb);
        else if (bagian == 2) ok = parseAnggota(baris, ta);
        else if (bagian == 3) ok = parseTransaksi(baris, tt);
        else ok = false;
    }

    if (!ok) {
        if (pesan) *pesan = "Berkas rusak/tidak valid (baris " + to_string(nomorBaris) + ").";
        bebaskan(tb);
        bebaskan(ta);
        bebaskan(tt);
        return MUAT_RUSAK;
    }

    bebaskan(b);  b = tb;       // kepemilikan array berpindah ke daftar asli
    bebaskan(a);  a = ta;
    bebaskan(t);  t = tt;
    return MUAT_OK;
}

// ===============================================================
// Data contoh untuk demonstrasi (hanya dipakai bila semua daftar masih kosong)
// ===============================================================
struct BukuContoh { const char* kode; const char* judul; const char* penulis;
                    int kategori, tahun, stok; };
struct AnggotaContoh { const char* id; const char* nama; const char* prodi; };
struct TrxContoh { const char* idAg; const char* kodeBk; Tanggal pinjam; Tanggal kembali; };

static const BukuContoh BUKU_CONTOH[] = {
    {"BK-001", "Pemrograman C++ Dasar",         "Budi Santoso",  0, 2023, 3},
    {"BK-002", "Struktur Data dan Algoritma",   "Wati Lestari",  0, 2024, 2},
    {"BK-003", "Basis Data Relasional",         "Sari Dewi",     1, 2022, 2},
    {"BK-004", "Jaringan Komputer",             "Andi Wijaya",   2, 2021, 1},
    {"BK-005", "Kalkulus Dasar",                "Rina Marlina",  3, 2020, 2},
    {"BK-006", "Kamus Besar Bahasa Indonesia",  "Tim Penyusun",  4, 2019, 1},
    {"BK-007", "Sistem Operasi Modern",         "Hadi Kusuma",   0, 2022, 2},
};

static const AnggotaContoh ANGGOTA_CONTOH[] = {
    {"AG-001", "Ani Lestari",   "Informatika"},
    {"AG-002", "Budi Hartono",  "Sistem Informasi"},
    {"AG-003", "Citra Dewi",    "Informatika"},
    {"AG-004", "Dimas Pratama", "Teknik Komputer"},
};

// kembali.hari == 0 berarti buku belum dikembalikan
static const TrxContoh TRX_CONTOH[] = {
    {"AG-001", "BK-001", { 5,  1, 2026}, {10,  1, 2026}},
    {"AG-002", "BK-001", {12,  1, 2026}, {25,  1, 2026}},   // terlambat 6 hari
    {"AG-001", "BK-003", { 3,  2, 2026}, { 9,  2, 2026}},
    {"AG-003", "BK-002", {10,  2, 2026}, {20,  2, 2026}},   // terlambat 3 hari
    {"AG-004", "BK-005", { 2,  3, 2026}, { 8,  3, 2026}},
    {"AG-002", "BK-007", {15,  3, 2026}, {22,  3, 2026}},
    {"AG-003", "BK-004", { 4,  4, 2026}, {18,  4, 2026}},   // terlambat 7 hari
    {"AG-001", "BK-001", {20,  5, 2026}, {26,  5, 2026}},
    {"AG-004", "BK-002", { 2,  6, 2026}, { 7,  6, 2026}},
    {"AG-002", "BK-006", { 9,  6, 2026}, {15,  6, 2026}},
    {"AG-003", "BK-001", { 1,  7, 2026}, { 8,  7, 2026}},
    {"AG-001", "BK-005", {14,  8, 2026}, {30,  8, 2026}},   // terlambat 9 hari
    {"AG-004", "BK-007", { 5,  9, 2026}, {10,  9, 2026}},
    {"AG-002", "BK-003", {21, 10, 2026}, {27, 10, 2026}},
    {"AG-001", "BK-002", { 3, 11, 2026}, { 0,  0,    0}},   // masih dipinjam
    {"AG-001", "BK-001", { 3, 11, 2026}, { 0,  0,    0}},   // masih dipinjam
    {"AG-003", "BK-004", {10, 11, 2026}, { 0,  0,    0}},   // masih dipinjam
    {"AG-002", "BK-001", {12, 11, 2026}, { 0,  0,    0}},   // masih dipinjam
};

bool isiDataContoh(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t) {
    if (b.n != 0 || a.n != 0 || t.n != 0) return false;

    for (size_t i = 0; i < sizeof(BUKU_CONTOH) / sizeof(BUKU_CONTOH[0]); i++) {
        const BukuContoh& c = BUKU_CONTOH[i];
        Buku x = {c.kode, c.judul, c.penulis, c.kategori, c.tahun, c.stok, 0, 0};
        tambahBuku(b, x);
    }
    for (size_t i = 0; i < sizeof(ANGGOTA_CONTOH) / sizeof(ANGGOTA_CONTOH[0]); i++) {
        const AnggotaContoh& c = ANGGOTA_CONTOH[i];
        Anggota x = {c.id, c.nama, c.prodi, 0};
        tambahAnggota(a, x);
    }
    for (size_t i = 0; i < sizeof(TRX_CONTOH) / sizeof(TRX_CONTOH[0]); i++) {
        const TrxContoh& c = TRX_CONTOH[i];
        if (!pinjamBuku(t, b, a, c.idAg, c.kodeBk, c.pinjam)) continue;
        if (c.kembali.hari != 0) kembalikanBuku(t, b, a, t.data[t.n - 1].nomor, c.kembali);
    }
    return true;
}
