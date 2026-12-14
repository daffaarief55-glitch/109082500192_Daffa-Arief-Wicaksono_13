#include "mll.h"
#include <iostream>
#include <iomanip>

using namespace std;

bool isEmptyInduk(listInduk LInduk) {
    return LInduk.first == nullptr;
}

bool isEmptyAnak(listAnak LAnak) {
    return LAnak.first == nullptr;
}

void createListInduk(listInduk &LInduk) {
    LInduk.first = nullptr;
    LInduk.last = nullptr;
}

void createListAnak(listAnak &LAnak) {
    LAnak.first = nullptr;
    LAnak.last = nullptr;
}

NodeParent alokasiNodeParent(string idKategori, string namaKategori) {
    NodeParent P = new nodeParent;

    P->isidata.idKategori = idKategori;
    P->isidata.namaKategori = namaKategori;
    P->next = nullptr;
    P->prev = nullptr;
    createListAnak(P->L_Anak);

    return P;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga) {
    NodeChild P = new nodeChild;

    P->isidata.idMakanan = idMakanan;
    P->isidata.namaMakanan = namaMakanan;
    P->isidata.harga = harga;
    P->next = nullptr;
    P->prev = nullptr;

    return P;
}

void dealokasiNodeChild(NodeChild &nodeAnak) {
    delete nodeAnak;
    nodeAnak = nullptr;
}

void dealokasiNodeParent(NodeParent &nodeInduk) {
    delete nodeInduk;
    nodeInduk = nullptr;
}

void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent) {
    if (nodeBaruParent == nullptr) return;

    nodeBaruParent->prev = nullptr;
    nodeBaruParent->next = LInduk.first;

    if (LInduk.first != nullptr) {
        LInduk.first->prev = nodeBaruParent;
    } else {
        LInduk.last = nodeBaruParent;
    }

    LInduk.first = nodeBaruParent;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent) {
    if (nodeBaruParent == nullptr) return;

    nodeBaruParent->next = nullptr;
    nodeBaruParent->prev = LInduk.last;

    if (LInduk.last != nullptr) {
        LInduk.last->next = nodeBaruParent;
    } else {
        LInduk.first = nodeBaruParent;
    }

    LInduk.last = nodeBaruParent;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent) {
    if (nodeBaruParent == nullptr || nodePrevParent == nullptr) return;

    NodeParent P = LInduk.first;

    while (P != nullptr && P != nodePrevParent) {
        P = P->next;
    }

    if (P == nullptr) return;

    nodeBaruParent->next = nodePrevParent->next;
    nodeBaruParent->prev = nodePrevParent;

    if (nodePrevParent->next != nullptr) {
        nodePrevParent->next->prev = nodeBaruParent;
    } else {
        LInduk.last = nodeBaruParent;
    }

    nodePrevParent->next = nodeBaruParent;
}

void deleteFirstParent(listInduk &LInduk) {
    if (isEmptyInduk(LInduk)) return;

    NodeParent P = LInduk.first;
    LInduk.first = P->next;

    if (LInduk.first != nullptr) {
        LInduk.first->prev = nullptr;
    } else {
        LInduk.last = nullptr;
    }

    hapusListAnak(P->L_Anak);
    dealokasiNodeParent(P);
}

void deleteLastParent(listInduk &LInduk) {
    if (isEmptyInduk(LInduk)) return;

    NodeParent P = LInduk.last;
    LInduk.last = P->prev;

    if (LInduk.last != nullptr) {
        LInduk.last->next = nullptr;
    } else {
        LInduk.first = nullptr;
    }

    hapusListAnak(P->L_Anak);
    dealokasiNodeParent(P);
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev) {
    if (nodePrev == nullptr) return;

    NodeParent P = LInduk.first;

    while (P != nullptr && P != nodePrev) {
        P = P->next;
    }

    if (P == nullptr || nodePrev->next == nullptr) return;

    NodeParent Hapus = nodePrev->next;
    nodePrev->next = Hapus->next;

    if (Hapus->next != nullptr) {
        Hapus->next->prev = nodePrev;
    } else {
        LInduk.last = nodePrev;
    }

    hapusListAnak(Hapus->L_Anak);
    dealokasiNodeParent(Hapus);
}

void findParentByID(listInduk &LInduk, string IDCari) {
    NodeParent P = LInduk.first;

    while (P != nullptr) {
        if (P->isidata.idKategori == IDCari) {
            cout << "Kategori ditemukan!" << endl;
            cout << "ID Kategori   : " << P->isidata.idKategori << endl;
            cout << "Nama Kategori : " << P->isidata.namaKategori << endl;
            return;
        }

        P = P->next;
    }

    cout << "Kategori dengan ID " << IDCari << " tidak ditemukan." << endl;
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori) {
    NodeParent P = LInduk.first;

    while (P != nullptr) {
        if (P->isidata.idKategori == IDCari) {
            P->isidata.namaKategori = newNamaKategori;
            cout << "Data kategori berhasil diperbarui." << endl;
            return;
        }

        P = P->next;
    }

    cout << "Kategori tidak ditemukan." << endl;
}

void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild) {
    if (nodeBaruChild == nullptr) return;

    nodeBaruChild->prev = nullptr;
    nodeBaruChild->next = LAnak.first;

    if (LAnak.first != nullptr) {
        LAnak.first->prev = nodeBaruChild;
    } else {
        LAnak.last = nodeBaruChild;
    }

    LAnak.first = nodeBaruChild;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild) {
    if (nodeBaruChild == nullptr) return;

    nodeBaruChild->next = nullptr;
    nodeBaruChild->prev = LAnak.last;

    if (LAnak.last != nullptr) {
        LAnak.last->next = nodeBaruChild;
    } else {
        LAnak.first = nodeBaruChild;
    }

    LAnak.last = nodeBaruChild;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild) {
    if (nodeBaruChild == nullptr || nodePrevChild == nullptr) return;

    NodeChild P = LAnak.first;

    while (P != nullptr && P != nodePrevChild) {
        P = P->next;
    }

    if (P == nullptr) return;

    nodeBaruChild->next = nodePrevChild->next;
    nodeBaruChild->prev = nodePrevChild;

    if (nodePrevChild->next != nullptr) {
        nodePrevChild->next->prev = nodeBaruChild;
    } else {
        LAnak.last = nodeBaruChild;
    }

    nodePrevChild->next = nodeBaruChild;
}

void deleteFirstChild(listAnak &LAnak) {
    if (isEmptyAnak(LAnak)) return;

    NodeChild P = LAnak.first;
    LAnak.first = P->next;

    if (LAnak.first != nullptr) {
        LAnak.first->prev = nullptr;
    } else {
        LAnak.last = nullptr;
    }

    dealokasiNodeChild(P);
}

void deleteLastChild(listAnak &LAnak) {
    if (isEmptyAnak(LAnak)) return;

    NodeChild P = LAnak.last;
    LAnak.last = P->prev;

    if (LAnak.last != nullptr) {
        LAnak.last->next = nullptr;
    } else {
        LAnak.first = nullptr;
    }

    dealokasiNodeChild(P);
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev) {
    if (nodePrev == nullptr) return;

    NodeChild P = LAnak.first;

    while (P != nullptr && P != nodePrev) {
        P = P->next;
    }

    if (P == nullptr || nodePrev->next == nullptr) return;

    NodeChild Hapus = nodePrev->next;
    nodePrev->next = Hapus->next;

    if (Hapus->next != nullptr) {
        Hapus->next->prev = nodePrev;
    } else {
        LAnak.last = nodePrev;
    }

    dealokasiNodeChild(Hapus);
}

void findChildByID(listInduk &LInduk, string IDCari) {
    NodeParent P = LInduk.first;

    while (P != nullptr) {
        NodeChild Q = P->L_Anak.first;

        while (Q != nullptr) {
            if (Q->isidata.idMakanan == IDCari) {
                cout << "Menu makanan ditemukan!" << endl;
                cout << "ID Makanan   : " << Q->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << Q->isidata.namaMakanan << endl;
                cout << "Harga        : Rp" << Q->isidata.harga << endl;
                cout << "Kategori     : " << P->isidata.namaKategori << endl;
                return;
            }

            Q = Q->next;
        }

        P = P->next;
    }

    cout << "Makanan dengan ID " << IDCari << " tidak ditemukan." << endl;
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga) {
    NodeParent P = LInduk.first;

    while (P != nullptr) {
        NodeChild Q = P->L_Anak.first;

        while (Q != nullptr) {
            if (Q->isidata.idMakanan == IDCari) {
                Q->isidata.namaMakanan = newNamaMakanan;
                Q->isidata.harga = newHarga;
                cout << "Data makanan berhasil diperbarui." << endl;
                return;
            }

            Q = Q->next;
        }

        P = P->next;
    }

    cout << "Makanan tidak ditemukan." << endl;
}

void printStrukturMLL(listInduk &LInduk) {
    if (isEmptyInduk(LInduk)) {
        cout << "List masih kosong." << endl;
        return;
    }

    NodeParent P = LInduk.first;

    while (P != nullptr) {
        cout << "\nKategori: " << P->isidata.namaKategori;
        cout << " (" << P->isidata.idKategori << ")" << endl;

        NodeChild Q = P->L_Anak.first;

        if (Q == nullptr) {
            cout << "  Belum ada menu makanan." << endl;
        }

        while (Q != nullptr) {
            cout << "  ID       : " << Q->isidata.idMakanan << endl;
            cout << "  Makanan  : " << Q->isidata.namaMakanan << endl;
            cout << "  Harga    : Rp" << Q->isidata.harga << endl;

            Q = Q->next;
        }

        P = P->next;
    }
}

void printListInduk(listInduk &LInduk) {
    if (isEmptyInduk(LInduk)) {
        cout << "List kategori kosong." << endl;
        return;
    }

    NodeParent P = LInduk.first;

    while (P != nullptr) {
        cout << "ID Kategori   : " << P->isidata.idKategori << endl;
        cout << "Nama Kategori : " << P->isidata.namaKategori << endl;
        cout << "---------------------------" << endl;

        P = P->next;
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk) {
    if (nodeInduk == nullptr) {
        cout << "Kategori tidak ditemukan." << endl;
        return;
    }

    NodeParent P = LInduk.first;

    while (P != nullptr && P != nodeInduk) {
        P = P->next;
    }

    if (P == nullptr) {
        cout << "Kategori tidak terdaftar." << endl;
        return;
    }

    if (isEmptyAnak(nodeInduk->L_Anak)) {
        cout << "Belum ada menu makanan." << endl;
        return;
    }

    NodeChild Q = nodeInduk->L_Anak.first;

    while (Q != nullptr) {
        cout << "ID Makanan   : " << Q->isidata.idMakanan << endl;
        cout << "Nama Makanan : " << Q->isidata.namaMakanan << endl;
        cout << "Harga        : Rp" << Q->isidata.harga << endl;
        cout << "---------------------------" << endl;

        Q = Q->next;
    }
}

void hapusListAnak(listAnak &LAnak) {
    NodeChild P = LAnak.first;

    while (P != nullptr) {
        NodeChild Hapus = P;
        P = P->next;
        dealokasiNodeChild(Hapus);
    }

    LAnak.first = nullptr;
    LAnak.last = nullptr;
}

void hapusListInduk(listInduk &LInduk) {
    NodeParent P = LInduk.first;

    while (P != nullptr) {
        NodeParent Hapus = P;
        P = P->next;

        hapusListAnak(Hapus->L_Anak);
        dealokasiNodeParent(Hapus);
    }

    LInduk.first = nullptr;
    LInduk.last = nullptr;
}
