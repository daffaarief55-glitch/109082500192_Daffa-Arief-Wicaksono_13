# <h1 align="center">Laporan Praktikum Modul 13 - Multi Linked List</h1>
<p align="center">Muhammad Dhimas Hafizh Fathurrahman - 2311102151</p>

## Dasar Teori

### A. Multi Linked List

#### 1. Pengertian Multi Linked List

Multi Linked List merupakan struktur data yang menghubungkan beberapa list dalam satu susunan. Struktur ini umumnya memiliki list induk dan list anak. Setiap elemen pada list induk dapat memiliki satu list anak yang berisi beberapa data terkait. Dengan susunan seperti ini, data dapat dikelompokkan berdasarkan hubungan tertentu, bukan hanya disimpan dalam satu rangkaian node [1].

Contohnya adalah data pegawai dan data anak. List pegawai berperan sebagai list induk, sedangkan data anak ditempatkan pada list yang dimiliki oleh masing-masing pegawai. Satu pegawai dapat memiliki beberapa data anak, sementara pegawai lain dapat memiliki jumlah anak yang berbeda atau bahkan tidak memiliki anak sama sekali [1].

#### 2. Struktur List Induk dan List Anak

List induk menyimpan informasi utama dan pointer yang menghubungkannya dengan elemen induk lain. Selain itu, setiap node induk mempunyai sebuah list anak. Pada implementasi Modul 13, node induk dan node anak menggunakan pointer `next` serta `prev`, sehingga hubungan antarnode dapat ditelusuri dari dua arah. List induk dan list anak masing-masing memiliki penanda `first` dan `last` untuk mengetahui elemen pertama dan terakhir [1].

Pemisahan dua list tersebut membuat proses pengelolaan data lebih teratur. Ketika akan menambahkan atau menghapus data anak, program harus menemukan induknya terlebih dahulu. Setelah induk ditemukan, operasi dilakukan pada list anak milik induk tersebut [1].

#### 3. Pointer dan Alokasi Memori

Setiap node menyimpan informasi dan alamat node lain. Alamat tersebut dikelola menggunakan pointer. Dalam C++, node dapat dibuat secara dinamis menggunakan `new`, sedangkan memori yang sudah tidak digunakan dikembalikan dengan `delete`. Penggunaan alokasi dinamis memungkinkan jumlah elemen bertambah atau berkurang selama program berjalan [2][3].

Pada Multi Linked List, alokasi dilakukan secara terpisah untuk node induk dan node anak. Saat sebuah induk dihapus, seluruh node anak yang berada di bawahnya juga perlu dihapus. Jika hanya node induk yang dihapus, alamat list anak akan terputus dan memori yang digunakan anak-anaknya berisiko tidak dapat dibebaskan kembali [1].

### B. Operasi Linked List

#### 1. Insert

Insert adalah proses menambahkan node ke dalam list. Pada list induk, penambahan dapat dilakukan di awal, di akhir, atau setelah node tertentu. Cara kerjanya mengikuti prinsip Doubly Linked List, yaitu memperbarui pointer `next` dan `prev` dari node yang terlibat. Pada list anak, prosesnya sama, tetapi program harus memastikan list anak yang dipilih merupakan milik induk yang benar [1].

#### 2. Delete dan Pencarian

Delete merupakan proses melepaskan node dari rangkaian list. Penghapusan dapat dilakukan pada node pertama, node terakhir, node setelah posisi tertentu, atau node berdasarkan nilai informasinya. Setelah hubungan pointer diperbaiki, memori node yang sudah tidak digunakan perlu dibebaskan. Penghapusan node induk memiliki perlakuan khusus karena semua node anak yang terhubung dengannya harus ikut dihapus [1][2].

Pencarian dilakukan dengan menelusuri node dari awal list sampai data yang dicari ditemukan atau sampai akhir list tercapai. Pada Multi Linked List, pencarian dapat dilakukan pada list induk maupun list anak. Fungsi pencarian biasanya mengembalikan alamat node jika data ditemukan dan `Nil` jika data tidak tersedia [1].

#### 3. Circular Linked List

Circular Linked List merupakan list yang node terakhirnya menunjuk kembali ke node pertama. Karena hubungan tersebut membentuk lingkaran, penelusuran tidak dapat menggunakan kondisi `next == Nil` sebagai penanda akhir. Program perlu menghentikan penelusuran ketika pointer kembali ke `First`. Pada latihan Modul 13, data yang disimpan berupa nama, NIM, jenis kelamin, dan IPK mahasiswa. Pencarian elemen dilakukan berdasarkan NIM [1].

**Catatan pembacaan modul:** Pada bagian latihan terakhir, struktur `ElmList` yang ditampilkan hanya memiliki pointer `next`, sedangkan diagram menunjukkan node terakhir kembali ke `First`. Walaupun terdapat satu kalimat yang menyebut Doubly Linked List, implementasi pada laporan ini mengikuti definisi ADT dan diagram tersebut, yaitu Circular Singly Linked List. Dengan demikian, struktur program tetap sesuai dengan field yang benar-benar dicantumkan pada modul [1].

## Guided

Pada bagian guided, program yang digunakan adalah simulasi pengelolaan menu restoran dengan menerapkan konsep **Multi Linked List**. List induk menyimpan kategori makanan, sedangkan setiap kategori mempunyai list anak yang berisi daftar makanan atau minuman. Kedua jenis node menggunakan pointer `next` dan `prev`, sehingga penyisipan serta penghapusan dapat dilakukan dari beberapa posisi.

### 1. Deklarasi Struktur Data pada File `mll.h`

```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

**Penjelasan:** File `mll.h` berisi deklarasi struktur dan fungsi yang akan digunakan pada program. Struktur `DataMakanan` menyimpan ID makanan, nama makanan, dan harga. Sementara itu, `KategoriMakanan` menyimpan ID serta nama kategori. Struktur `nodeParent` digunakan sebagai elemen induk yang menyimpan data kategori dan memiliki list anak melalui `L_Anak`. Struktur `nodeChild` menyimpan data makanan yang berada di dalam kategori tersebut.

Pointer `first` dan `last` pada `listInduk` maupun `listAnak` digunakan untuk menandai elemen pertama dan terakhir. Setiap node juga mempunyai pointer `next` dan `prev` untuk menghubungkan node sebelumnya dan sesudahnya. Di bagian akhir file terdapat prototype fungsi, seperti pembuatan list, alokasi memori, insert, delete, pencarian, update, dan menampilkan isi list. Deklarasi ini membuat fungsi dapat dipanggil dari file program lain.

### 2. Implementasi Fungsi pada File `mll.cpp`

```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

**Penjelasan:** File `mll.cpp` berisi implementasi dari fungsi-fungsi yang telah dideklarasikan di `mll.h`. Fungsi `isEmptyInduk()` dan `isEmptyAnak()` memeriksa apakah list masih kosong, sedangkan `createListInduk()` dan `createListAnak()` mengatur pointer `first` dan `last` menjadi `NULL` saat list dibuat.

Fungsi `alokasiNodeParent()` digunakan untuk membuat node kategori, kemudian menginisialisasi list anak yang dimiliki kategori tersebut. Fungsi `alokasiNodeChild()` membuat node makanan yang berisi ID, nama, dan harga. Sebaliknya, fungsi `dealokasiNodeParent()` dan `dealokasiNodeChild()` menghapus node dari memori ketika sudah tidak digunakan.

Operasi pada parent meliputi `insertFirstParent()`, `insertLastParent()`, dan `insertAfterParent()`. Ketiganya menambahkan kategori pada posisi yang berbeda dengan menyesuaikan pointer. Fungsi `deleteFirstParent()`, `deleteLastParent()`, dan `deleteAfterParent()` digunakan untuk menghapus kategori. Ketika parent dihapus, fungsi `hapusListAnak()` dipanggil terlebih dahulu agar seluruh makanan yang berada di bawah kategori tersebut ikut dihapus.

Operasi child mempunyai cara kerja yang hampir sama, tetapi dilakukan pada list anak milik kategori tertentu. Fungsi pencarian `findParentByID()` mencari kategori berdasarkan ID kategori, sedangkan `findChildByID()` menelusuri kategori beserta daftar makanan di dalamnya. Fungsi update digunakan untuk mengubah nama kategori atau nama dan harga makanan berdasarkan ID. Terakhir, fungsi `printStrukturMLL()`, `printListInduk()`, dan `printListAnak()` menampilkan data yang tersimpan dalam list.

### 3. Pengujian Program pada File `main.cpp`

```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```

**Penjelasan:** File `main.cpp` merupakan program utama yang memanggil fungsi-fungsi dari `mll.h` dan `mll.cpp`. Program dimulai dengan membuat list induk kosong melalui `createListInduk()`. Setelah itu, dibuat tiga kategori, yaitu Makanan Berat dengan ID K01, Minuman dengan ID K02, dan Dessert dengan ID K03. Kategori tersebut dimasukkan menggunakan operasi `insertFirstParent()`, `insertAfterParent()`, dan `insertLastParent()`.

Selanjutnya, program menambahkan beberapa menu sebagai child. Kategori Makanan Berat berisi Nasi Goreng Spesial dan Ayam Bakar Madu. Kategori Minuman berisi Es Teh Manis dan Jus Alpukat, sedangkan kategori Dessert berisi Puding Coklat. Penambahan menu dilakukan menggunakan `insertFirstChild()` atau `insertLastChild()` sesuai posisi yang ingin digunakan.

Setelah data awal ditampilkan, program menguji proses pencarian kategori K02 dan makanan M01. Program juga mencoba mencari ID X99 untuk memastikan pesan ditampilkan ketika data tidak ditemukan. Pada tahap update, nama kategori Dessert diubah menjadi Makanan Penutup. Data makanan dengan ID M01 juga diubah dari Nasi Goreng Spesial menjadi Nasgor Gila, dengan harga yang berubah dari 25000 menjadi 28000.

Tahap terakhir adalah penghapusan data. Fungsi `deleteFirstChild()` menghapus menu pertama pada kategori Minuman, yaitu Jus Alpukat dengan ID D02. Kemudian, `deleteLastParent()` menghapus kategori terakhir, yaitu K03, sekaligus seluruh menu yang masih terhubung dengannya. Program menampilkan kembali struktur menu untuk memperlihatkan perubahan setelah proses penghapusan.

Dari pengujian tersebut, terlihat bahwa satu node parent dapat memiliki beberapa node child. Operasi pencarian dan update dapat dilakukan berdasarkan ID, sedangkan penghapusan parent juga harus memperhatikan keberadaan child agar tidak meninggalkan data yang tidak lagi terhubung. Pada kode utama yang diberikan, fungsi `hapusListInduk(L)` belum dipanggil sebelum `return 0`; pemanggilan fungsi tersebut setelah tampilan akhir dapat ditambahkan untuk membebaskan seluruh node yang masih tersimpan di memori.

## Unguided

### 1. Implementasi ADT Multi Linked List

**Soal:** Berdasarkan file `multilist.h` pada modul, buat implementasi seluruh fungsi pada `multilist.cpp`, kemudian buat `main.cpp` untuk memanggil dan menguji fungsi-fungsi tersebut.

**Catatan penyesuaian kode:** Pada potongan ADT di modul terdapat beberapa penulisan yang tidak konsisten. Field informasi pada node induk ditulis menggunakan `infotypeanak`, padahal tipe data induk sudah didefinisikan sebagai `infotypeinduk`. Selain itu, prototype `printInfo()` dan `nbList()` menggunakan nama tipe `list` yang belum dideklarasikan. Pada implementasi ini, field induk menggunakan `infotypeinduk` dan ditambahkan alias `list = listinduk` agar program dapat dikompilasi. Parameter `X` pada `findBeforeAnak()` tetap dipertahankan sesuai prototype modul, tetapi tidak digunakan karena struktur list anak tidak menyimpan identitas induknya.

#### File `multilist.h`

```C++
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>

#define Nil nullptr

using infotypeanak = int;
using infotypeinduk = int;

typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

// Alias ini dipakai karena pada modul beberapa prototype menuliskan "list".
using list = listinduk;

bool ListEmpty(listinduk L);
bool ListEmptyAnak(listanak L);
void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk X);
address_anak alokasiAnak(infotypeanak X);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
bool fFindElm(listinduk L, address P);
bool fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

void printInfo(list L);
int nbList(list L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);
void delAll(listinduk &L);

#endif
```

#### File `multilist.cpp`

```C++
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
        if (P->info == X) return P;
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil) {
        if (P->info == X) return P;
        P = P->next;
    }
    return Nil;
}

bool fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) return true;
        Q = Q->next;
    }
    return false;
}

bool fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q == P) return true;
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (P == Nil || L.first == Nil || L.first == P) return Nil;
    address Q = L.first;
    while (Q != Nil && Q->next != P) Q = Q->next;
    return (Q != Nil) ? Q : Nil;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    // Parameter X dipertahankan agar sesuai prototype pada modul.
    // List anak tidak menyimpan informasi induk, sehingga pencarian dilakukan
    // berdasarkan alamat node P.
    (void)X;
    if (P == Nil || Lanak.first == Nil || Lanak.first == P) return Nil;
    address_anak Q = Lanak.first;
    while (Q != Nil && Q->next != P) Q = Q->next;
    return (Q != Nil) ? Q : Nil;
}

void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;
    P->prev = Nil;
    P->next = L.first;
    if (L.first != Nil) L.first->prev = P;
    else L.last = P;
    L.first = P;
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil || !fFindElm(L, Prec)) return;
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next != Nil) Prec->next->prev = P;
    else L.last = P;
    Prec->next = P;
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) return;
    P->next = Nil;
    P->prev = L.last;
    if (L.last != Nil) L.last->next = P;
    else L.first = P;
    L.last = P;
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    P->prev = Nil;
    P->next = L.first;
    if (L.first != Nil) L.first->prev = P;
    else L.last = P;
    L.first = P;
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P == Nil || Prec == Nil || !fFindElmanak(L, Prec)) return;
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next != Nil) Prec->next->prev = P;
    else L.last = P;
    Prec->next = P;
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    P->next = Nil;
    P->prev = L.last;
    if (L.last != Nil) L.last->next = P;
    else L.first = P;
    L.last = P;
}

void delFirst(listinduk &L, address &P) {
    P = L.first;
    if (P == Nil) return;
    L.first = P->next;
    if (L.first != Nil) L.first->prev = Nil;
    else L.last = Nil;
    P->next = Nil;
    P->prev = Nil;
}

void delLast(listinduk &L, address &P) {
    P = L.last;
    if (P == Nil) return;
    L.last = P->prev;
    if (L.last != Nil) L.last->next = Nil;
    else L.first = Nil;
    P->next = Nil;
    P->prev = Nil;
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;
    if (Prec == Nil || !fFindElm(L, Prec) || Prec->next == Nil) return;
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != Nil) P->next->prev = Prec;
    else L.last = Prec;
    P->next = Nil;
    P->prev = Nil;
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) return;

    // Semua elemen anak milik induk ikut dihapus agar tidak menyisakan memori.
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
    if (L.first != Nil) L.first->prev = Nil;
    else L.last = Nil;
    P->next = Nil;
    P->prev = Nil;
}

void delLastAnak(listanak &L, address_anak &P) {
    P = L.last;
    if (P == Nil) return;
    L.last = P->prev;
    if (L.last != Nil) L.last->next = Nil;
    else L.first = Nil;
    P->next = Nil;
    P->prev = Nil;
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    P = Nil;
    if (Prec == Nil || !fFindElmanak(L, Prec) || Prec->next == Nil) return;
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != Nil) P->next->prev = Prec;
    else L.last = Prec;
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
        std::cout << "List induk masih kosong.\n";
        return;
    }
    address P = L.first;
    while (P != Nil) {
        std::cout << "Induk " << P->info << ": ";
        if (ListEmptyAnak(P->lanak)) {
            std::cout << "belum memiliki anak";
        } else {
            address_anak A = P->lanak.first;
            while (A != Nil) {
                std::cout << A->info;
                if (A->next != Nil) std::cout << " -> ";
                A = A->next;
            }
        }
        std::cout << '\n';
        P = P->next;
    }
}

int nbList(list L) {
    int total = 0;
    address P = L.first;
    while (P != Nil) {
        ++total;
        P = P->next;
    }
    return total;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        std::cout << "List anak masih kosong.\n";
        return;
    }
    address_anak P = Lanak.first;
    while (P != Nil) {
        std::cout << P->info;
        if (P->next != Nil) std::cout << " -> ";
        P = P->next;
    }
    std::cout << '\n';
}

int nbListAnak(listanak Lanak) {
    int total = 0;
    address_anak P = Lanak.first;
    while (P != Nil) {
        ++total;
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
```

#### File `main_multilist.cpp`

```C++
#include <iostream>
#include "multilist.h"

using namespace std;

int main() {
    listinduk L;
    CreateList(L);

    // Membuat tiga elemen induk.
    address I1 = alokasi(101);
    address I2 = alokasi(102);
    address I3 = alokasi(103);
    insertFirst(L, I1);
    insertLast(L, I2);
    insertAfter(L, I3, I1);

    // Menambahkan elemen anak pada induk 101.
    address induk101 = findElm(L, 101);
    insertFirstAnak(induk101->lanak, alokasiAnak(1001));
    insertLastAnak(induk101->lanak, alokasiAnak(1003));
    address_anak anak1001 = findElm(induk101->lanak, 1001);
    insertAfterAnak(induk101->lanak, alokasiAnak(1002), anak1001);

    // Menambahkan elemen anak pada induk 102.
    address induk102 = findElm(L, 102);
    insertLastAnak(induk102->lanak, alokasiAnak(2001));
    insertLastAnak(induk102->lanak, alokasiAnak(2002));

    cout << "=== DATA MULTI LINKED LIST AWAL ===\n";
    printInfo(L);
    cout << "Jumlah induk: " << nbList(L) << '\n';
    cout << "Jumlah anak pada induk 101: " << nbListAnak(induk101->lanak) << "\n\n";

    // Menghapus anak 1002 dari induk 101.
    delPAnak(induk101->lanak, 1002);
    cout << "=== SETELAH ANAK 1002 DIHAPUS ===\n";
    printInfo(L);

    // Menghapus induk 102. Anak-anaknya ikut dihapus.
    delP(L, 102);
    cout << "\n=== SETELAH INDUK 102 DIHAPUS ===\n";
    printInfo(L);
    cout << "Jumlah induk tersisa: " << nbList(L) << '\n';

    // Mengosongkan seluruh list dan membebaskan memori.
    delAll(L);
    cout << "\nList setelah delAll: ";
    cout << (ListEmpty(L) ? "kosong" : "tidak kosong") << '\n';
    return 0;
}
```

### Output Unguided 1

**Output 1 – Penambahan data induk dan anak**

```text
=== DATA MULTI LINKED LIST AWAL ===
Induk 101: 1001 -> 1002 -> 1003
Induk 103: belum memiliki anak
Induk 102: 2001 -> 2002
Jumlah induk: 3
Jumlah anak pada induk 101: 3
```

**Output 2 – Penghapusan elemen anak, induk, dan seluruh list**

```text
=== SETELAH ANAK 1002 DIHAPUS ===
Induk 101: 1001 -> 1003
Induk 103: belum memiliki anak
Induk 102: 2001 -> 2002

=== SETELAH INDUK 102 DIHAPUS ===
Induk 101: 1001 -> 1003
Induk 103: belum memiliki anak
Jumlah induk tersisa: 2

List setelah delAll: kosong
```

**Penjelasan:** Program membuat tiga elemen induk dengan nilai 101, 103, dan 102. Induk 101 memiliki tiga elemen anak, sedangkan induk 102 memiliki dua elemen anak. Hasil tersebut memperlihatkan bahwa setiap induk dapat mempunyai daftar anak sendiri. Setelah data awal ditampilkan, anak bernilai 1002 dihapus dari induk 101. Selanjutnya, induk 102 dihapus dan seluruh anak yang dimilikinya ikut dibebaskan. Terakhir, `delAll()` menghapus semua elemen yang tersisa sehingga list kembali kosong.

### 2. Implementasi ADT Circular Linked List Data Mahasiswa

**Soal:** Buat ADT dengan informasi mahasiswa berupa nama, NIM, jenis kelamin, dan IPK. Implementasikan operasi pembuatan list, alokasi, dealokasi, insert first/after/last, delete first/after/last, pencarian, dan penampilan data. Fungsi `findElm()` harus mencari berdasarkan NIM.

#### File `circularlist.h`

```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <string>
#include <iostream>

#define Nil nullptr

struct infotype {
    std::string nama;
    std::string nim;
    char jenis_kelamin;
    float ipk;
};

struct ElmList;
using address = ElmList*;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

void CreateList(List &L);
inline void createList(List &L) { CreateList(L); }
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif
```

#### File `circularlist.cpp`

```C++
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
    delete P;
    P = Nil;
}

bool isMember(List L, address target) {
    if (L.First == Nil || target == Nil) return false;
    address P = L.First;
    do {
        if (P == target) return true;
        P = P->next;
    } while (P != L.First);
    return false;
}

address lastElement(List L) {
    if (L.First == Nil) return Nil;
    address P = L.First;
    while (P->next != L.First) P = P->next;
    return P;
}

void insertFirst(List &L, address P) {
    if (P == Nil) return;
    if (L.First == Nil) {
        P->next = P;
        L.First = P;
        return;
    }
    address Last = lastElement(L);
    P->next = L.First;
    Last->next = P;
    L.First = P;
}

void insertAfter(List &L, address Prec, address P) {
    if (P == Nil || !isMember(L, Prec)) return;
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P) {
    if (P == Nil) return;
    if (L.First == Nil) {
        P->next = P;
        L.First = P;
        return;
    }
    address Last = lastElement(L);
    P->next = L.First;
    Last->next = P;
}

void deleteFirst(List &L, address &P) {
    P = L.First;
    if (P == Nil) return;
    if (P->next == P) {
        L.First = Nil;
    } else {
        address Last = lastElement(L);
        L.First = P->next;
        Last->next = L.First;
    }
    P->next = Nil;
}

void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;
    if (!isMember(L, Prec)) return;
    address Target = Prec->next;

    // Pada list satu elemen, successor Prec adalah Prec itu sendiri.
    if (Target == Prec) {
        L.First = Nil;
        P = Target;
        P->next = Nil;
        return;
    }

    Prec->next = Target->next;
    if (Target == L.First) L.First = Target->next;
    Target->next = Nil;
    P = Target;
}

void deleteLast(List &L, address &P) {
    P = Nil;
    if (L.First == Nil) return;
    address Last = lastElement(L);
    if (Last == L.First) {
        P = Last;
        L.First = Nil;
        P->next = Nil;
        return;
    }
    address Prec = L.First;
    while (Prec->next != Last) Prec = Prec->next;
    Prec->next = L.First;
    Last->next = Nil;
    P = Last;
}

address findElm(List L, infotype x) {
    if (L.First == Nil) return Nil;
    address P = L.First;
    do {
        if (P->info.nim == x.nim) return P;
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        std::cout << "List mahasiswa kosong.\n";
        return;
    }
    address P = L.First;
    do {
        std::cout << "Nama : " << P->info.nama << '\n';
        std::cout << "NIM  : " << P->info.nim << '\n';
        std::cout << "JK   : " << P->info.jenis_kelamin << '\n';
        std::cout << "IPK  : " << P->info.ipk << "\n\n";
        P = P->next;
    } while (P != L.First);
}
```

#### File `main_circularlist.cpp`

```C++
#include <iostream>
#include "circularlist.h"

using namespace std;

address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    infotype x;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    return alokasi(x);
}

int main() {
    List L;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout << "Coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.00);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);

    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.30);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.50);
    insertAfter(L, P1, P2);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.30);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.40);
    insertAfter(L, P1, P2);

    cout << "\n=== DATA MAHASISWA ===\n";
    printInfo(L);

    // Pengujian pencarian berdasarkan NIM.
    x.nim = "05";
    P1 = findElm(L, x);
    cout << "Pencarian NIM 05: ";
    if (P1 != Nil) cout << P1->info.nama << " ditemukan.\n";
    else cout << "data tidak ditemukan.\n";

    // Menguji deleteAfter: data setelah Bobi (NIM 02), yaitu Hilmi, dihapus.
    x.nim = "02";
    P1 = findElm(L, x);
    deleteAfter(L, P1, P2);
    cout << "\n=== SETELAH DELETE AFTER BOBI ===\n";
    printInfo(L);
    dealokasi(P2);

    // Menguji deleteFirst.
    deleteFirst(L, P1);
    cout << "=== SETELAH DELETE FIRST ===\n";
    printInfo(L);
    dealokasi(P1);

    // Menguji deleteLast.
    deleteLast(L, P1);
    cout << "=== SETELAH DELETE LAST ===\n";
    printInfo(L);
    dealokasi(P1);

    // Mengosongkan sisa list dengan tetap membebaskan memori setiap node.
    while (L.First != Nil) {
        deleteFirst(L, P1);
        dealokasi(P1);
    }
    cout << "List setelah seluruh data dihapus: kosong\n";
    return 0;
}
```

### Output Unguided 2

**Output 1 – Hasil insert dan pencarian data mahasiswa**

```text
Coba insert first, last, dan after

=== DATA MAHASISWA ===
Nama : Ali
NIM  : 01
JK   : l
IPK  : 3.3

Nama : Bobi
NIM  : 02
JK   : l
IPK  : 3.71

Nama : Hilmi
NIM  : 08
JK   : p
IPK  : 3.3

Nama : Danu
NIM  : 04
JK   : l
IPK  : 4

Nama : Eli
NIM  : 05
JK   : p
IPK  : 3.4

Nama : Fahmi
NIM  : 06
JK   : l
IPK  : 3.45

Nama : Gita
NIM  : 07
JK   : p
IPK  : 3.75

Nama : Cindi
NIM  : 03
JK   : p
IPK  : 3.5

Pencarian NIM 05: Eli ditemukan.
```

**Output 2 – Hasil operasi delete**

```text
=== SETELAH DELETE AFTER BOBI ===
Nama : Ali
NIM  : 01
JK   : l
IPK  : 3.3

Nama : Bobi
NIM  : 02
JK   : l
IPK  : 3.71

Nama : Danu
NIM  : 04
JK   : l
IPK  : 4

Nama : Eli
NIM  : 05
JK   : p
IPK  : 3.4

Nama : Fahmi
NIM  : 06
JK   : l
IPK  : 3.45

Nama : Gita
NIM  : 07
JK   : p
IPK  : 3.75

Nama : Cindi
NIM  : 03
JK   : p
IPK  : 3.5

=== SETELAH DELETE FIRST ===
Nama : Bobi
NIM  : 02
JK   : l
IPK  : 3.71

Nama : Danu
NIM  : 04
JK   : l
IPK  : 4

Nama : Eli
NIM  : 05
JK   : p
IPK  : 3.4

Nama : Fahmi
NIM  : 06
JK   : l
IPK  : 3.45

Nama : Gita
NIM  : 07
JK   : p
IPK  : 3.75

Nama : Cindi
NIM  : 03
JK   : p
IPK  : 3.5

=== SETELAH DELETE LAST ===
Nama : Bobi
NIM  : 02
JK   : l
IPK  : 3.71

Nama : Danu
NIM  : 04
JK   : l
IPK  : 4

Nama : Eli
NIM  : 05
JK   : p
IPK  : 3.4

Nama : Fahmi
NIM  : 06
JK   : l
IPK  : 3.45

Nama : Gita
NIM  : 07
JK   : p
IPK  : 3.75

List setelah seluruh data dihapus: kosong
```

**Penjelasan:** Program memasukkan data mahasiswa menggunakan operasi `insertFirst()`, `insertLast()`, dan `insertAfter()`. Urutan data berubah sesuai posisi penyisipan. Fungsi `findElm()` mencari mahasiswa berdasarkan NIM; pada pengujian, NIM 05 berhasil menemukan Eli. Setelah itu, program menguji `deleteAfter()`, `deleteFirst()`, dan `deleteLast()`. Setiap node yang dilepas dari list kemudian dibebaskan menggunakan `dealokasi()`. Pada Circular Linked List, pointer node terakhir tetap diarahkan ke `First` selama list masih berisi data. Ketika semua data dihapus, `First` kembali bernilai `Nil`.

## Kesimpulan

Berdasarkan praktikum Modul 13, Multi Linked List digunakan untuk mengelola beberapa list yang saling berhubungan melalui struktur induk dan anak. Setiap induk dapat mempunyai list anak masing-masing, sehingga data yang memiliki hubungan dapat disimpan secara terpisah tetapi tetap terhubung. Operasi insert, delete, pencarian, dan penelusuran harus memperhatikan perubahan pointer agar susunan list tidak terputus.

Pada proses penghapusan, node yang sudah tidak digunakan perlu dilepaskan dan memorinya dibebaskan. Hal ini semakin penting ketika sebuah induk memiliki beberapa anak, karena penghapusan induk harus disertai penghapusan seluruh anaknya. Praktikum juga memperlihatkan Circular Linked List, yaitu list yang node terakhirnya menunjuk kembali ke node pertama. Melalui implementasi dan pengujian program, konsep hubungan antarnode, penggunaan pointer, serta pengelolaan memori dinamis dapat dipahami secara langsung.

## Referensi

[1] Informatics Laboratory, School of Computing, Telkom University. (t.t.). *Modul 13: Multi Linked List*. Modul Praktikum Struktur Data, hlm. 92–101.

[2] Triase. (2020). *Diktat Edisi Revisi: Struktur Data*. Medan: Universitas Islam Negeri Sumatera Utara Medan.

[3] Indahyati, U., & Rahmawati, Y. (2020). *Buku Ajar Algoritma dan Pemrograman dalam Bahasa C++*. Sidoarjo: Umsida Press. https://doi.org/10.21070/2020/978-623-6833-67-4.
