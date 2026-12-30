#include "Rental.h"

int main() {
    ListKostum L;
    int nextId = 1;
    int pilihan;

    createListKostum(L);
    isiDataAwal(L, nextId);

    do {
        cout << endl << "==== RENTAL COSPLAY ===" << endl;
        cout << "----Menu kostum---" << endl;
        cout << "1. Tambah kostum" << endl;
        cout << "2. Tampilkan semua kostum" << endl;
        cout << "3. Cari kostum (kode / karakter / series)" << endl;
        cout << "4. Hapus kostum" << endl;
        cout << endl;
        cout << "----Menu Booking---" << endl;
        cout << "5. Booking kostum" << endl;
        cout << "6. Lihat semua kostum yang sudah dibooking beserta tanggalnya" << endl;
        cout << "7. Cari booking" << endl;
        cout << "8. Lihat booking berdasarkan kode kostum" << endl;
        cout << "9. Cek kostum yang tersedia pada rentang tanggal" << endl;
        cout << "10. Batalkan booking" << endl;
        cout << "0. Keluar" << endl;
        pilihan = inputInt("pilihan: ");
        cout << endl;

        if (pilihan == 1) {
            menuTambahKostum(L);
        } else if (pilihan == 2) {
            displayKostum(L);
        } else if (pilihan == 3) {
            string keyword = inputString("kata kunci: ");
            if (displayCari(L, keyword) == 0) {
                cout << "kostum tidak ditemukan" << endl;
            }
        } else if (pilihan == 4) {
            menuHapusKostum(L);
        } else if (pilihan == 5) {
            menuBooking(L, nextId);
        } else if (pilihan == 6) {
            cout << "=== KOSTUM YANG SUDAH DIBOOKING ===" << endl;
            if (displayBooked(L) == 0) {
                cout << "belum ada kostum yang dibooking" << endl;
            }
        } else if (pilihan == 7) {
            menuCariBooking(L);
        } else if (pilihan == 8) {
            menuBookingByKodeKostum(L);
        } else if (pilihan == 9) {
            menuTersedia(L);
        } else if (pilihan == 10) {
            menuBatal(L);
        } else if (pilihan != 0) {
            cout << "pilihan tidak valid" << endl;
        }
    } while (pilihan != 0);

    cout << "terima kasih" << endl;
    return 0;
}
