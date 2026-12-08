# <h1 align="center">Laporan Praktikum Modul 10 - TREE (Bagian Pertama)</h1>

<p align="center">Muhammad Rozi Lazuardi - 109082500188</p>

## Dasar Teori

Rekursif dan Binary Search Tree (BST) membantu mengelola serta menelusuri data hirarkis secara terstruktur dan efisien.

### A. Fungsi Rekursif<br/>

Rekursif adalah teknik pemrograman ketika suatu fungsi memanggil dirinya sendiri hingga mencapai kondisi berhenti tertentu.

#### 1. Base Case (Kondisi Berhenti)

Kondisi khusus untuk menghentikan pemanggilan rekursif agar tidak terjadi perulangan tanpa batas atau stack overflow.

#### 2. Recursive Case (Pemanggilan Diri Sendiri)

Bagian fungsi yang memanggil dirinya sendiri dengan parameter yang diperbarui menuju base case.

#### 3. Efisiensi dan Penggunaan Rekursif

Kode menjadi lebih ringkas dan mudah dibaca, tetapi membutuhkan memori stack serta waktu tambahan untuk mengelola activation record.

### B. Tree dan Binary Search Tree (BST)<br/>

Tree adalah struktur data non-linier berhirarki dengan satu root, sedangkan BST adalah binary tree dengan aturan left child lebih kecil dan right child lebih besar dari parent.

#### 1. Operasi Dasar Binary Search Tree (Insert, Search, dan Delete)

Insert menyisipkan node baru sesuai urutan kiri/kanan, search menelusuri cabang berdasarkan perbandingan nilai, dan delete menghapus node leaf, beranak satu, atau beranak dua sambil menjaga sifat BST.

#### 2. Traversal pada Binary Tree

Metode kunjungan seluruh node meliputi pre-order (root, kiri, kanan), in-order (kiri, root, kanan—menghasilkan data terurut pada BST), dan post-order (kiri, kanan, root).

#### 3. Karakteristik Struktural Tree (Size, Height, Most-Left, dan Most-Right)

Size menyatakan jumlah node, height menyatakan kedalaman maksimum pohon, most-left adalah node paling kiri (terkecil di BST), dan most-right adalah node paling kanan (terbesar di BST).

## Guided

### 1. Rekursif

```C++
main.cpp
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}

rekursif.cpp
#include "rekursif.h"

//Implementasi fungsi rekursif pangkat 2.
int pangkat_2(int x) {
    // Kondisi khusus (Base Case)
    if (x == 0) {
        return 1; // Pangkatan 0 adalah 1
    }
    // Pemanggilan fungsi itu sendiri (Recursive Case)
    else {
        return 2 * pangkat_2(x - 1); // Panggilan rekursif
    }
}
rekursif.h
#ifndef REKURSIF_H
#define REKURSIF_H

//Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif
```

Program tersebut merupakan implementasi fungsi rekursif untuk menghitung nilai pangkat dua ($2^x$) dalam bahasa C++ yang terbagi ke dalam tiga file, yaitu rekursif.h, rekursif.cpp, dan main.cpp. File rekursif.h berperan sebagai header yang dilengkapi include guard (#ifndef REKURSIF_H) untuk mendeklarasikan fungsi pangkat_2(int x). Implementasi fungsi tersebut berada pada file rekursif.cpp dengan menerapkan prinsip rekursif, yakni memiliki kondisi berhenti (base case) saat x == 0 yang mengembalikan nilai 1 ($2^0 = 1$), serta pemanggilan diri sendiri (recursive case) saat x > 0 melalui ekspresi 2 \* pangkat_2(x - 1). Terakhir, file main.cpp menjadi program utama yang meminta input nilai x dari pengguna, memeriksa agar nilai tidak negatif (x < 0), lalu memanggil pangkat_2(x) untuk menampilkan hasil perhitungan $2^x$ ke layar.

### 2. Tree

```C++
main.cpp
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}

bst.cpp
#ifndef REKURSIF_H
#define REKURSIF_H

//Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif

bst.h
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

Program tersebut merupakan rancangan aplikasi menu interaktif untuk mengelola Binary Search Tree (BST) dalam C++ melalui file bst.h, bst.cpp, dan main.cpp. File bst.h mendefinisikan struktur node BST dan mendeklarasikan operasi seperti insertNode, deleteNode, searchByData, traversal (preOrder, inOrder, postOrder), mostRight, mostLeft, size, height, serta deleteTree. File main.cpp menyediakan antarmuka menu do-while dan switch-case untuk memanggil operasi-operasi tersebut sesuai input pengguna, namun isi bst.cpp masih salah tempel kode pangkat_2 sehingga implementasi fungsi BST-nya belum tersedia.

## Unguided

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file “bstree.h”. Buatlah implementasi ADT Binary Search Tree pada file “bstree.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”. Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut. ➢ fungsi hitungJumlahNode( root:address ) : integer /_ fungsi mengembalikan integer banyak node yang ada di dalam BST_/ ➢ fungsi hitungTotalInfo( root:address, start:integer ) : integer /_ fungsi mengembalikan jumlah (total) info dari node-node yang ada di dalam BST_/ ➢ fungsi hitungKedalaman( root:address, start:integer ) : integer /_ fungsi rekursif mengembalikan integer kedalaman maksimal dari binary tree _/.Print tree secara pre-order dan post-order.

```C++
bstree.cpp
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    if (P != Nil) {
        P->info = x;
        P->left = Nil;
        P->right = Nil;
    }
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else {
        if (x < root->info) {
            insertNode(root->left, x);
        } else if (x > root->info) {
            insertNode(root->right, x);
        }
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void InOrder(address root) {
    if (root != Nil) {
        InOrder(root->left);
        cout << root->info << " - ";
        InOrder(root->right);
    }
}

void PreOrder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        PreOrder(root->left);
        PreOrder(root->right);
    }
}

void PostOrder(address root) {
    if (root != Nil) {
        PostOrder(root->left);
        PostOrder(root->right);
        cout << root->info << " - ";
    }
}

int hitungNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungNode(root->left) + hitungNode(root->right);
}

int hitungTotal(address root) {
    if (root == Nil) {
        return 0;
    }
    return root->info + hitungTotal(root->left) + hitungTotal(root->right);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    if (kiri > kanan) {
        return kiri;
    } else {
        return kanan;
    }
}

bstree.h
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void InOrder(address root);
void PreOrder(address root);
void PostOrder(address root);

int hitungNode(address root);
int hitungTotal(address root);
int hitungKedalaman(address root, int start);

#endif

main.cpp
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World!" << endl;
    address root = Nil;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    InOrder(root);
    cout << "\n";

    cout << "kedalaman   : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node : " << hitungNode(root) << endl;
    cout << "total       : " << hitungTotal(root) << endl;

    cout << "\nPre-Order   : ";
    PreOrder(root);
    cout << "\nPost-Order  : ";
    PostOrder(root);
    cout << endl;

    return 0;
}
```

### Output Unguided 1 :

##### Output

![Output Unguided](../OUTPUT/unguided.png)

Program ini mengimplementasikan struktur data Binary Search Tree (BST) secara rekursif berbasis linked list dalam bahasa C++ yang terbagi ke dalam tiga file. File bstree.h mendefinisikan struktur node dengan pointer left dan right serta mendeklarasikan seluruh fungsi dan prosedur BST, file bstree.cpp mengimplementasikan logika alokasi node, penyisipan data terurut tanpa duplikat (insertNode), pencarian (findNode), traversal (InOrder, PreOrder, PostOrder), serta perhitungan jumlah node, total nilai info, dan kedalaman tree, sedangkan file main.cpp menjalankan pengujian dengan memasukkan data angka lalu menampilkan hasil traversal beserta informasi kedalaman, jumlah node, dan total nilainya ke layar.

## Kesimpulan

Fungsi rekursif menyederhanakan penyelesaian masalah berpola melalui base case dan recursive case meski memakai memori stack tambahan, sedangkan Binary Search Tree (BST) memungkinkan penyimpanan, pencarian, penghapusan, traversal (pre-order, in-order, post-order), serta analisis properti pohon (size, height, most-left, most-right) secara terstruktur dan efisien[cite: 1, 2, 12, 13].

## Referensi

[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN.
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>...
