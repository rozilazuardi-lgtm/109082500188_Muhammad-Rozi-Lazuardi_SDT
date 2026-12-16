#include "circularlist.h"

void CreateList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    if (P != Nil) {
        P->info = x;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address &P) {
    if (P != Nil) {
        P->next = Nil;
        delete P;
        P = Nil;
    }
}

void insertFirst(List &L, address P) {
    if (P == Nil) return;
    if (L.First == Nil) {
        L.First = P;
        P->next = L.First;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        P->next = L.First;
        last->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (L.First == Nil || Prec == Nil || P == Nil) return;
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P) {
    if (P == Nil) return;
    if (L.First == Nil) {
        insertFirst(L, P);
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        last->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
        return;
    }
    P = L.First;
    if (P->next == L.First) {
        L.First = Nil;
        P->next = Nil;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        L.First = P->next;
        last->next = L.First;
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    if (L.First == Nil || Prec == Nil || Prec->next == Prec) {
        P = Nil;
        return;
    }
    P = Prec->next;
    if (P == L.First) {
        deleteFirst(L, P);
    } else {
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    if (L.First == Nil) {
        P = Nil;
        return;
    }
    if (L.First->next == L.First) {
        deleteFirst(L, P);
    } else {
        address prev = Nil;
        address curr = L.First;
        while (curr->next != L.First) {
            prev = curr;
            curr = curr->next;
        }
        P = curr;
        prev->next = L.First;
        P->next = Nil;
    }
}

address findElm(List L, infotype x) {
    if (L.First == Nil) return Nil;
    address curr = L.First;
    do {
        if (curr->info.nim == x.nim) {
            return curr;
        }
        curr = curr->next;
    } while (curr != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        cout << "List Kosong" << endl;
        return;
    }
    address curr = L.First;
    do {
        cout << "Nama : " << curr->info.nama << endl;
        cout << "NIM  : " << curr->info.nim << endl;
        cout << "L/P  : " << curr->info.jenis_kelamin << endl;
        cout << "IPK  : " << curr->info.ipk << endl;
        cout << endl;
        curr = curr->next;
    } while (curr != L.First);
}