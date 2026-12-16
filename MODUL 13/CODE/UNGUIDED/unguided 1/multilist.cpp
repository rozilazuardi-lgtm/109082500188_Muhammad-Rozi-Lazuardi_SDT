#include "multilist.h"

boolean ListEmpty(listinduk L) {
    return (L.first == Nil && L.last == Nil);
}

boolean ListEmptyAnak(listanak L) {
    return (L.first == Nil && L.last == Nil);
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P) {
    address elm = new elemen_list_induk;
    if (elm != Nil) {
        elm->info = P;
        elm->next = Nil;
        elm->prev = Nil;
        CreateListAnak(elm->lanak);
    }
    return elm;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak elm = new elemen_list_anak;
    if (elm != Nil) {
        elm->info = P;
        elm->next = Nil;
        elm->prev = Nil;
    }
    return elm;
}

void dealokasi(address P) {
    if (P != Nil) {
        P->next = Nil;
        P->prev = Nil;
        delete P;
    }
}

void dealokasiAnak(address_anak P) {
    if (P != Nil) {
        P->next = Nil;
        P->prev = Nil;
        delete P;
    }
}

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(listinduk L, address P) {
    address curr = L.first;
    while (curr != Nil) {
        if (curr == P) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak curr = Lanak.first;
    while (curr != Nil) {
        if (curr == P) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (P == Nil || P == L.first) {
        return Nil;
    }
    return P->prev;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    if (P == Nil || P == Lanak.first) {
        return Nil;
    }
    address_anak curr = Lanak.first;
    while (curr != Nil) {
        if (curr->next == P && curr->info == X) {
            return curr;
        }
        curr = curr->next;
    }
    return P->prev;
}

void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        P->prev = Nil;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil) return;
    if (Prec == L.last) {
        insertLast(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        if (Prec->next != Nil) {
            Prec->next->prev = P;
        }
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) return;
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        P->next = Nil;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        P->prev = Nil;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P == Nil || Prec == Nil) return;
    if (Prec == L.last) {
        insertLastAnak(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        if (Prec->next != Nil) {
            Prec->next->prev = P;
        }
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        P->next = Nil;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    if (!ListEmptyAnak(P->lanak)) {
        address_anak tempAnak;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, tempAnak);
            dealokasiAnak(tempAnak);
        }
    }
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLast(listinduk &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    if (!ListEmptyAnak(P->lanak)) {
        address_anak tempAnak;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, tempAnak);
            dealokasiAnak(tempAnak);
        }
    }
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    if (ListEmpty(L) || Prec == Nil || Prec->next == Nil) {
        P = Nil;
        return;
    }
    P = Prec->next;
    if (!ListEmptyAnak(P->lanak)) {
        address_anak tempAnak;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, tempAnak);
            dealokasiAnak(tempAnak);
        }
    }
    if (P == L.last) {
        L.last = Prec;
        Prec->next = Nil;
    } else {
        Prec->next = P->next;
        P->next->prev = Prec;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delp(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) return;
    address temp;
    if (P == L.first) {
        delFirst(L, temp);
    } else if (P == L.last) {
        delLast(L, temp);
    } else {
        delAfter(L, temp, P->prev);
    }
    dealokasi(temp);
}

void delFirstAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    if (ListEmptyAnak(L) || Prec == Nil || Prec->next == Nil) {
        P = Nil;
        return;
    }
    P = Prec->next;
    if (P == L.last) {
        L.last = Prec;
        Prec->next = Nil;
    } else {
        Prec->next = P->next;
        P->next->prev = Prec;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P == Nil) return;
    address_anak temp;
    if (P == L.first) {
        delFirstAnak(L, temp);
    } else if (P == L.last) {
        delLastAnak(L, temp);
    } else {
        delAfterAnak(L, temp, P->prev);
    }
    dealokasiAnak(temp);
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List induk kosong." << endl;
        return;
    }
    address P = L.first;
    while (P != Nil) {
        cout << "Induk: " << P->info;
        cout << " | Anak: ";
        printInfoAnak(P->lanak);
        P = P->next;
    }
}

int nbList(listinduk L) {
    int count = 0;
    address P = L.first;
    while (P != Nil) {
        count++;
        P = P->next;
    }
    return count;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "(kosong)" << endl;
        return;
    }
    address_anak P = Lanak.first;
    while (P != Nil) {
        cout << P->info;
        if (P->next != Nil) cout << " <-> ";
        P = P->next;
    }
    cout << endl;
}

int nbListAnak(listanak Lanak) {
    int count = 0;
    address_anak P = Lanak.first;
    while (P != Nil) {
        count++;
        P = P->next;
    }
    return count;
}

void delAll(listinduk &L) {
    address P;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        dealokasi(P);
    }
}