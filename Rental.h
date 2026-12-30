#ifndef RENTAL_H
#define RENTAL_H

#include <iostream>
using namespace std;

const int HARI_PER_PAKET = 3;
const int ONGKIR_LUAR_PULAU = 50000;

struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

struct Kostum {
    string kode;
    string karakter;
    string series;
    string ukuran;
    string gender;
    int harga;
};

struct Booking {
    int id;
    string penyewa;
    Tanggal mulai;
    Tanggal selesai;
    bool luarPulau;
    int total;
};

typedef struct elemenKostum *adrKostum;
typedef struct elemenBooking *adrBooking;

struct elemenBooking {
    Booking info;
    adrBooking next;
};

struct ListBooking {
    adrBooking first;
};

struct elemenKostum {
    Kostum info;
    ListBooking lbooking;
    adrKostum next;
    adrKostum prev;
};

struct ListKostum {
    adrKostum first;
    adrKostum last;
};

int hariDalamBulan(int bulan, int tahun);
bool validTanggal(Tanggal t);
Tanggal buatTanggal(int hari, int bulan, int tahun);
int keAngkaHari(Tanggal t);
Tanggal tambahHari(Tanggal t, int n);
void cetakTanggal(Tanggal t);
void cetakRupiah(int n);

void createListKostum(ListKostum &L);
bool isEmptyKostum(ListKostum L);
adrKostum alokasiKostum(Kostum k);
void dealokasiKostum(adrKostum P);
void insertLastKostum(ListKostum &L, adrKostum P);
adrKostum findKostum(ListKostum L, string kode);
adrKostum getKostumKe(ListKostum L, int n);
bool deleteKostum(ListKostum &L, string kode);

void createListBooking(ListBooking &LB);
bool isEmptyBooking(ListBooking LB);
adrBooking alokasiBooking(Booking b);
void dealokasiBooking(adrBooking P);
void insertBookingTerurut(ListBooking &LB, adrBooking P);
int nbBooking(ListBooking LB);
bool isBentrok(ListBooking LB, Tanggal mulai, Tanggal selesai);
adrBooking findBooking(ListKostum L, int id, adrKostum &pk);
void deleteBooking(ListBooking &LB, int id, adrBooking &P);
void delAllBooking(ListBooking &LB);

void cetakKostum(adrKostum p);
void displayKostum(ListKostum L);
int displayCari(ListKostum L, string keyword);
int displayBooked(ListKostum L);
int displayTersedia(ListKostum L, Tanggal mulai, Tanggal selesai);
void displayPilihan(ListKostum L);

string inputString(string pesan);
int inputInt(string pesan);
Tanggal inputTanggal(string pesan);

void isiDataAwal(ListKostum &L, int &nextId);
void menuTambahKostum(ListKostum &L);
void menuHapusKostum(ListKostum &L);
void menuBooking(ListKostum &L, int &nextId);
void menuCariBooking(ListKostum L);
void menuBookingByKodeKostum(ListKostum L);
void menuTersedia(ListKostum L);
void menuBatal(ListKostum &L);

#endif
