#include "circularlist.h"


void createList(List &L) {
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
        delete P;
        P = Nil;
    }
}


void insertFirst(List &L, address P) {
    if (P == Nil) return;

    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    } else {
        address Q = L.First;

        while (Q->next != L.First) {
            Q = Q->next;
        }

        P->next = L.First;
        Q->next = P;
        L.First = P;
    }
}


void insertAfter(List &L, address Prec, address P) {
    if (L.First == Nil || Prec == Nil || P == Nil) {
        return;
    }

    address Q = L.First;
    bool ditemukan = false;

    do {
        if (Q == Prec) {
            ditemukan = true;
            break;
        }
        Q = Q->next;
    } while (Q != L.First);

    if (ditemukan) {
        P->next = Prec->next;
        Prec->next = P;
    }
}


void insertLast(List &L, address P) {
    if (P == Nil) return;

    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    } else {
        address Q = L.First;

        while (Q->next != L.First) {
            Q = Q->next;
        }

        Q->next = P;
        P->next = L.First;
    }
}


void deleteFirst(List &L, address &P) {
    P = Nil;

    if (L.First == Nil) return;

    P = L.First;

    if (L.First->next == L.First) {
        L.First = Nil;
    } else {
        address Q = L.First;

        while (Q->next != L.First) {
            Q = Q->next;
        }

        L.First = L.First->next;
        Q->next = L.First;
    }

    P->next = Nil;
}


void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;

    if (L.First == Nil || Prec == Nil) return;

    address Q = L.First;
    bool ditemukan = false;

    do {
        if (Q == Prec) {
            ditemukan = true;
            break;
        }
        Q = Q->next;
    } while (Q != L.First);

    if (!ditemukan) return;

    P = Prec->next;

 
    if (P == Prec) {
        L.First = Nil;
    } else {
        Prec->next = P->next;

        if (P == L.First) {
            L.First = P->next;
        }
    }

    P->next = Nil;
}

void deleteLast(List &L, address &P) {
    P = Nil;

    if (L.First == Nil) return;

    if (L.First->next == L.First) {
        P = L.First;
        L.First = Nil;
    } else {
        address Q = L.First;

        while (Q->next->next != L.First) {
            Q = Q->next;
        }

        P = Q->next;
        Q->next = L.First;
    }

    P->next = Nil;
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }

    address P = L.First;

    do {
        if (P->info.nim == x.nim) {
            return P;
        }

        P = P->next;
    } while (P != L.First);

    return Nil;
}


void printInfo(List L) {
    if (L.First == Nil) {
        cout << "List kosong!" << endl;
        return;
    }

    address P = L.First;

    do {
        cout << "Nama : " << P->info.nama << endl;
        cout << "NIM  : " << P->info.nim << endl;
        cout << "JK   : " << P->info.jenis_kelamin << endl;
        cout << "IPK  : " << P->info.ipk << endl;
        cout << endl;

        P = P->next;
    } while (P != L.First);
}
