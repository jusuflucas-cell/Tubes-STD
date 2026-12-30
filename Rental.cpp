#include "Rental.h"

int hariDalamBulan(int bulan, int tahun) {
    if (bulan == 2) {
        if ((tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0) {
            return 29;
        }
        return 28;
    }
    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        return 30;
    }
    return 31;
}

bool validTanggal(Tanggal t) {
    if (t.tahun < 2000 || t.tahun > 2100) {
        return false;
    }
    if (t.bulan < 1 || t.bulan > 12) {
        return false;
    }
    return t.hari >= 1 && t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

Tanggal buatTanggal(int hari, int bulan, int tahun) {
    Tanggal t;
    t.hari = hari;
    t.bulan = bulan;
    t.tahun = tahun;
    return t;
}

int keAngkaHari(Tanggal t) {
    int total = 0;
    for (int y = 2000; y < t.tahun; y++) {
        if (hariDalamBulan(2, y) == 29) {
            total = total + 366;
        } else {
            total = total + 365;
        }
    }
    for (int m = 1; m < t.bulan; m++) {
        total = total + hariDalamBulan(m, t.tahun);
    }
    return total + t.hari;
}

Tanggal tambahHari(Tanggal t, int n) {
    for (int i = 0; i < n; i++) {
        t.hari++;
        if (t.hari > hariDalamBulan(t.bulan, t.tahun)) {
            t.hari = 1;
            t.bulan++;
            if (t.bulan > 12) {
                t.bulan = 1;
                t.tahun++;
            }
        }
    }
    return t;
}

void cetakTanggal(Tanggal t) {
    if (t.hari < 10) {
        cout << "0";
    }
    cout << t.hari << "-";
    if (t.bulan < 10) {
        cout << "0";
    }
    cout << t.bulan << "-" << t.tahun;
}

void cetakAngkaTitik(int n) {
    if (n >= 1000) {
        cetakAngkaTitik(n / 1000);
        cout << ".";
        if (n % 1000 < 100) {
            cout << "0";
        }
        if (n % 1000 < 10) {
            cout << "0";
        }
        cout << n % 1000;
    } else {
        cout << n;
    }
}

void cetakRupiah(int n) {
    cout << "Rp ";
    cetakAngkaTitik(n);
}

void createListKostum(ListKostum &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyKostum(ListKostum L) {
    return L.first == nullptr;
}

adrKostum alokasiKostum(Kostum k) {
    adrKostum P = new elemenKostum;
    P->info = k;
    P->next = nullptr;
    P->prev = nullptr;
    createListBooking(P->lbooking);
    return P;
}

void dealokasiKostum(adrKostum P) {
    delete P;
}

void insertLastKostum(ListKostum &L, adrKostum P) {
    if (isEmptyKostum(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

adrKostum findKostum(ListKostum L, string kode) {
    adrKostum P = L.first;
    while (P != nullptr && P->info.kode != kode) {
        P = P->next;
    }
    return P;
}

adrKostum getKostumKe(ListKostum L, int n) {
    adrKostum P = L.first;
    int i = 1;
    while (P != nullptr && i < n) {
        P = P->next;
        i++;
    }
    return P;
}

bool deleteKostum(ListKostum &L, string kode) {
    adrKostum P = findKostum(L, kode);
    if (P == nullptr) {
        return false;
    }
    if (L.first == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (P == L.first) {
        L.first = P->next;
        L.first->prev = nullptr;
    } else if (P == L.last) {
        L.last = P->prev;
        L.last->next = nullptr;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }
    P->next = nullptr;
    P->prev = nullptr;
    delAllBooking(P->lbooking);
    dealokasiKostum(P);
    return true;
}

void createListBooking(ListBooking &LB) {
    LB.first = nullptr;
}

bool isEmptyBooking(ListBooking LB) {
    return LB.first == nullptr;
}

adrBooking alokasiBooking(Booking b) {
    adrBooking P = new elemenBooking;
    P->info = b;
    P->next = nullptr;
    return P;
}

void dealokasiBooking(adrBooking P) {
    delete P;
}

void insertBookingTerurut(ListBooking &LB, adrBooking P) {
    if (isEmptyBooking(LB) || keAngkaHari(P->info.mulai) < keAngkaHari(LB.first->info.mulai)) {
        P->next = LB.first;
        LB.first = P;
    } else {
        adrBooking Prec = LB.first;
        while (Prec->next != nullptr && keAngkaHari(Prec->next->info.mulai) < keAngkaHari(P->info.mulai)) {
            Prec = Prec->next;
        }
        P->next = Prec->next;
        Prec->next = P;
    }
}

int nbBooking(ListBooking LB) {
    int n = 0;
    adrBooking P = LB.first;
    while (P != nullptr) {
        n++;
        P = P->next;
    }
    return n;
}

bool isBentrok(ListBooking LB, Tanggal mulai, Tanggal selesai) {
    int a1 = keAngkaHari(mulai);
    int a2 = keAngkaHari(selesai);
    adrBooking P = LB.first;
    while (P != nullptr) {
        int b1 = keAngkaHari(P->info.mulai);
        int b2 = keAngkaHari(P->info.selesai);
        if (a1 <= b2 && b1 <= a2) {
            return true;
        }
        P = P->next;
    }
    return false;
}

adrBooking findBooking(ListKostum L, int id, adrKostum &pk) {
    pk = L.first;
    while (pk != nullptr) {
        adrBooking P = pk->lbooking.first;
        while (P != nullptr) {
            if (P->info.id == id) {
                return P;
            }
            P = P->next;
        }
        pk = pk->next;
    }
    return nullptr;
}

void deleteBooking(ListBooking &LB, int id, adrBooking &P) {
    P = nullptr;
    if (isEmptyBooking(LB)) {
        return;
    }
    if (LB.first->info.id == id) {
        P = LB.first;
        LB.first = P->next;
        P->next = nullptr;
    } else {
        adrBooking Prec = LB.first;
        while (Prec->next != nullptr && Prec->next->info.id != id) {
            Prec = Prec->next;
        }
        if (Prec->next != nullptr) {
            P = Prec->next;
            Prec->next = P->next;
            P->next = nullptr;
        }
    }
}

void delAllBooking(ListBooking &LB) {
    adrBooking P;
    while (LB.first != nullptr) {
        P = LB.first;
        LB.first = P->next;
        P->next = nullptr;
        dealokasiBooking(P);
    }
}

void cetakKostum(adrKostum p) {
    cout << "[" << p->info.kode << "] " << p->info.karakter << " - " << p->info.series << endl;
    cout << "     ukuran: " << p->info.ukuran << " | " << p->info.gender << " | ";
    cetakRupiah(p->info.harga);
    cout << " / " << HARI_PER_PAKET << " hari | booking: " << nbBooking(p->lbooking) << endl;
}

void displayKostum(ListKostum L) {
    if (isEmptyKostum(L)) {
        cout << "belum ada kostum" << endl;
    }
    adrKostum p = L.first;
    while (p != nullptr) {
        cetakKostum(p);
        p = p->next;
    }
}

int displayCari(ListKostum L, string keyword) {
    int n = 0;
    adrKostum p = L.first;
    while (p != nullptr) {
        if (p->info.kode == keyword || p->info.karakter == keyword || p->info.series == keyword) {
            cetakKostum(p);
            n++;
        }
        p = p->next;
    }
    return n;
}

int displayBooked(ListKostum L) {
    int n = 0;
    adrKostum p = L.first;
    while (p != nullptr) {
        if (!isEmptyBooking(p->lbooking)) {
            n++;
            cout << "[" << p->info.kode << "] " << p->info.karakter << " - " << p->info.series
                 << " (" << p->info.ukuran << ")" << endl;
            adrBooking q = p->lbooking.first;
            int i = 1;
            while (q != nullptr) {
                cout << "   " << i << ". ";
                cetakTanggal(q->info.mulai);
                cout << " s/d ";
                cetakTanggal(q->info.selesai);
                cout << " | B" << q->info.id << " " << q->info.penyewa << " | ";
                cetakRupiah(q->info.total);
                if (q->info.luarPulau) {
                    cout << " (luar pulau)";
                }
                cout << endl;
                q = q->next;
                i++;
            }
        }
        p = p->next;
    }
    return n;
}

int displayTersedia(ListKostum L, Tanggal mulai, Tanggal selesai) {
    int n = 0;
    adrKostum p = L.first;
    while (p != nullptr) {
        if (!isBentrok(p->lbooking, mulai, selesai)) {
            cetakKostum(p);
            n++;
        }
        p = p->next;
    }
    return n;
}

void displayPilihan(ListKostum L) {
    adrKostum p = L.first;
    int i = 1;
    while (p != nullptr) {
        cout << i << ". " << p->info.karakter << " - " << p->info.series
             << " (" << p->info.ukuran << ", " << p->info.gender << ") | ";
        cetakRupiah(p->info.harga);
        cout << " / " << HARI_PER_PAKET << " hari" << endl;
        p = p->next;
        i++;
    }
}

string inputString(string pesan) {
    string s;
    cout << pesan;
    getline(cin, s);
    return s;
}

int inputInt(string pesan) {
    int n = 0;
    cout << pesan;
    cin >> n;
    cin.get();
    return n;
}

Tanggal inputTanggal(string pesan) {
    Tanggal t = buatTanggal(0, 0, 0);
    cout << pesan;
    cin >> t.hari >> t.bulan >> t.tahun;
    cin.get();
    return t;
}

void tambahKostumAwal(ListKostum &L, string kode, string karakter, string series, string ukuran, string gender, int harga) {
    Kostum k;
    k.kode = kode;
    k.karakter = karakter;
    k.series = series;
    k.ukuran = ukuran;
    k.gender = gender;
    k.harga = harga;
    insertLastKostum(L, alokasiKostum(k));
}

void tambahBookingAwal(ListKostum &L, int &nextId, string kode, string penyewa, Tanggal mulai, int paket) {
    adrKostum p = findKostum(L, kode);
    Booking b;
    b.id = nextId;
    nextId++;
    b.penyewa = penyewa;
    b.mulai = mulai;
    b.selesai = tambahHari(mulai, paket * HARI_PER_PAKET - 1);
    b.luarPulau = false;
    b.total = p->info.harga * paket;
    insertBookingTerurut(p->lbooking, alokasiBooking(b));
}

void isiDataAwal(ListKostum &L, int &nextId) {
    tambahKostumAwal(L, "K001", "Mitsuri Kanroji", "Demon Slayer", "L", "Wanita", 150000);
    tambahKostumAwal(L, "K002", "Anya Forger", "Spy x Family", "L", "Wanita", 50000);
    tambahKostumAwal(L, "K003", "Ada Wong", "Resident Evil", "All Size", "Wanita", 80000);
    tambahKostumAwal(L, "K004", "Phainon", "Honkai: Star Rail", "XXL", "Pria", 95000);
    tambahKostumAwal(L, "K005", "Lucyna Kushinada", "Cyberpunk Edgerunners", "M", "Wanita", 100000);

    tambahBookingAwal(L, nextId, "K001", "Rina", buatTanggal(5, 12, 2026), 1);
    tambahBookingAwal(L, nextId, "K001", "Dewi", buatTanggal(20, 12, 2026), 1);
    tambahBookingAwal(L, nextId, "K002", "Sari", buatTanggal(10, 12, 2026), 2);
    tambahBookingAwal(L, nextId, "K004", "Bayu", buatTanggal(5, 12, 2026), 1);
}

void menuTambahKostum(ListKostum &L) {
    Kostum k;
    k.kode = inputString("kode kostum (contoh: K006): ");
    if (k.kode == "") {
        cout << "kode tidak boleh kosong" << endl;
        return;
    }
    if (findKostum(L, k.kode) != nullptr) {
        cout << "kode " << k.kode << " sudah dipakai kostum lain" << endl;
        return;
    }
    k.karakter = inputString("nama karakter: ");
    k.series = inputString("series: ");
    k.ukuran = inputString("ukuran (XS/S/M/L/XL/XXL/XXXL/All Size): ");
    k.gender = inputString("gender (Wanita/Pria): ");
    k.harga = inputInt("harga per 3 hari (Rp): ");
    if (k.harga < 1) {
        cout << "harga tidak valid, kostum tidak ditambahkan" << endl;
        return;
    }
    insertLastKostum(L, alokasiKostum(k));
    cout << "kostum berhasil ditambahkan dengan kode " << k.kode << endl;
}

void menuHapusKostum(ListKostum &L) {
    string kode = inputString("kode kostum yang ingin dihapus: ");
    if (deleteKostum(L, kode)) {
        cout << "kostum " << kode << " beserta seluruh bookingnya dihapus" << endl;
    } else {
        cout << "kostum dengan kode " << kode << " tidak ditemukan" << endl;
    }
}

void menuBooking(ListKostum &L, int &nextId) {
    if (isEmptyKostum(L)) {
        cout << "belum ada kostum yang bisa dibooking" << endl;
        return;
    }
    cout << "pilih kostum yang ingin dibooking:" << endl;
    displayPilihan(L);
    cout << "0. Batal" << endl;
    int nomor = inputInt("nomor kostum: ");
    if (nomor == 0) {
        cout << "booking dibatalkan" << endl;
        return;
    }
    adrKostum p = nullptr;
    if (nomor > 0) {
        p = getKostumKe(L, nomor);
    }
    if (p == nullptr) {
        cout << "nomor kostum tidak valid" << endl;
        return;
    }
    cout << "kostum: " << p->info.karakter << " - " << p->info.series << " (";
    cetakRupiah(p->info.harga);
    cout << " / " << HARI_PER_PAKET << " hari)" << endl;

    Booking b;
    b.penyewa = inputString("nama penyewa: ");
    b.mulai = inputTanggal("tanggal mulai sewa (hari bulan tahun): ");
    if (!validTanggal(b.mulai)) {
        cout << "tanggal tidak valid (contoh: 5 12 2026), booking dibatalkan" << endl;
        return;
    }

    int paket = inputInt("jumlah paket (1 paket = 3 hari): ");
    if (paket < 1) {
        cout << "jumlah paket minimal 1, booking dibatalkan" << endl;
        return;
    }
    b.selesai = tambahHari(b.mulai, paket * HARI_PER_PAKET - 1);

    string luar = inputString("dikirim ke luar pulau? (y/n): ");
    b.luarPulau = (luar == "y" || luar == "Y");

    if (isBentrok(p->lbooking, b.mulai, b.selesai)) {
        cout << "gagal: kostum sudah terbooking pada rentang ";
        cetakTanggal(b.mulai);
        cout << " s/d ";
        cetakTanggal(b.selesai);
        cout << endl;
        return;
    }

    b.id = nextId;
    nextId++;
    b.total = p->info.harga * paket;
    if (b.luarPulau) {
        b.total = b.total + ONGKIR_LUAR_PULAU;
    }
    insertBookingTerurut(p->lbooking, alokasiBooking(b));

    cout << "booking berhasil" << endl;
    cout << "  id booking : B" << b.id << endl;
    cout << "  penyewa    : " << b.penyewa << endl;
    cout << "  tanggal    : ";
    cetakTanggal(b.mulai);
    cout << " s/d ";
    cetakTanggal(b.selesai);
    cout << endl;
    cout << "  total      : ";
    cetakRupiah(b.total);
    cout << endl;
}

void menuCariBooking(ListKostum L) {
    int id = inputInt("masukkan id booking (angkanya saja, contoh 1 untuk B1): ");
    adrKostum pk;
    adrBooking q = findBooking(L, id, pk);
    if (q == nullptr) {
        cout << "booking dengan id B" << id << " tidak ditemukan" << endl;
        return;
    }
    cout << "kode    : B" << q->info.id << endl;
    cout << "nama    : " << q->info.penyewa << endl;
    cout << "kostum  : " << pk->info.karakter << endl;
    cout << "tanggal : ";
    cetakTanggal(q->info.mulai);
    cout << " s/d ";
    cetakTanggal(q->info.selesai);
    cout << endl;
    cout << "harga   : ";
    cetakRupiah(q->info.total);
    cout << endl;
}

void menuBookingByKodeKostum(ListKostum L) {
    string kode = inputString("masukkan kode kostum: ");
    adrKostum p = findKostum(L, kode);
    if (p == nullptr) {
        cout << "kostum dengan kode " << kode << " tidak ditemukan" << endl;
        return;
    }
    cout << "kode    : " << p->info.kode << endl;
    cout << "karakter: " << p->info.karakter << endl;
    if (isEmptyBooking(p->lbooking)) {
        cout << "belum ada booking untuk kostum ini" << endl;
        return;
    }
    adrBooking q = p->lbooking.first;
    int no = 1;
    while (q != nullptr) {
        cout << endl;
        cout << "booking " << no << ":" << endl;
        cout << "  penyewa: " << q->info.penyewa << endl;
        cout << "  tanggal: ";
        cetakTanggal(q->info.mulai);
        cout << " s/d ";
        cetakTanggal(q->info.selesai);
        cout << endl;
        cout << "  total  : ";
        cetakRupiah(q->info.total);
        cout << endl;
        q = q->next;
        no++;
    }
}

void menuTersedia(ListKostum L) {
    Tanggal mulai = inputTanggal("tanggal mulai (hari bulan tahun): ");
    Tanggal selesai = inputTanggal("tanggal selesai (hari bulan tahun): ");
    if (!validTanggal(mulai) || !validTanggal(selesai)) {
        cout << "tanggal tidak valid (contoh: 5 12 2026)" << endl;
        return;
    }
    if (keAngkaHari(selesai) < keAngkaHari(mulai)) {
        cout << "tanggal selesai tidak boleh sebelum tanggal mulai" << endl;
        return;
    }
    cout << endl << "kostum yang tersedia ";
    cetakTanggal(mulai);
    cout << " s/d ";
    cetakTanggal(selesai);
    cout << ":" << endl;
    if (displayTersedia(L, mulai, selesai) == 0) {
        cout << "tidak ada kostum yang tersedia" << endl;
    }
}

void menuBatal(ListKostum &L) {
    int id = inputInt("id booking yang ingin dibatalkan (angkanya saja, contoh 1 untuk B1): ");
    adrKostum pk;
    adrBooking q = findBooking(L, id, pk);
    if (q == nullptr) {
        cout << "booking B" << id << " tidak ditemukan" << endl;
        return;
    }
    deleteBooking(pk->lbooking, id, q);
    cout << "booking B" << q->info.id << " (" << pk->info.karakter << ", " << q->info.penyewa << ", ";
    cetakTanggal(q->info.mulai);
    cout << " s/d ";
    cetakTanggal(q->info.selesai);
    cout << ") dibatalkan" << endl;
    dealokasiBooking(q);
}
