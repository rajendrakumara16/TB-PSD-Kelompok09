// util.cpp - fungsi bantu umum (dikerjakan bersama)
#include "sipus.h"
#include <cctype>

string keHurufKecil(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); i++)
        hasil[i] = static_cast<char>(tolower(static_cast<unsigned char>(hasil[i])));
    return hasil;
}

string keHurufBesar(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); i++)
        hasil[i] = static_cast<char>(toupper(static_cast<unsigned char>(hasil[i])));
    return hasil;
}

string pangkas(const string& s) {
    size_t awal = 0, akhir = s.size();
    while (awal < akhir && isspace(static_cast<unsigned char>(s[awal]))) awal++;
    while (akhir > awal && isspace(static_cast<unsigned char>(s[akhir - 1]))) akhir--;
    return s.substr(awal, akhir - awal);
}

// Memotong teks agar muat di kolom tabel; sisa diganti ".."
string potong(const string& s, size_t lebar) {
    if (s.size() <= lebar) return s;
    if (lebar < 3) return s.substr(0, lebar);
    return s.substr(0, lebar - 2) + "..";
}

// Parsing bilangan bulat tanpa pengecualian (aman untuk masukan sembarang)
bool keInt(const string& teks, int& hasil) {
    string s = pangkas(teks);
    size_t i = 0;
    bool negatif = false;
    if (!s.empty() && (s[0] == '-' || s[0] == '+')) {
        negatif = (s[0] == '-');
        i = 1;
    }
    if (i >= s.size() || s.size() - i > 9) return false;   // kosong / terlalu panjang
    long nilai = 0;
    for (; i < s.size(); i++) {
        if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
        nilai = nilai * 10 + (s[i] - '0');
    }
    hasil = static_cast<int>(negatif ? -nilai : nilai);
    return true;
}

// Memeriksa format "XX-nnn" dengan XX = awalan dan nnn = tepat tiga digit
bool formatKodeValid(const string& kode, const string& awalan) {
    if (kode.size() != awalan.size() + 4) return false;
    if (kode.compare(0, awalan.size(), awalan) != 0) return false;
    if (kode[awalan.size()] != '-') return false;
    for (size_t i = awalan.size() + 1; i < kode.size(); i++)
        if (!isdigit(static_cast<unsigned char>(kode[i]))) return false;
    return true;
}

// Teks isian harus tidak kosong, tidak mengandung pemisah berkas '|' atau baris baru
bool teksValid(const string& s) {
    if (pangkas(s).empty() || s.size() > 100) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] == '|' || s[i] == '\n' || s[i] == '\r') return false;
    return true;
}

string formatRupiah(int jumlah) {
    string digit = to_string(jumlah < 0 ? -jumlah : jumlah);
    string hasil;
    int hitung = 0;
    for (int i = static_cast<int>(digit.size()) - 1; i >= 0; i--) {
        hasil = string(1, digit[static_cast<size_t>(i)]) + hasil;
        hitung++;
        if (hitung % 3 == 0 && i > 0) hasil = "." + hasil;
    }
    return string(jumlah < 0 ? "-Rp" : "Rp") + hasil;
}
