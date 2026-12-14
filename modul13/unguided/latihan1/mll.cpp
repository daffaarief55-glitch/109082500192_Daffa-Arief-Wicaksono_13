#include "multilist.h"

bool ListEmpty(listinduk L) {
    return L.first == Nil;
}

bool ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}


address alokasi(infotypeinduk X) {
    address P = new elemen_list_induk;

    if (P != Nil) {
        P->info = X;
        CreateListAnak(P->lanak);
        P->next = Nil;
        P->prev = Nil;
    }

    return P;
}

address_anak alokasiAnak(infotypeanak X) {
    address_anak P = new elemen_list_anak;

    if (P != Nil) {
        P->info = X;
        P->next = Nil;
        P->prev = Nil;
    }

    return P;
}

void dealokasi(address P) {
    delete P;
}

void dealokasiAnak(address_anak P) {
    delete P;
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

bool fFindElm(listinduk L, address P) {
    address Q = L.first;

    while (Q != Nil) {
        if (Q == P) {
            return true;
        }

        Q = Q->next;
    }

    return false;
}

bool fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;

    while (Q != Nil) {
        if (Q == P) {
            return true;
        }

        Q = Q->next;
    }

    return false;
}

// Mencari elemen sebelum parent
address findBefore(listinduk L, address P) {
    if (P == Nil || L.first == Nil || L.first == P) {
        return Nil;
    }

    address Q = L.first;

    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }

    return (Q != Nil) ? Q : Nil;
}


address_anak findBeforeAnak(
    listanak Lanak, infotypeinduk X, address_anak P
) {
    (void)X;

    if (P == Nil || Lanak.first == Nil || Lanak.first == P) {
        return Nil;
    }

    address_anak Q = Lanak.first;

    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }

    return (Q != Nil) ? Q : Nil;
}


void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;

    P->prev = Nil;
    P->next = L.first;

    if (L.first != Nil) {
        L.first->prev = P;
    } else {
        L.last = P;
    }

    L.first = P;
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil || !fFindElm(L, Prec)) {
        return;
    }

    P->prev = Prec;
    P->next = Prec->next;

    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }

    Prec->next = P;
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) return;

    P->next = Nil;
    P->prev = L.last;

    if (L.last != Nil) {
        L.last->next = P;
    } else {
        L.first = P;
    }

    L.last = P;
}


void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;

    P->prev = Nil;
    P->next = L.first;

    if (L.first != Nil) {
        L.first->prev = P;
    } else {
        L.last = P;
    }

    L.first = P;
}

void insertAfterAnak(
    listanak &L, address_anak P, address_anak Prec
) {
    if (P == Nil || Prec == Nil || !fFindElmanak(L, Prec)) {
        return;
    }

    P->prev = Prec;
    P->next = Prec->next;

    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }

    Prec->next = P;
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) return;

    P->next = Nil;
    P->prev = L.last;

    if (L.last != Nil) {
        L.last->next = P;
    } else {
        L.first = P;
    }

    L.last = P;
}


void delFirst(listinduk &L, address &P) {
    P = L.first;

    if (P == Nil) return;

    L.first = P->next;

    if (L.first != Nil) {
        L.first->prev = Nil;
    } else {
        L.last = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delLast(listinduk &L, address &P) {
    P = L.last;

    if (P == Nil) return;

    L.last = P->prev;

    if (L.last != Nil) {
        L.last->next = Nil;
    } else {
        L.first = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;

    if (Prec == Nil || !fFindElm(L, Prec) || Prec->next == Nil) {
        return;
    }

    P = Prec->next;
    Prec->next = P->next;

    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);

    if (P == Nil) return;

    address_anak A = P->lanak.first;

    while (A != Nil) {
        address_anak nextA = A->next;
        dealokasiAnak(A);
        A = nextA;
    }

    P->lanak.first = Nil;
    P->lanak.last = Nil;

    if (P == L.first) {
        address temp;
        delFirst(L, temp);
    } else if (P == L.last) {
        address temp;
        delLast(L, temp);
    } else {
        address Prec = findBefore(L, P);
        address temp;
        delAfter(L, temp, Prec);
    }

    dealokasi(P);
}


void delFirstAnak(listanak &L, address_anak &P) {
    P = L.first;

    if (P == Nil) return;

    L.first = P->next;

    if (L.first != Nil) {
        L.first->prev = Nil;
    } else {
        L.last = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delLastAnak(listanak &L, address_anak &P) {
    P = L.last;

    if (P == Nil) return;

    L.last = P->prev;

    if (L.last != Nil) {
        L.last->next = Nil;
    } else {
        L.first = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delAfterAnak(
    listanak &L, address_anak &P, address_anak Prec
) {
    P = Nil;

    if (Prec == Nil || !fFindElmanak(L, Prec) || Prec->next == Nil) {
        return;
    }

    P = Prec->next;
    Prec->next = P->next;

    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);

    if (P == Nil) return;

    if (P == L.first) {
        address_anak temp;
        delFirstAnak(L, temp);
    } else if (P == L.last) {
        address_anak temp;
        delLastAnak(L, temp);
    } else {
        address_anak Prec = findBeforeAnak(L, 0, P);
        address_anak temp;
        delAfterAnak(L, temp, Prec);
    }

    dealokasiAnak(P);
}


void printInfo(list L) {
    if (ListEmpty(L)) {
        cout << "List induk masih kosong." << endl;
        return;
    }

    address P = L.first;

    while (P != Nil) {
        cout << "Induk " << P->info << ": ";

        if (ListEmptyAnak(P->lanak)) {
            cout << "belum memiliki anak";
        } else {
            address_anak A = P->lanak.first;

            while (A != Nil) {
                cout << A->info;

                if (A->next != Nil) {
                    cout << " -> ";
                }

                A = A->next;
            }
        }

        cout << endl;
        P = P->next;
    }
}

int nbList(list L) {
    int total = 0;
    address P = L.first;

    while (P != Nil) {
        total++;
        P = P->next;
    }

    return total;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "List anak masih kosong." << endl;
        return;
    }

    address_anak P = Lanak.first;

    while (P != Nil) {
        cout << P->info;

        if (P->next != Nil) {
            cout << " -> ";
        }

        P = P->next;
    }

    cout << endl;
}

int nbListAnak(listanak Lanak) {
    int total = 0;
    address_anak P = Lanak.first;

    while (P != Nil) {
        total++;
        P = P->next;
    }

    return total;
}


void delAll(listinduk &L) {
    address P = L.first;

    while (P != Nil) {
        address nextP = P->next;

        address_anak A = P->lanak.first;

        while (A != Nil) {
            address_anak nextA = A->next;
            dealokasiAnak(A);
            A = nextA;
        }

        dealokasi(P);
        P = nextP;
    }

    L.first = Nil;
    L.last = Nil;
}
