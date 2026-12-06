# SiPus - Sistem Peminjaman Perpustakaan Mini

Tugas Besar Proyek Pemrograman dan Struktur Data (C++17)

## Identitas Kelompok

| Komponen                |                                Isi                                             |
| ----------------------- | ------------------------------------------------------------------------------ |           
| Nomor kelompok          | 09                                                                             |
| Anggota 1 (Nama / NIM)  | Made Gde Rajendra Kumara Yudhantara (260530911026) - Mahasiswa A (Modul Data)  |
| Anggota 2 (Nama / NIM)  | Imanuel Danu Wisanggeni Siswadi (260530911104) - Mahasiswa B (Modul Transaksi) |
| Kelas                   | Pemrograman dan Struktur Data (B)                                              |
| Repositori              | https://github.com/rajendrakumara16/TB-PSD-Kelompok09                          |

## Kompilasi

Seluruh perintah dijalankan di folder `kode/`. Kompilator: GCC/MinGW (g++ >= 9) dengan C++17.
Program dikompilasi tanpa error dan tanpa warning dengan -Wall -Wextra -pedantic.

Dengan make:

```
make            # membangun ./sipus (program utama) dan ./uji (pengujian)
make asan       # membangun versi AddressSanitizer: ./sipus_asan dan ./uji_asan
make clean
```

Tanpa make (Windows + MinGW):

```
g++ -std=c++17 -Wall util.cpp tanggal.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp antarmuka.cpp main.cpp -o sipus
g++ -std=c++17 -Wall util.cpp tanggal.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp antarmuka.cpp uji.cpp -o uji
```

## Menjalankan

```
./sipus                  # data disimpan di sipus_data.txt (folder kerja)
./sipus berkas_lain.txt  # memakai berkas data lain
./uji                    # menjalankan seluruh kasus uji (kode keluar 0 bila semua lulus)
```

Saat pertama kali dijalankan datanya kosong. Untuk mencoba cepat: menu 9 -> 3 (Isi data contoh),
yang memuat 7 buku, 4 anggota, dan 18 transaksi sepanjang 2026 (14 sudah kembali, 4 masih dipinjam).

Aturan masukan: semua isian divalidasi. Pada isian teks/kode/tanggal, baris kosong berarti BATAL.
Kode ditulis BK-xxx / AG-xxx (huruf kecil otomatis diubah menjadi kapital). Tanggal ditulis
`hari bulan tahun` (contoh `3 11 2026`) atau `3/11/2026`.

## Menu Program

| Menu | Fungsi                                             |      Kebutuhan      |
| ---- | -------------------------------------------------- | ------------------- |
| 1    | Kelola Buku (tambah/ubah/hapus/tampil)             | F1                  |
| 2    | Kelola Anggota (tambah/ubah/tampil)                | F2                  |
| 3    | Daftar & Urutkan Buku (kode/judul/jumlah dipinjam) | F1, F6 + merge sort |
| 4    | Pinjam Buku                                        | F3                  |
| 5    | Kembalikan Buku (hitung denda)                     | F4                  |
| 6    | Cari Buku (potongan judul / kode)                  | F5                  |
| 7    | Laporan Bulanan (rekap kategori x bulan)           | F7                  |
| 8    | Denda & Riwayat Anggota                            | F8                  |
| 9    | Penyimpanan Data (simpan/muat/data contoh)         | Fitur tambahan (a)  |


## Pemenuhan Ketentuan Teknis

| Ketentuan | Realisasi |
| --------- | --------- |
| C++17, tanpa error/warning -Wall | Ya (juga bersih pada -Wextra -pedantic) |
| Tanpa std::vector/list/map/std::sort | Ya. Struktur inti = array dinamis `new[]`/`delete[]` buatan sendiri; hanya std::string yang dipakai |
| Kapasitas awal maks. 4 | `KAPASITAS_AWAL = 4`; kapasitas digandakan saat penuh (pesan pembesaran tampil di menu) |
| Minimal 3 berkas | 11 berkas (sipus.h + 9 .cpp + uji.cpp) |
| Parameter const untuk fungsi baca | Ya (`const DaftarX&`, `const Transaksi arr[]`, `const int rekap[][JML_BULAN]`, dst.) |
| Min. 2 fungsi rekursif | `binarySearchKode`, `totalDendaRekursif`, `dendaAnggotaRekursif`, `hitungTransaksiAnggota`, `riwayatAnggotaRekursif`, `mergeRek` |
| Validasi masukan | Masukan dibaca per baris lalu di-parse sendiri; masukan salah tidak merusak `cin`; EOF ditangani |
| Uji memori | ASan/UBSan/LSan bersih (lihat folder bukti) |

## Keputusan Rancangan dan Asumsi

Rancangan minimal pada dokumen tugas dipertahankan. Tambahan/penyesuaian yang dibuat:

1. `Buku` mendapat anggota `int dipinjam` (eksemplar yang SEDANG dipinjam). Dibutuhkan agar `hapusBuku(d, kode)`
   dapat menolak penghapusan buku yang masih dipinjam tanpa harus menerima daftar transaksi. Anggota ini
   bernilai awal 0, sehingga inisialisasi 7 field seperti pada contoh uji di dokumen tetap valid.
2. `cariKode` bersifat non-const dan mengembalikan pointer. Karena binary search mensyaratkan data terurut,
   `cariKode` mengurutkan daftar menurut kode (merge sort) lebih dahulu bila belum terurut. Akibatnya urutan
   tampilan dapat berubah setelah pencarian/peminjaman. Versi const `cariIndeksKode` tidak mengubah urutan:
   memakai binary search bila terurut, linear bila tidak. Pointer hasil `cariKode` hanya berlaku sampai daftar berubah.
3. `pinjamBuku`/`kembalikanBuku`/`isiRekap`/`muatData` memiliki parameter tambahan opsional di akhir
   (`string* pesan`, `int tahun`) dengan nilai bawaan, sehingga pemanggilan sesuai prototipe di dokumen tetap valid.
4. Keterlambatan: lama pinjam 7 hari berarti pengembalian pada hari ke-7 masih tepat waktu. Denda =
   (selisih hari - 7) x Rp1.000 untuk setiap hari setelahnya. Tanggal kembali sebelum tanggal pinjam ditolak.
5. Rekap F7 dihitung berdasarkan TANGGAL PINJAM dan mencakup semua transaksi (termasuk yang belum kembali).
   Menu laporan menanyakan tahun (0 = semua tahun). Transaksi milik buku yang sudah dihapus dari katalog
   tidak ikut terhitung. Bila ada kategori dengan total sama, semua kategori yang seri ditampilkan.
6. Pengurutan "jumlah dipinjam" menurun (paling sering dipinjam di atas). Bila nilai utama sama, urutan
   ditentukan kode buku, sehingga selection sort dan merge sort selalu menghasilkan urutan yang identik.
7. Satu anggota boleh meminjam lebih dari satu eksemplar judul yang sama (dokumen tidak melarang);
   batas yang berlaku hanya 3 buku bersamaan.
8. Karakter `|` tidak boleh ada pada isian teks karena dipakai sebagai pemisah pada berkas data.

## Fitur Tambahan yang Diimplementasikan

(a) Penyimpanan berkas dengan `<fstream>`: data otomatis dimuat saat program mulai dan disimpan saat keluar
    (menu 9 untuk simpan/muat manual). Berkas dibaca ke daftar sementara dan baru dipakai bila SELURUH isinya
    valid; berkas rusak tidak merusak data yang sedang berjalan dan tidak ditimpa otomatis.
(b) Merge sort rekursif untuk pengurutan. Menu 3 menampilkan perbandingan jumlah perbandingan
    selection sort vs merge sort pada data yang sama (contoh n=40: 780 vs 159).

## Pengujian

`./uji` menjalankan 84 kasus uji yang mencakup F1-F8, kasus batas (buku ke-4, stok 0, kembali tepat waktu
dan terlambat, kode tidak ada, daftar kosong, tahun kabisat, berkas rusak), dan fitur tambahan.
Hasil terdapat di folder `bukti/`.
