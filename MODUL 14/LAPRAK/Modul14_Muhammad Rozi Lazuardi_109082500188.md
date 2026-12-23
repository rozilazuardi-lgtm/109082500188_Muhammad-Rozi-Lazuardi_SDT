# <h1 align="center">Laporan Praktikum Modul 14 - Graph</h1>

<p align="center"Muhammad Rozi Lazuardi - 109082500188</p>

## Dasar Teori

Graph adalah struktur data yang merepresentasikan objek beserta hubungan antar objek tersebut[1]. Graph terdiri dari node (vertex) sebagai penyimpan data dan edge sebagai penghubung antar node. Graph dapat diimplementasikan menggunakan linked list sehingga hubungan antar node disimpan secara dinamis dengan bantuan pointer[1].

### A. Graph<br/>

Berdasarkan arah dan cara penyimpanannya, graph memiliki beberapa bentuk yang umum digunakan.

#### 1. Graph Berarah (Directed Graph)

Graph yang setiap edge-nya memiliki arah, sehingga hubungan dari node A ke B belum tentu berlaku dari B ke A.

#### 2. Graph Tidak Berarah (Undirected Graph)

Graph yang edge-nya tidak memiliki arah, sehingga hubungan antar node berlaku dua arah.

#### 3. Adjacency List

Representasi graph yang menyimpan daftar tetangga dari setiap node[2].

### B. Penelusuran Graph<br/>

Penelusuran graph adalah proses mengunjungi node pada graph secara sistematis. Dua metode yang umum digunakan adalah BFS dan DFS[3].

#### 1. Breadth First Search (BFS)

Metode yang menelusuri graph secara melebar, yaitu mengunjungi node pada tingkat yang sama sebelum berlanjut ke tingkat berikutnya[3].

#### 2. Depth First Search (DFS)

Metode yang menelusuri graph secara mendalam, yaitu mengikuti satu jalur hingga ujung sebelum kembali ke jalur lain[3].

#### 3. Queue dan Stack

BFS menggunakan queue dengan prinsip FIFO, sedangkan DFS menggunakan stack dengan prinsip LIFO atau rekursi.

## Guided

### 1. Graph

```C++
graph.h
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif

graph.cpp
#include "graph.h"
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}

main.cpp
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```

Program ini mengimplementasikan undirected graph dengan representasi adjacency list, di mana setiap node menyimpan data, status kunjungan, serta daftar edge ke node tetangganya. Program menyediakan operasi untuk menambah, mencari, menghubungkan, memutus, menghapus, dan menampilkan node.
Penelusuran graph dilakukan dengan Breadth First Search (BFS) menggunakan queue dan Depth First Search (DFS) menggunakan stack. Pada program utama, enam node (A sampai F) dihubungkan dengan delapan edge, lalu ditampilkan beserta hasil BFS dan DFS dari node A. Setelah node E dihapus, isi graph dan hasil penelusurannya ditampilkan kembali untuk melihat perubahannya.

## Unguided

### 1. Buatlah ADT Graph tidak berarah file “graph.h”. Buatlah implementasi ADT Graph pada file “graph.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”. Buatlah prosedur untuk menampilkanhasil penelusuran DFS. prosedur PrintDFS (Graph G, adrNode N). Buatlah prosedur untuk menampilkanhasil penelusuran DFS. prosedur PrintBFS (Graph G, adrNode N)

```C++
graph.h
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif

graph.cpp
#include "graph.h"
#include <queue>

void CreateGraph(Graph &G)
{
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X)
{
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL)
    {
        G.first = P;
    }
    else
    {
        adrNode Q = G.first;
        while (Q->Next != NULL)
        {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X)
{
    adrNode P = G.first;
    while (P != NULL && P->info != X)
    {
        P = P->Next;
    }
    return P;
}


static void InsertEdge(adrNode N, adrNode tujuan)
{
    adrEdge E = new ElmEdge;
    E->Node = tujuan;
    E->Next = NULL;

    if (N->firstEdge == NULL)
    {
        N->firstEdge = E;
    }
    else
    {
        adrEdge Q = N->firstEdge;
        while (Q->Next != NULL)
        {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2)
{
    if (N1 != NULL && N2 != NULL)
    {
        InsertEdge(N1, N2);
        InsertEdge(N2, N1);
    }
}

void PrintInfoGraph(Graph G)
{
    adrNode P = G.first;
    while (P != NULL)
    {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        while (E != NULL)
        {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph G)
{
    adrNode P = G.first;
    while (P != NULL)
    {
        P->visited = 0;
        P = P->Next;
    }
}

static void DFS(adrNode N)
{
    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != NULL)
    {
        if (E->Node->visited == 0)
        {
            DFS(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N)
{
    if (N == NULL)
        return;

    ResetVisited(G);
    DFS(N);
    cout << endl;
}

void PrintBFS(Graph G, adrNode N)
{
    if (N == NULL)
        return;

    ResetVisited(G);
    queue<adrNode> Q;
    Q.push(N);
    N->visited = 1;

    while (!Q.empty())
    {
        adrNode P = Q.front();
        Q.pop();
        cout << P->info << " ";

        adrEdge E = P->firstEdge;
        while (E != NULL)
        {
            if (E->Node->visited == 0)
            {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
            E = E->Next;
        }
    }
    cout << endl;
}

main.cpp
#include "graph.h"

int main()
{
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++)
    {
        InsertNode(G, c);
    }

    const char *edge[] = {"AB", "AC", "BD", "BE", "CF", "CG", "DH", "EH", "FH", "GH"};
    for (int i = 0; i < 10; i++)
    {
        ConnectNode(FindNode(G, edge[i][0]), FindNode(G, edge[i][1]));
    }

    cout << "=== ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);

    cout << "\nDFS : ";
    PrintDFS(G, FindNode(G, 'A'));

    cout << "BFS : ";
    PrintBFS(G, FindNode(G, 'A'));

    return 0;
}
```

### Output Unguided 1 :

##### Output

![Output Unguided](../OUTPUT/Cuplikan%20layar%202026-12-17%20143945.png)

Program ini mengimplementasikan undirected graph dengan representasi adjacency list menggunakan pointer, di mana setiap node menyimpan data, status kunjungan, dan daftar edge ke node tetangganya. Program dilengkapi operasi untuk menambah node, mencari node, menghubungkan dua node secara dua arah, serta menampilkan isi graph.
Penelusuran graph dilakukan dengan DFS secara rekursif, yaitu menelusuri satu jalur sedalam mungkin terlebih dahulu, dan BFS menggunakan queue, yaitu mengunjungi node per tingkat.
Pada program utama, delapan node (A sampai H) dihubungkan sesuai ilustrasi modul, lalu ditampilkan adjacency list beserta hasil penelusuran dari node A, yaitu DFS: A B D H E F C G dan BFS: A B C D E F G H.

## Kesimpulan

Graph merupakan struktur data yang terdiri atas node dan edge, yang berdasarkan arahnya dibedakan menjadi graph berarah dan tidak berarah. Graph dapat direpresentasikan dengan matriks ketetanggaan atau multi linked list yang bersifat dinamis, serta ditelusuri menggunakan Breadth First Search (BFS) dan Depth First Search (DFS). Pada graph berarah, topological sort digunakan untuk menyusun keterurutan parsial menjadi urutan linear.
Dari materi ini, ADT graph tidak berarah berhasil diimplementasikan dengan pointer dalam C++, dengan hasil penelusuran dari node A yaitu DFS: A B D H E F C G dan BFS: A B C D E F G H, sesuai dengan contoh pada modul.

## Referensi

[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN.
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>...
