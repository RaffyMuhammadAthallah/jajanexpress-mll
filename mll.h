#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;

typedef struct elemenRestoran *adrRestoran;
typedef struct elemenKurir *adrKurir;
typedef struct Node *adrNode;

// kurir motor maksimal 3 makanan, mobil boleh lebih

struct Restoran{
    string nama;
    int jarak;
    int jumlahKurir;
    int rating;
};

struct Kurir{
    string id;
    string nama;
    string kendaraan;
    string gender;
};

struct elemenRestoran{
    Restoran info;
    adrRestoran next;
    adrRestoran prev;
    adrKurir firstKurir;
};

struct elemenKurir{
    Kurir info;
    adrKurir next;
    adrKurir prev;
};

struct ListRestoran{
    adrRestoran first;
    adrRestoran last;
};

struct Node{
    adrRestoran info;
    adrNode left;
    adrNode right;
};

// CREATE
void createListRestoran(ListRestoran &L);
bool isEmptyRestoran(ListRestoran L);
bool isEmptyKurir(adrRestoran p);
adrRestoran createElemenRestoran(string nama, int jarak, int rating);

// INSERT (insert last)
void addRestoran(ListRestoran &L, adrRestoran p);
adrKurir addKurirBaru(adrRestoran &p, string id, string nama, string kendaraan, string gender);

// SEARCH
adrRestoran searchRestoran(ListRestoran L, string nama);
adrKurir searchKurir(adrRestoran p, string id);
adrKurir searchKurirSemua(ListRestoran L, string id);

// DELETE (lepas tautan node)
void deleteKurir(adrRestoran &p, adrKurir q);
void deleteRestoran(ListRestoran &L, adrRestoran p);
void deleteSemua(ListRestoran &L);

// PRINT
void printInfo(ListRestoran L);

// FITUR TAMBAHAN
adrKurir searchKurirSanggup(adrRestoran p, int jumlah);
void pindahKurirKeBelakang(adrRestoran &p, adrKurir q);
adrRestoran searchRatingTertinggi(ListRestoran L);
adrRestoran searchJarakTerdekat(ListRestoran L);

// BST
void createTree(adrNode &root);
adrNode createNode(adrRestoran p);
void insertNode(adrNode &root, adrNode p, string berdasarkan);
void buildBST(ListRestoran L, adrNode &root, string berdasarkan);
void tampilSatuRestoran(adrRestoran p);
void displayInOrder(adrNode root);
void displayPreOrder(adrNode root);
void displayPostOrder(adrNode root);

// TAMPILAN
void judul(string teks);
void tampilNamaRestoran(ListRestoran L);
void tampilMenuAwal();
void tampilMenu();

// MENU
void isiDataAwal(ListRestoran &L);
void menuInputManualAwal(ListRestoran &L);
void menuTambahRestoran(ListRestoran &L);
void menuTambahKurir(ListRestoran &L);
void menuHapusKurir(ListRestoran &L);
void menuHapusRestoran(ListRestoran &L);
void menuPesan(ListRestoran &L);
void menuRekomendasi(ListRestoran L);
void menuUrutkan(ListRestoran L);

#endif

