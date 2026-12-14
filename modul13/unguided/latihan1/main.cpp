#include <iostream>
#include "multilist.h"

using namespace std;

int main() {
    listinduk L;
    CreateList(L);

    // Membuat tiga elemen induk
    address I1 = alokasi(101);
    address I2 = alokasi(102);
    address I3 = alokasi(103);

    insertFirst(L, I1);
    insertLast(L, I2);
    insertAfter(L, I3, I1);


    address induk101 = findElm(L, 101);

    insertFirstAnak(induk101->lanak, alokasiAnak(1001));
    insertLastAnak(induk101->lanak, alokasiAnak(1003));

    address_anak anak1001 = findElm(induk101->lanak, 1001);

    insertAfterAnak(
        induk101->lanak,
        alokasiAnak(1002),
        anak1001
    );


    address induk102 = findElm(L, 102);

    insertLastAnak(induk102->lanak, alokasiAnak(2001));
    insertLastAnak(induk102->lanak, alokasiAnak(2002));

  
    cout << "=== DATA MULTI LINKED LIST AWAL ===" << endl;
    printInfo(L);

    cout << "Jumlah induk: " << nbList(L) << endl;

    cout << "Jumlah anak pada induk 101: "
         << nbListAnak(induk101->lanak) << endl;


    delPAnak(induk101->lanak, 1002);

    cout << endl;
    cout << "=== SETELAH ANAK 1002 DIHAPUS ===" << endl;
    printInfo(L);

  
    delP(L, 102);

    cout << endl;
    cout << "=== SETELAH INDUK 102 DIHAPUS ===" << endl;
    printInfo(L);

    cout << "Jumlah induk tersisa: "
         << nbList(L) << endl;

 
    delAll(L);

    cout << endl;
    cout << "List setelah delAll: ";

    if (ListEmpty(L)) {
        cout << "kosong" << endl;
    } else {
        cout << "tidak kosong" << endl;
    }

    return 0;
}
