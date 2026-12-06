// anggota.cpp - modul data anggota: F2 (Mahasiswa B)
#include "sipus.h"
#include <iostream>
#include <iomanip>

void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Anggota[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesar(DaftarAnggota& d) {
    int kapBaru = d.kapasitas > 0 ? d.kapasitas * 2 : 1;
    Anggota* baru = new Anggota[kapBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

static bool anggotaValid(const Anggota& a) {
    return formatKodeValid(a.id, "AG") && teksValid(a.nama) && teksValid(a.prodi) &&
           a.sedangPinjam >= 0 && a.sedangPinjam <= MAKS_PINJAM;
}

int cariIndeksAnggota(const DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].id == id) return i;
    return -1;
}

// Mengembalikan pointer ke record anggota (nullptr jika tidak ada)
Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    int idx = cariIndeksAnggota(d, id);
    return idx < 0 ? nullptr : &d.data[idx];
}

bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (!anggotaValid(a)) return false;
    if (cariIndeksAnggota(d, a.id) >= 0) return false;    // ID harus unik
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n] = a;
    d.n++;
    return true;
}

bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const string& namaBaru, const string& prodiBaru) {
    Anggota* a = cariAnggota(d, id);
    if (a == nullptr) return false;
    if (!teksValid(namaBaru) || !teksValid(prodiBaru)) return false;
    a->nama = namaBaru;
    a->prodi = prodiBaru;
    return true;
}

void tampilAnggota(const DaftarAnggota& d) {
    cout << "\n" << left << setw(8) << "ID" << setw(28) << "Nama" << setw(24) << "Prodi"
         << right << setw(10) << "Dipinjam" << left << '\n';
    cout << string(70, '-') << '\n';
    if (d.n == 0) cout << "(belum ada data anggota)\n";
    for (int i = 0; i < d.n; i++) {
        const Anggota& a = d.data[i];
        cout << left << setw(8) << a.id << setw(28) << potong(a.nama, 27)
             << setw(24) << potong(a.prodi, 23) << right << setw(10) << a.sedangPinjam
             << left << '\n';
    }
    cout << string(70, '-') << '\n';
    cout << d.n << " anggota (kapasitas array: " << d.kapasitas << ")\n";
}
