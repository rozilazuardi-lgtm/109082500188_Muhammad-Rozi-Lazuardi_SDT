#include "multilist.h"
#include <iostream>

using namespace std;

int main() {
    listinduk L;
    CreateList(L);

    address P1 = alokasi(10);
    address P2 = alokasi(20);
    address P3 = alokasi(30);

    insertFirst(L, P1);
    insertLast(L, P3);
    insertAfter(L, P2, P1);

    insertFirstAnak(P1->lanak, alokasiAnak(101));
    insertLastAnak(P1->lanak, alokasiAnak(102));
    insertAfterAnak(P1->lanak, alokasiAnak(105), findElm(P1->lanak, 101));

    insertLastAnak(P2->lanak, alokasiAnak(201));
    insertLastAnak(P3->lanak, alokasiAnak(301));
    insertLastAnak(P3->lanak, alokasiAnak(302));

    cout << "=== Struktur Multi Linked List ===" << endl;
    printInfo(L);
    cout << "Jumlah Induk: " << nbList(L) << endl;
    cout << "Jumlah Anak Induk 1: " << nbListAnak(P1->lanak) << endl;

    address dicari = findElm(L, 20);
    cout << "Cari Induk 20: " << (dicari != Nil ? "Ditemukan" : "Tidak ditemukan") << endl;
    if (dicari != Nil) {
        address before = findBefore(L, dicari);
        cout << "Elemen sebelum 20: " << (before != Nil ? to_string(before->info) : "Nil") << endl;
    }

    cout << "\n=== Hapus Anak 105 pada Induk 10 ===" << endl;
    delPAnak(P1->lanak, 105);
    printInfo(L);

    cout << "\n=== Hapus Induk 20 ===" << endl;
    delp(L, 20);
    printInfo(L);

    cout << "\n=== Hapus Semua List ===" << endl;
    delAll(L);
    printInfo(L);

    return 0;
}