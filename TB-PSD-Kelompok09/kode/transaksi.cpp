// transaksi.cpp - peminjaman, pengembalian, denda: F3, F4, F8 (Mahasiswa B)
#include "sipus.h"
#include <iostream>
#include <iomanip>

// ===============================================================
// Memori dinamis untuk daftar transaksi
// ===============================================================
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Transaksi[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesar(DaftarTransaksi& d) {
    int kapBaru = d.kapasitas > 0 ? d.kapasitas * 2 : 1;
    Transaksi* baru = new Transaksi[kapBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

void tambahTransaksi(DaftarTransaksi& t, const Transaksi& x) {
    if (t.n == t.kapasitas) perbesar(t);
    t.data[t.n] = x;
    t.n++;
}

Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor) {
    for (int i = 0; i < t.n; i++)
        if (t.data[i].nomor == nomor) return &t.data[i];
    return nullptr;
}

static void isiPesan(string* pesan, const string& isi) {
    if (pesan != nullptr) *pesan = isi;
}

// ===============================================================
// F3: peminjaman
// Ketiga daftar diterima sebagai REFERENCE karena stok buku, jumlah pinjaman
// anggota, dan daftar transaksi diubah sekaligus. Buku dan anggota diakses lewat
// POINTER hasil pencarian.
// ===============================================================
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl,
                string* pesan) {
    if (!tanggalValid(tgl)) {
        isiPesan(pesan, "Tanggal tidak valid.");
        return false;
    }
    Anggota* ag = cariAnggota(a, idAg);
    if (ag == nullptr) {
        isiPesan(pesan, "Anggota " + idAg + " tidak ditemukan.");
        return false;
    }
    Buku* bk = cariKode(b, kodeBk);
    if (bk == nullptr) {
        isiPesan(pesan, "Buku " + kodeBk + " tidak ditemukan.");
        return false;
    }
    if (ag->sedangPinjam >= MAKS_PINJAM) {
        isiPesan(pesan, "Ditolak: anggota sudah meminjam " + to_string(MAKS_PINJAM) +
                        " buku (batas maksimum).");
        return false;
    }
    if (bk->stok <= 0) {
        isiPesan(pesan, "Ditolak: stok buku \"" + bk->judul + "\" habis.");
        return false;
    }

    Transaksi baru = {};
    baru.nomor = (t.n == 0) ? 1 : t.data[t.n - 1].nomor + 1;
    baru.idAnggota = idAg;
    baru.kodeBuku = kodeBk;
    baru.tglPinjam = tgl;
    baru.tglKembali = Tanggal{0, 0, 0};
    baru.selesai = false;
    baru.denda = 0;
    tambahTransaksi(t, baru);

    bk->stok--;
    bk->totalDipinjam++;
    bk->dipinjam++;
    ag->sedangPinjam++;

    isiPesan(pesan, "Berhasil. Nomor transaksi: " + to_string(baru.nomor));
    return true;
}

// ===============================================================
// F4: pengembalian dan denda
// 'hariTerlambat' adalah parameter KELUARAN (reference).
// ===============================================================
int hitungDenda(const Tanggal& pinjam, const Tanggal& kembali, int& hariTerlambat) {
    int lama = selisihHari(pinjam, kembali);
    hariTerlambat = lama > LAMA_PINJAM ? lama - LAMA_PINJAM : 0;
    return hariTerlambat * DENDA_HARIAN;
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl, string* pesan) {
    Transaksi* tr = cariTransaksi(t, nomor);
    if (tr == nullptr) {
        isiPesan(pesan, "Nomor transaksi " + to_string(nomor) + " tidak ditemukan.");
        return false;
    }
    if (tr->selesai) {
        isiPesan(pesan, "Transaksi ini sudah selesai (buku sudah dikembalikan).");
        return false;
    }
    if (!tanggalValid(tgl)) {
        isiPesan(pesan, "Tanggal tidak valid.");
        return false;
    }
    if (selisihHari(tr->tglPinjam, tgl) < 0) {
        isiPesan(pesan, "Tanggal kembali tidak boleh sebelum tanggal pinjam (" +
                        formatTanggal(tr->tglPinjam) + ").");
        return false;
    }
    Buku* bk = cariKode(b, tr->kodeBuku);
    Anggota* ag = cariAnggota(a, tr->idAnggota);
    if (bk == nullptr || ag == nullptr) {
        isiPesan(pesan, "Data buku/anggota pada transaksi ini tidak ditemukan.");
        return false;
    }

    int terlambat = 0;
    tr->denda = hitungDenda(tr->tglPinjam, tgl, terlambat);
    tr->tglKembali = tgl;
    tr->selesai = true;

    bk->stok++;
    if (bk->dipinjam > 0) bk->dipinjam--;
    if (ag->sedangPinjam > 0) ag->sedangPinjam--;

    if (terlambat > 0)
        isiPesan(pesan, "Terlambat " + to_string(terlambat) + " hari. Denda " +
                        formatRupiah(tr->denda) + ".");
    else
        isiPesan(pesan, "Dikembalikan tepat waktu. Tidak ada denda.");
    return true;
}

// ===============================================================
// F8: fungsi rekursif pada array of struct
// ===============================================================

// Total denda = denda elemen terakhir + total denda n-1 elemen sebelumnya.
int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) return 0;                                  // basis
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

int dendaAnggotaRekursif(const Transaksi arr[], int n, const string& idAg) {
    if (n <= 0) return 0;
    int ini = (arr[n - 1].idAnggota == idAg) ? arr[n - 1].denda : 0;
    return ini + dendaAnggotaRekursif(arr, n - 1, idAg);
}

int hitungTransaksiAnggota(const Transaksi arr[], int n, const string& idAg) {
    if (n <= 0) return 0;
    int ini = (arr[n - 1].idAnggota == idAg) ? 1 : 0;
    return ini + hitungTransaksiAnggota(arr, n - 1, idAg);
}

// Riwayat dicetak urut dari transaksi terlama: rekursi turun sampai n = 0,
// lalu baris dicetak saat tumpukan panggilan (call stack) kembali naik.
void riwayatAnggotaRekursif(const Transaksi arr[], int n, const string& idAg) {
    if (n <= 0) return;
    riwayatAnggotaRekursif(arr, n - 1, idAg);
    if (arr[n - 1].idAnggota == idAg) tampilBarisTransaksi(arr[n - 1]);
}

// ===============================================================
// Tampilan
// ===============================================================
static void cetakKepalaTransaksi() {
    cout << "\n" << right << setw(5) << "No" << "  " << left << setw(8) << "Anggota"
         << setw(8) << "Buku" << setw(12) << "Pinjam" << setw(12) << "Batas"
         << setw(12) << "Kembali" << setw(10) << "Status" << right << setw(10) << "Denda"
         << left << '\n';
    cout << string(79, '-') << '\n';
}

void tampilBarisTransaksi(const Transaksi& x) {
    cout << right << setw(5) << x.nomor << "  " << left << setw(8) << x.idAnggota
         << setw(8) << x.kodeBuku << setw(12) << formatTanggal(x.tglPinjam)
         << setw(12) << formatTanggal(tambahHari(x.tglPinjam, LAMA_PINJAM))
         << setw(12) << (x.selesai ? formatTanggal(x.tglKembali) : string("-"))
         << setw(10) << (x.selesai ? "Selesai" : "Dipinjam")
         << right << setw(10) << formatRupiah(x.denda) << left << '\n';
}

int tampilTransaksiAktif(const DaftarTransaksi& t) {
    int aktif = 0;
    for (int i = 0; i < t.n; i++) {
        if (t.data[i].selesai) continue;
        if (aktif == 0) cetakKepalaTransaksi();
        tampilBarisTransaksi(t.data[i]);
        aktif++;
    }
    if (aktif == 0) cout << ">> Tidak ada peminjaman yang sedang berjalan.\n";
    return aktif;
}
