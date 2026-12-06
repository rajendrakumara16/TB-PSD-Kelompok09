// tanggal.cpp - fungsi tanggal (Mahasiswa B)
#include "sipus.h"
#include <sstream>
#include <iomanip>

const string NAMA_BULAN[JML_BULAN] = {"Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
                                      "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};

bool tahunKabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
}

int hariDalamBulan(int bulan, int tahun) {
    static const int hari[JML_BULAN] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan < 1 || bulan > JML_BULAN) return 0;
    if (bulan == 2 && tahunKabisat(tahun)) return 29;
    return hari[bulan - 1];
}

bool tanggalValid(const Tanggal& t) {
    if (t.tahun < TAHUN_MIN || t.tahun > TAHUN_MAKS) return false;
    if (t.bulan < 1 || t.bulan > JML_BULAN) return false;
    return t.hari >= 1 && t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

// Mengubah tanggal menjadi nomor hari berurutan (hari ke-0 = 1 Jan 1970).
// Selisih dua nomor hari = selisih hari kalender (sudah memperhitungkan tahun kabisat).
static int nomorHari(const Tanggal& t) {
    int y = t.tahun;
    if (t.bulan <= 2) y--;
    int era = y / 400;
    int yoe = y - era * 400;
    int mp = (t.bulan + 9) % 12;                 // Maret = 0 ... Februari = 11
    int doy = (153 * mp + 2) / 5 + t.hari - 1;
    int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return nomorHari(akhir) - nomorHari(awal);
}

Tanggal tambahHari(const Tanggal& t, int n) {
    int z = nomorHari(t) + n + 719468;
    int era = (z >= 0 ? z : z - 146096) / 146097;
    int doe = z - era * 146097;
    int yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    int doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    int mp = (5 * doy + 2) / 153;
    Tanggal hasil;
    hasil.hari = doy - (153 * mp + 2) / 5 + 1;
    hasil.bulan = mp < 10 ? mp + 3 : mp - 9;
    hasil.tahun = yoe + era * 400 + (hasil.bulan <= 2 ? 1 : 0);
    return hasil;
}

string formatTanggal(const Tanggal& t) {
    ostringstream os;
    os << setfill('0') << setw(2) << t.hari << '/' << setw(2) << t.bulan << '/'
       << setw(4) << t.tahun;
    return os.str();
}

// Menerima "3 11 2026" atau "3/11/2026" atau "3-11-2026"
bool bacaTanggal(const string& teks, Tanggal& hasil) {
    string s = teks;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] == '/' || s[i] == '-') s[i] = ' ';
    istringstream iss(s);
    Tanggal t;
    if (!(iss >> t.hari >> t.bulan >> t.tahun)) return false;
    string sisa;
    if (iss >> sisa) return false;               // ada isi berlebih
    if (!tanggalValid(t)) return false;
    hasil = t;
    return true;
}
