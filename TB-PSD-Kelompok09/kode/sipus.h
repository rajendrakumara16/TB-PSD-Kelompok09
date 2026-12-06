// sipus.h - definisi tipe data dan prototipe fungsi SiPus
// (Sistem Peminjaman Perpustakaan Mini)
#ifndef SIPUS_H
#define SIPUS_H

#include <string>
using namespace std;

// ---------------------------------------------------------------
// Konstanta
// ---------------------------------------------------------------
const int JML_KATEGORI  = 5;     // Ukuran baris rekap
const int JML_BULAN     = 12;    // Ukuran kolom rekap
const int MAKS_PINJAM   = 3;     // Batas buku per anggota
const int DENDA_HARIAN  = 1000;  // Rupiah per hari keterlambatan
const int LAMA_PINJAM   = 7;     // Lama peminjaman (hari)
const int KAPASITAS_AWAL = 4;    // Kapasitas awal array dinamis (maks. 4)

const int TAHUN_MIN      = 1900; // Batas tahun tanggal transaksi
const int TAHUN_MAKS     = 2200;
const int TAHUN_BUKU_MIN = 1500; // Batas tahun terbit buku
const int TAHUN_BUKU_MAKS = 2100;
const int STOK_MAKS      = 1000;

extern const string NAMA_KATEGORI[JML_KATEGORI];
extern const string NAMA_BULAN[JML_BULAN];

// ---------------------------------------------------------------
// Tipe data
// ---------------------------------------------------------------
struct Tanggal {
    int hari, bulan, tahun;
};

struct Buku {
    string kode;            // Format "BK-001"
    string judul;
    string penulis;
    int kategori;           // 0..JML_KATEGORI-1
    int tahun;
    int stok;               // Eksemplar tersedia
    int totalDipinjam;      // Untuk statistik (kumulatif)
    int dipinjam = 0;       // Eksemplar yang SEDANG dipinjam (untuk aturan hapus)
};

struct Anggota {
    string id;              // Format "AG-001"
    string nama;
    string prodi;
    int sedangPinjam;       // Maksimum MAKS_PINJAM
};

struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;     // Diisi saat buku kembali
    bool selesai;
    int denda;
};

// Pembungkus array dinamis: alamat, isi, kapasitas
struct DaftarBuku {
    Buku* data;
    int n, kapasitas;
};

struct DaftarAnggota {
    Anggota* data;
    int n, kapasitas;
};

struct DaftarTransaksi {
    Transaksi* data;
    int n, kapasitas;
};

enum KriteriaUrut { URUT_KODE, URUT_JUDUL, URUT_DIPINJAM };
enum HasilMuat { MUAT_OK, MUAT_TIDAK_ADA, MUAT_RUSAK };

// ---------------------------------------------------------------
// Modul Utilitas (util.cpp)
// ---------------------------------------------------------------
string keHurufKecil(const string& s);
string keHurufBesar(const string& s);
string pangkas(const string& s);                       // buang spasi di tepi
string potong(const string& s, size_t lebar);          // untuk kolom tabel
bool keInt(const string& teks, int& hasil);            // parsing aman
bool formatKodeValid(const string& kode, const string& awalan);  // "BK-001"
bool teksValid(const string& s);                       // tidak kosong, tanpa '|'
string formatRupiah(int jumlah);                       // 5000 -> "Rp5.000"

// ---------------------------------------------------------------
// Modul Tanggal (tanggal.cpp)
// ---------------------------------------------------------------
bool tahunKabisat(int tahun);
int hariDalamBulan(int bulan, int tahun);
bool tanggalValid(const Tanggal& t);
int selisihHari(const Tanggal& awal, const Tanggal& akhir);
Tanggal tambahHari(const Tanggal& t, int n);
string formatTanggal(const Tanggal& t);                // "03/11/2026"
bool bacaTanggal(const string& teks, Tanggal& hasil);  // "3 11 2026" / "3/11/2026"

// ---------------------------------------------------------------
// Modul Buku (Mahasiswa A) - buku.cpp
// ---------------------------------------------------------------
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru);
bool hapusBuku(DaftarBuku& d, const string& kode);
Buku* cariKode(DaftarBuku& d, const string& kode);
int cariIndeksKode(const DaftarBuku& d, const string& kode);  // versi const
void cariJudul(const DaftarBuku& d, const string& kata);
int hitungCocokJudul(const DaftarBuku& d, const string& kata);
bool cocokJudul(const string& judul, const string& kata);
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode);
bool terurutKode(const DaftarBuku& d);

void urutkanKode(DaftarBuku& d);
void urutkanJudul(DaftarBuku& d);
void urutkanDipinjam(DaftarBuku& d);
long urutkanSederhana(DaftarBuku& d, KriteriaUrut k);  // seleksi, mengembalikan #perbandingan
long urutkanMerge(DaftarBuku& d, KriteriaUrut k);      // merge sort rekursif
DaftarBuku salinDaftar(const DaftarBuku& sumber);

void tampilBuku(const DaftarBuku& d);
void tampilBarisBuku(const Buku& b);
void tampilSatuBuku(const Buku& b);

// ---------------------------------------------------------------
// Modul Anggota (Mahasiswa B) - anggota.cpp
// ---------------------------------------------------------------
void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const string& namaBaru, const string& prodiBaru);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
int cariIndeksAnggota(const DaftarAnggota& d, const string& id);
void tampilAnggota(const DaftarAnggota& d);

// ---------------------------------------------------------------
// Modul Transaksi (Mahasiswa B) - transaksi.cpp
// Parameter 'pesan' (opsional) berisi alasan penolakan / ringkasan hasil.
// ---------------------------------------------------------------
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);
void tambahTransaksi(DaftarTransaksi& t, const Transaksi& x);
Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor);

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl,
                string* pesan = nullptr);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl, string* pesan = nullptr);
int hitungDenda(const Tanggal& pinjam, const Tanggal& kembali, int& hariTerlambat);

int totalDendaRekursif(const Transaksi arr[], int n);
int dendaAnggotaRekursif(const Transaksi arr[], int n, const string& idAg);
int hitungTransaksiAnggota(const Transaksi arr[], int n, const string& idAg);
void riwayatAnggotaRekursif(const Transaksi arr[], int n, const string& idAg);

int tampilTransaksiAktif(const DaftarTransaksi& t);    // mengembalikan jumlah aktif
void tampilBarisTransaksi(const Transaksi& x);

// ---------------------------------------------------------------
// Modul Laporan (Mahasiswa B) - laporan.cpp
// ---------------------------------------------------------------
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun = 0);   // tahun 0 = semua tahun
void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]);
int totalBaris(const int rekap[][JML_BULAN], int baris);
int totalKolom(const int rekap[][JML_BULAN], int kolom);
int kategoriTerpopuler(const int rekap[][JML_BULAN]);   // -1 jika semua nol

// ---------------------------------------------------------------
// Modul Berkas - berkas.cpp  (fitur tambahan: penyimpanan <fstream>)
// ---------------------------------------------------------------
bool simpanData(const string& namaBerkas, const DaftarBuku& b,
                const DaftarAnggota& a, const DaftarTransaksi& t);
HasilMuat muatData(const string& namaBerkas, DaftarBuku& b, DaftarAnggota& a,
                   DaftarTransaksi& t, string* pesan = nullptr);
bool isiDataContoh(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t);

// ---------------------------------------------------------------
// Modul Antarmuka - antarmuka.cpp
// ---------------------------------------------------------------
bool bacaBaris(const string& prompt, string& hasil);
bool bacaInt(const string& prompt, int minv, int maxv, int& hasil);

void menuBuku(DaftarBuku& buku);
void menuAnggota(DaftarAnggota& anggota);
void menuDaftarBuku(DaftarBuku& buku);
void menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a);
void menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a);
void menuCari(DaftarBuku& buku);
void menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b);
void menuDenda(const DaftarTransaksi& t, const DaftarAnggota& a);
void menuData(const string& berkas, DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t);

#endif
