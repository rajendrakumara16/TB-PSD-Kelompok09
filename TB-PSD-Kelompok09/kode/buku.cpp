// buku.cpp - modul data buku: F1, F5, F6 (Mahasiswa A)
#include "sipus.h"
#include <iostream>
#include <iomanip>

const string NAMA_KATEGORI[JML_KATEGORI] = {"Pemrograman", "Basis Data", "Jaringan",
                                            "Matematika", "Umum"};

// ===============================================================
// Memori dinamis: inisialisasi, pembesaran, pembebasan
// ===============================================================
void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Kapasitas digandakan: alokasi array baru, salin isi, bebaskan array lama.
static void perbesar(DaftarBuku& d) {
    int kapBaru = d.kapasitas > 0 ? d.kapasitas * 2 : 1;
    Buku* baru = new Buku[kapBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

// Salinan dalam (deep copy); pemanggil wajib memanggil bebaskan() pada hasilnya.
DaftarBuku salinDaftar(const DaftarBuku& sumber) {
    DaftarBuku hasil;
    inisialisasi(hasil, sumber.n > 0 ? sumber.n : 1);
    for (int i = 0; i < sumber.n; i++) hasil.data[i] = sumber.data[i];
    hasil.n = sumber.n;
    return hasil;
}

// ===============================================================
// F1: tambah, ubah, hapus, tampil
// ===============================================================
static bool bukuValid(const Buku& b) {
    return formatKodeValid(b.kode, "BK") && teksValid(b.judul) && teksValid(b.penulis) &&
           b.kategori >= 0 && b.kategori < JML_KATEGORI &&
           b.tahun >= TAHUN_BUKU_MIN && b.tahun <= TAHUN_BUKU_MAKS &&
           b.stok >= 0 && b.stok <= STOK_MAKS &&
           b.totalDipinjam >= 0 && b.dipinjam >= 0;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!bukuValid(b)) return false;
    if (cariIndeksKode(d, b.kode) >= 0) return false;     // kode harus unik
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n] = b;
    d.n++;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru) {
    int idx = cariIndeksKode(d, kode);
    if (idx < 0) return false;
    Buku hasil = d.data[idx];            // kode, totalDipinjam, dipinjam dipertahankan
    hasil.judul = baru.judul;
    hasil.penulis = baru.penulis;
    hasil.kategori = baru.kategori;
    hasil.tahun = baru.tahun;
    hasil.stok = baru.stok;
    if (!bukuValid(hasil)) return false;
    d.data[idx] = hasil;
    return true;
}

// Buku yang masih dipinjam tidak boleh dihapus.
bool hapusBuku(DaftarBuku& d, const string& kode) {
    int idx = cariIndeksKode(d, kode);
    if (idx < 0) return false;
    if (d.data[idx].dipinjam > 0) return false;
    for (int i = idx; i < d.n - 1; i++) d.data[i] = d.data[i + 1];
    d.n--;
    return true;
}

void tampilBarisBuku(const Buku& b) {
    cout << left << setw(8) << b.kode << setw(30) << potong(b.judul, 29)
         << setw(20) << potong(b.penulis, 19) << setw(13) << NAMA_KATEGORI[b.kategori]
         << right << setw(6) << b.tahun << setw(6) << b.stok << setw(9) << b.totalDipinjam
         << setw(9) << b.dipinjam << left << '\n';
}

static void cetakKepalaBuku() {
    cout << "\n" << left << setw(8) << "Kode" << setw(30) << "Judul" << setw(20) << "Penulis"
         << setw(13) << "Kategori" << right << setw(6) << "Tahun" << setw(6) << "Stok"
         << setw(9) << "Total" << setw(9) << "Dipinjam" << left << '\n';
    cout << string(101, '-') << '\n';
}

void tampilSatuBuku(const Buku& b) {
    cetakKepalaBuku();
    tampilBarisBuku(b);
    cout << string(101, '-') << '\n';
}

void tampilBuku(const DaftarBuku& d) {
    cetakKepalaBuku();
    if (d.n == 0) cout << "(belum ada data buku)\n";
    for (int i = 0; i < d.n; i++) tampilBarisBuku(d.data[i]);
    cout << string(101, '-') << '\n';
    cout << d.n << " judul buku (kapasitas array: " << d.kapasitas << ")\n";
}

// ===============================================================
// F5: pencarian
// ===============================================================

// Binary search REKURSIF pada array yang sudah terurut menurut kode.
// Mengembalikan indeks, atau -1 jika tidak ditemukan.
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) return -1;                       // basis: ruang pencarian habis
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;       // basis: ketemu
    if (kode < arr[tengah].kode)
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

bool terurutKode(const DaftarBuku& d) {
    for (int i = 1; i < d.n; i++)
        if (d.data[i].kode < d.data[i - 1].kode) return false;
    return true;
}

// Versi const: binary search bila daftar terurut menurut kode, selain itu linear
// (tidak mengubah urutan daftar).
int cariIndeksKode(const DaftarBuku& d, const string& kode) {
    if (terurutKode(d)) return binarySearchKode(d.data, 0, d.n - 1, kode);
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return i;
    return -1;
}

// Mengembalikan POINTER ke record (nullptr jika tidak ada) agar pemanggil dapat
// mengubah data langsung. Karena binary search mensyaratkan data terurut, daftar
// diurutkan menurut kode lebih dahulu bila belum terurut.
// CATATAN: pointer hanya berlaku sampai daftar berubah (tambah/hapus/urut).
Buku* cariKode(DaftarBuku& d, const string& kode) {
    if (!terurutKode(d)) urutkanMerge(d, URUT_KODE);
    int idx = binarySearchKode(d.data, 0, d.n - 1, kode);
    return idx < 0 ? nullptr : &d.data[idx];
}

// Pencocokan potongan judul tanpa membedakan huruf besar/kecil
bool cocokJudul(const string& judul, const string& kata) {
    string k = keHurufKecil(pangkas(kata));
    if (k.empty()) return false;
    return keHurufKecil(judul).find(k) != string::npos;
}

int hitungCocokJudul(const DaftarBuku& d, const string& kata) {
    int jumlah = 0;
    for (int i = 0; i < d.n; i++)
        if (cocokJudul(d.data[i].judul, kata)) jumlah++;
    return jumlah;
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    int ketemu = hitungCocokJudul(d, kata);
    if (ketemu == 0) {
        cout << ">> Tidak ada judul yang mengandung \"" << pangkas(kata) << "\".\n";
        return;
    }
    cetakKepalaBuku();
    for (int i = 0; i < d.n; i++)
        if (cocokJudul(d.data[i].judul, kata)) tampilBarisBuku(d.data[i]);
    cout << string(101, '-') << '\n' << ketemu << " buku ditemukan.\n";
}

// ===============================================================
// F6: pengurutan manual (tanpa std::sort)
// ===============================================================

// Urutan total: kriteria utama, lalu kode sebagai penentu bila sama,
// sehingga seluruh algoritma menghasilkan urutan yang identik.
static bool lebihKecil(const Buku& a, const Buku& b, KriteriaUrut k) {
    if (k == URUT_JUDUL) {
        string ja = keHurufKecil(a.judul), jb = keHurufKecil(b.judul);
        if (ja != jb) return ja < jb;
    } else if (k == URUT_DIPINJAM) {
        if (a.totalDipinjam != b.totalDipinjam)
            return a.totalDipinjam > b.totalDipinjam;      // paling sering dipinjam dulu
    }
    return a.kode < b.kode;
}

// Selection sort: menukar record Buku utuh. Mengembalikan jumlah perbandingan.
long urutkanSederhana(DaftarBuku& d, KriteriaUrut k) {
    long perbandingan = 0;
    for (int i = 0; i < d.n - 1; i++) {
        int idxMin = i;
        for (int j = i + 1; j < d.n; j++) {
            perbandingan++;
            if (lebihKecil(d.data[j], d.data[idxMin], k)) idxMin = j;
        }
        if (idxMin != i) {
            Buku tmp = d.data[i];
            d.data[i] = d.data[idxMin];
            d.data[idxMin] = tmp;
        }
    }
    return perbandingan;
}

// Merge sort rekursif: bagi dua, urutkan tiap bagian (rekursi), gabungkan.
static void mergeRek(Buku* a, Buku* tmp, int kiri, int kanan, KriteriaUrut k, long& cmp) {
    if (kiri >= kanan) return;                        // basis: 0 atau 1 elemen
    int tengah = kiri + (kanan - kiri) / 2;
    mergeRek(a, tmp, kiri, tengah, k, cmp);
    mergeRek(a, tmp, tengah + 1, kanan, k, cmp);
    int i = kiri, j = tengah + 1, p = kiri;
    while (i <= tengah && j <= kanan) {
        cmp++;
        if (lebihKecil(a[j], a[i], k)) tmp[p++] = a[j++];
        else tmp[p++] = a[i++];
    }
    while (i <= tengah) tmp[p++] = a[i++];
    while (j <= kanan) tmp[p++] = a[j++];
    for (p = kiri; p <= kanan; p++) a[p] = tmp[p];
}

long urutkanMerge(DaftarBuku& d, KriteriaUrut k) {
    if (d.n < 2) return 0;
    long perbandingan = 0;
    Buku* tmp = new Buku[d.n];
    mergeRek(d.data, tmp, 0, d.n - 1, k, perbandingan);
    delete[] tmp;
    return perbandingan;
}

void urutkanKode(DaftarBuku& d)     { urutkanSederhana(d, URUT_KODE); }
void urutkanJudul(DaftarBuku& d)    { urutkanSederhana(d, URUT_JUDUL); }
void urutkanDipinjam(DaftarBuku& d) { urutkanSederhana(d, URUT_DIPINJAM); }
