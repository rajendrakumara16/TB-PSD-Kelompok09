# Makefile SiPus - gunakan "make", "make uji", "make asan", "make clean"
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -g
MODUL    = util.cpp tanggal.cpp buku.cpp anggota.cpp transaksi.cpp laporan.cpp berkas.cpp antarmuka.cpp
ASAN     = -fsanitize=address,undefined -fno-omit-frame-pointer

all: sipus uji

sipus: $(MODUL) main.cpp sipus.h
	$(CXX) $(CXXFLAGS) $(MODUL) main.cpp -o sipus

uji: $(MODUL) uji.cpp sipus.h
	$(CXX) $(CXXFLAGS) $(MODUL) uji.cpp -o uji

# Versi dengan AddressSanitizer + UBSan untuk pengujian memori
asan:
	$(CXX) $(CXXFLAGS) $(ASAN) $(MODUL) main.cpp -o sipus_asan
	$(CXX) $(CXXFLAGS) $(ASAN) $(MODUL) uji.cpp -o uji_asan

clean:
	rm -f sipus uji sipus_asan uji_asan sipus_data.txt uji_sementara.txt
