#include "mll.h"

// ---------------------------------------------------------------
// CREATE
// ---------------------------------------------------------------
void createListRestoran(ListRestoran &L){
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyRestoran(ListRestoran L){
    return L.first == nullptr && L.last == nullptr;
}

bool isEmptyKurir(adrRestoran p){
    return p->firstKurir == nullptr;
}

adrRestoran createElemenRestoran(string nama, int jarak, int rating){
    adrRestoran p = new elemenRestoran;
    p->info.nama = nama;
    p->info.jarak = jarak;
    p->info.jumlahKurir = 0;
    p->info.rating = rating;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstKurir = nullptr;

    return p;
}

// ---------------------------------------------------------------
// INSERT (insert last)
// ---------------------------------------------------------------
void addRestoran(ListRestoran &L, adrRestoran p){
    if (isEmptyRestoran(L)){
        L.first = p;
        L.last = p;
    }else{
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}

// Membuat elemen kurir sekaligus insert last ke restoran p
adrKurir addKurirBaru(adrRestoran &p, string id, string nama, string kendaraan, string gender){
    adrKurir q = new elemenKurir;
    q->info.id = id;
    q->info.nama = nama;
    q->info.kendaraan = kendaraan;
    q->info.gender = gender;
    q->next = nullptr;
    q->prev = nullptr;

    if (isEmptyKurir(p)){
        p->firstKurir = q;
    }else{
        adrKurir curr = p->firstKurir;
        while (curr->next != nullptr){
            curr = curr->next;
        }
        curr->next = q;
        q->prev = curr;
    }
    p->info.jumlahKurir++;

    return q;
}

// ---------------------------------------------------------------
// SEARCH
// ---------------------------------------------------------------
adrRestoran searchRestoran(ListRestoran L, string nama){
    adrRestoran p = L.first;
    while (p != nullptr && p->info.nama != nama){
        p = p->next;
    }
    return p;
}

// mencari kurir di dalam SATU restoran
adrKurir searchKurir(adrRestoran p, string id){
    adrKurir q = p->firstKurir;
    while (q != nullptr && q->info.id != id){
        q = q->next;
    }
    return q;
}

// mencari kurir di SEMUA restoran (untuk cek id kembar)
adrKurir searchKurirSemua(ListRestoran L, string id){
    adrRestoran p = L.first;
    adrKurir q = nullptr;
    while (p != nullptr && q == nullptr){
        q = searchKurir(p, id);
        p = p->next;
    }
    return q;
}

// ---------------------------------------------------------------
// DELETE (lepas tautan node dari list)
// ---------------------------------------------------------------
// Lepas kurir q dari restoran p. q harus anggota list kurir milik p
// (dapatkan q dari searchKurir(p, id)).
void deleteKurir(adrRestoran &p, adrKurir q){
    if (q->prev == nullptr){
        // q elemen pertama (boleh juga satu-satunya)
        p->firstKurir = q->next;
        if (q->next != nullptr){
            q->next->prev = nullptr;
        }
    }else if (q->next == nullptr){
        // q elemen terakhir
        q->prev->next = nullptr;
    }else{
        // q di tengah
        q->prev->next = q->next;
        q->next->prev = q->prev;
    }
    q->next = nullptr;
    q->prev = nullptr;
    p->info.jumlahKurir--;
}

// Lepas restoran p beserta seluruh kurirnya.
void deleteRestoran(ListRestoran &L, adrRestoran p){
    while (!isEmptyKurir(p)){
        deleteKurir(p, p->firstKurir);
    }

    if (p->prev == nullptr && p->next == nullptr){
        // p satu-satunya restoran
        L.first = nullptr;
        L.last = nullptr;
    }else if (p->prev == nullptr){
        // p restoran pertama
        L.first = p->next;
        L.first->prev = nullptr;
    }else if (p->next == nullptr){
        // p restoran terakhir
        L.last = p->prev;
        L.last->next = nullptr;
    }else{
        // p di tengah
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    p->next = nullptr;
    p->prev = nullptr;
}

// Lepas semua restoran (panggil di akhir program)
void deleteSemua(ListRestoran &L){
    while (!isEmptyRestoran(L)){
        deleteRestoran(L, L.first);
    }
}

// ---------------------------------------------------------------
// PRINT
// ---------------------------------------------------------------
void printInfo(ListRestoran L){
    if (isEmptyRestoran(L)){
        cout << "(belum ada restoran)" << endl;
    }else{
        adrRestoran p = L.first;
        while (p != nullptr){
            cout << "----------------------------------------" << endl;
            cout << "Restoran : " << p->info.nama << endl;
            cout << "Jarak    : " << p->info.jarak << " km" << endl;
            cout << "Rating   : " << p->info.rating << " / 5" << endl;
            cout << "Kurir    : " << p->info.jumlahKurir << " orang" << endl;

            if (isEmptyKurir(p)){
                cout << "  (belum ada kurir)" << endl;
            }else{
                adrKurir q = p->firstKurir;
                while (q != nullptr){
                    cout << "  > " << q->info.id << " | " << q->info.nama
                         << " | " << q->info.kendaraan
                         << " | " << q->info.gender << endl;
                    q = q->next;
                }
            }
            p = p->next;
        }
        cout << "----------------------------------------" << endl;
    }
}

// ---------------------------------------------------------------
// FITUR TAMBAHAN
// ---------------------------------------------------------------
// Kurir terdepan yang kendaraannya sanggup membawa pesanan
adrKurir searchKurirSanggup(adrRestoran p, int jumlah){
    adrKurir q = p->firstKurir;
    while (q != nullptr && jumlah > 3 && q->info.kendaraan != "mobil"){
        q = q->next;
    }
    return q;
}

// Kurir q dipindah ke paling belakang (giliran antar)
void pindahKurirKeBelakang(adrRestoran &p, adrKurir q){
    if (q->next != nullptr){
        // lepas q dari posisinya
        if (q->prev == nullptr){
            p->firstKurir = q->next;
            q->next->prev = nullptr;
        }else{
            q->prev->next = q->next;
            q->next->prev = q->prev;
        }

        // sambung q di belakang
        adrKurir curr = q->next;
        while (curr->next != nullptr){
            curr = curr->next;
        }
        curr->next = q;
        q->prev = curr;
        q->next = nullptr;
    }
}

adrRestoran searchRatingTertinggi(ListRestoran L){
    adrRestoran terbaik = L.first;
    adrRestoran p = L.first;
    while (p != nullptr){
        if (p->info.rating > terbaik->info.rating){
            terbaik = p;
        }
        p = p->next;
    }
    return terbaik;
}

adrRestoran searchJarakTerdekat(ListRestoran L){
    adrRestoran terdekat = L.first;
    adrRestoran p = L.first;
    while (p != nullptr){
        if (p->info.jarak < terdekat->info.jarak){
            terdekat = p;
        }
        p = p->next;
    }
    return terdekat;
}

// ---------------------------------------------------------------
// BST (pola createTree, createNode, insertNode, traversal rekursif)
// ---------------------------------------------------------------
void createTree(adrNode &root){
    root = nullptr;
}

adrNode createNode(adrRestoran p){
    adrNode q = new Node;
    q->info = p;
    q->left = nullptr;
    q->right = nullptr;
    return q;
}

void insertNode(adrNode &root, adrNode p, string berdasarkan){
    if (root == nullptr){
        root = p;
    }else if (berdasarkan == "1"){
        if (p->info->info.rating < root->info->info.rating){
            insertNode(root->left, p, berdasarkan);
        }else{
            insertNode(root->right, p, berdasarkan);
        }
    }else{
        if (p->info->info.jarak < root->info->info.jarak){
            insertNode(root->left, p, berdasarkan);
        }else{
            insertNode(root->right, p, berdasarkan);
        }
    }
}

void buildBST(ListRestoran L, adrNode &root, string berdasarkan){
    createTree(root);
    adrRestoran p = L.first;
    while (p != nullptr){
        adrNode q = createNode(p);
        insertNode(root, q, berdasarkan);
        p = p->next;
    }
}

void tampilSatuRestoran(adrRestoran p){
    cout << "  - " << p->info.nama
         << " | Rating: " << p->info.rating << " / 5"
         << " | Jarak: " << p->info.jarak << " km"
         << " | Kurir: " << p->info.jumlahKurir << " orang" << endl;
}

void displayInOrder(adrNode root){
    if (root != nullptr){
        displayInOrder(root->left);
        tampilSatuRestoran(root->info);
        displayInOrder(root->right);
    }
}

void displayPreOrder(adrNode root){
    if (root != nullptr){
        tampilSatuRestoran(root->info);
        displayPreOrder(root->left);
        displayPreOrder(root->right);
    }
}

void displayPostOrder(adrNode root){
    if (root != nullptr){
        displayPostOrder(root->left);
        displayPostOrder(root->right);
        tampilSatuRestoran(root->info);
    }
}

// ---------------------------------------------------------------
// TAMPILAN
// ---------------------------------------------------------------
void judul(string teks){
    cout << endl;
    cout << "========================================" << endl;
    cout << "  " << teks << endl;
    cout << "========================================" << endl;
}

void tampilNamaRestoran(ListRestoran L){
    cout << "Restoran yang tersedia:" << endl;
    adrRestoran p = L.first;
    while (p != nullptr){
        cout << "  - " << p->info.nama << endl;
        p = p->next;
    }
}

void tampilMenuAwal(){
    cout << endl;
    cout << "========================================" << endl;
    cout << "     SELAMAT DATANG DI JajanExpress" << endl;
    cout << "        Jajan Enak, Antar Cepat!" << endl;
    cout << "========================================" << endl;
    cout << "  [1] Gunakan data sampel (hardcode)" << endl;
    cout << "  [2] Input manual" << endl;
    cout << "  [0] Keluar" << endl;
    cout << "========================================" << endl;
}

void tampilMenu(){
    cout << endl;
    cout << "========================================" << endl;
    cout << "     SELAMAT DATANG DI JajanExpress" << endl;
    cout << "        Jajan Enak, Antar Cepat!" << endl;
    cout << "========================================" << endl;
    cout << "  [1] Lihat restoran & kurir" << endl;
    cout << "  [2] Tambah restoran" << endl;
    cout << "  [3] Tambah kurir" << endl;
    cout << "  [4] Hapus kurir" << endl;
    cout << "  [5] Hapus restoran" << endl;
    cout << "  [6] Pesan makanan" << endl;
    cout << "  [7] Rekomendasi resto" << endl;
    cout << "  [8] Urutkan restoran (BST)" << endl;
    cout << "  [0] Keluar" << endl;
    cout << "========================================" << endl;
}

// ---------------------------------------------------------------
// MENU
// input teks ditulis tanpa spasi, contoh: AyamGeprek
// ---------------------------------------------------------------
void isiDataAwal(ListRestoran &L){
    adrRestoran r1 = createElemenRestoran("AyamGeprek", 3, 4);
    adrRestoran r2 = createElemenRestoran("BaksoMangUjang", 1, 5);
    adrRestoran r3 = createElemenRestoran("KopiSenja", 4, 3);
    addRestoran(L, r1);
    addRestoran(L, r2);
    addRestoran(L, r3);

    //           resto, id, nama, kendaraan, gender
    addKurirBaru(r1, "001", "Asep", "motor", "laki-laki");
    addKurirBaru(r1, "002", "Siti", "motor", "perempuan");
    addKurirBaru(r2, "003", "Budi", "mobil", "laki-laki");
    addKurirBaru(r2, "004", "Dewi", "motor", "perempuan");
    addKurirBaru(r3, "005", "Rizky", "motor", "laki-laki");

    cout << "Data sampel (3 restoran & 5 kurir) berhasil dimuat." << endl;
}

void menuInputManualAwal(ListRestoran &L){
    int jumlahResto = 0;

    judul("INPUT DATA AWAL MANUAL");
    cout << "Jumlah restoran awal : ";
    cin >> jumlahResto;
    while (jumlahResto < 0){
        cout << "Tidak valid, masukkan angka >= 0 : ";
        cin >> jumlahResto;
    }

    int i = 1;
    while (i <= jumlahResto){
        string namaResto;
        int jarak = 0;
        int rating = 0;
        int jumlahKurir = 0;

        cout << endl;
        cout << "--- Restoran ke-" << i << " ---" << endl;
        cout << "Nama restoran (tanpa spasi) : ";
        cin >> namaResto;
        while (searchRestoran(L, namaResto) != nullptr){
            cout << "Restoran " << namaResto << " sudah ada! Nama lain : ";
            cin >> namaResto;
        }

        cout << "Jarak (km)                  : ";
        cin >> jarak;
        while (jarak < 0){
            cout << "Jarak harus >= 0 : ";
            cin >> jarak;
        }

        cout << "Rating (0-5)                : ";
        cin >> rating;
        while (rating < 0 || rating > 5){
            cout << "Rating harus 0-5 : ";
            cin >> rating;
        }

        adrRestoran p = createElemenRestoran(namaResto, jarak, rating);
        addRestoran(L, p);

        cout << "Jumlah kurir untuk " << namaResto << " : ";
        cin >> jumlahKurir;
        while (jumlahKurir < 0){
            cout << "Tidak valid, masukkan angka >= 0 : ";
            cin >> jumlahKurir;
        }

        int j = 1;
        while (j <= jumlahKurir){
            string id, namaKurir, kendaraan, gender;

            cout << "  --- Kurir ke-" << j << " ---" << endl;
            cout << "  Id kurir (cth 001)           : ";
            cin >> id;
            while (searchKurirSemua(L, id) != nullptr){
                cout << "  Id sudah dipakai! Id lain    : ";
                cin >> id;
            }

            cout << "  Nama kurir (tanpa spasi)     : ";
            cin >> namaKurir;

            cout << "  Kendaraan (motor/mobil)      : ";
            cin >> kendaraan;
            while (kendaraan != "motor" && kendaraan != "mobil"){
                cout << "  Tidak valid, ketik motor atau mobil: ";
                cin >> kendaraan;
            }

            cout << "  Gender (laki-laki/perempuan) : ";
            cin >> gender;
            while (gender != "laki-laki" && gender != "perempuan"){
                cout << "  Tidak valid, ketik laki-laki atau perempuan: ";
                cin >> gender;
            }

            addKurirBaru(p, id, namaKurir, kendaraan, gender);
            j++;
        }
        i++;
    }
    cout << "Input data awal manual selesai." << endl;
}

void menuTambahRestoran(ListRestoran &L){
    string nama;
    int jarak = 0;
    int rating = 0;

    judul("TAMBAH RESTORAN");
    cout << "Nama restoran (tanpa spasi) : ";
    cin >> nama;
    cout << "Jarak (km)                  : ";
    cin >> jarak;
    cout << "Rating (0-5)                : ";
    cin >> rating;

    if (searchRestoran(L, nama) != nullptr){
        cout << "Restoran " << nama << " sudah ada!" << endl;
    }else if (jarak < 0 || rating < 0 || rating > 5){
        cout << "Jarak atau rating tidak valid!" << endl;
    }else{
        addRestoran(L, createElemenRestoran(nama, jarak, rating));
        cout << "Restoran " << nama << " berhasil ditambahkan." << endl;
    }
}

void menuTambahKurir(ListRestoran &L){
    string namaResto, id, nama, kendaraan, gender;

    judul("TAMBAH KURIR");
    if (isEmptyRestoran(L)){
        cout << "(belum ada restoran)" << endl;
    }else{
        tampilNamaRestoran(L);
        cout << "Nama restoran      : ";
        cin >> namaResto;

        adrRestoran p = searchRestoran(L, namaResto);
        if (p == nullptr){
            cout << "Restoran tidak ditemukan!" << endl;
        }else{
            cout << "Id kurir (cth 006) : ";
            cin >> id;

            if (searchKurirSemua(L, id) != nullptr){
                cout << "Id sudah dipakai!" << endl;
            }else{
                cout << "Nama kurir         : ";
                cin >> nama;

                cout << "Kendaraan (motor/mobil)      : ";
                cin >> kendaraan;
                while (kendaraan != "motor" && kendaraan != "mobil"){
                    cout << "Tidak valid, ketik motor atau mobil: ";
                    cin >> kendaraan;
                }

                cout << "Gender (laki-laki/perempuan) : ";
                cin >> gender;
                while (gender != "laki-laki" && gender != "perempuan"){
                    cout << "Tidak valid, ketik laki-laki atau perempuan: ";
                    cin >> gender;
                }

                addKurirBaru(p, id, nama, kendaraan, gender);
                cout << "Kurir " << nama << " berhasil ditambahkan." << endl;
            }
        }
    }
}

void menuHapusKurir(ListRestoran &L){
    string namaResto, id;

    judul("HAPUS KURIR");
    printInfo(L);
    if (!isEmptyRestoran(L)){
        cout << "Nama restoran : ";
        cin >> namaResto;

        adrRestoran p = searchRestoran(L, namaResto);
        if (p == nullptr){
            cout << "Restoran tidak ditemukan!" << endl;
        }else{
            cout << "Id kurir      : ";
            cin >> id;

            adrKurir q = searchKurir(p, id);
            if (q == nullptr){
                cout << "Kurir dengan id " << id << " tidak ditemukan!" << endl;
            }else{
                deleteKurir(p, q);
                cout << "Kurir " << id << " berhasil dihapus." << endl;
            }
        }
    }
}

void menuHapusRestoran(ListRestoran &L){
    string nama;

    judul("HAPUS RESTORAN");
    if (isEmptyRestoran(L)){
        cout << "(belum ada restoran)" << endl;
    }else{
        tampilNamaRestoran(L);
        cout << "Nama restoran yang dihapus : ";
        cin >> nama;

        adrRestoran p = searchRestoran(L, nama);
        if (p == nullptr){
            cout << "Restoran " << nama << " tidak ditemukan!" << endl;
        }else{
            deleteRestoran(L, p);
            cout << "Restoran " << nama << " berhasil dihapus." << endl;
        }
    }
}

void menuPesan(ListRestoran &L){
    string namaResto, pembeli, pesanan;
    int jumlah = 0;
    int ongkir = 0;
    int waktu = 0;

    judul("PESAN MAKANAN");
    if (isEmptyRestoran(L)){
        cout << "(belum ada restoran)" << endl;
    }else{
        tampilNamaRestoran(L);
        cout << "Pesan dari restoran : ";
        cin >> namaResto;

        adrRestoran p = searchRestoran(L, namaResto);
        if (p == nullptr){
            cout << "Restoran tidak ditemukan!" << endl;
        }else if (isEmptyKurir(p)){
            cout << "Maaf, belum ada kurir di restoran ini." << endl;
        }else{
            cout << "Nama pemesan        : ";
            cin >> pembeli;
            cout << "Mau pesan apa (tanpa spasi) : ";
            cin >> pesanan;
            cout << "Jumlah makanan      : ";
            cin >> jumlah;

            // kurir terdepan yang sanggup membawa yang dapat giliran
            adrKurir q = searchKurirSanggup(p, jumlah);
            if (jumlah <= 0){
                cout << "Jumlah harus lebih dari 0!" << endl;
            }else if (q == nullptr){
                cout << "Maaf, lebih dari 3 makanan butuh kurir mobil," << endl;
                cout << "dan restoran ini belum punya." << endl;
            }else{
                if (q->info.kendaraan == "motor"){
                    ongkir = 5000 + p->info.jarak * 2000;
                    waktu = 10 + p->info.jarak * 3;
                }else{
                    ongkir = 8000 + p->info.jarak * 3000;
                    waktu = 10 + p->info.jarak * 4;
                }

                judul("STRUK PESANAN JajanExpress");
                cout << "Pemesan  : " << pembeli << endl;
                cout << "Pesanan  : " << pesanan << endl;
                cout << "Jumlah   : " << jumlah << " makanan" << endl;
                cout << "Restoran : " << p->info.nama << endl;
                cout << "Kurir    : " << q->info.nama << " (" << q->info.kendaraan << ")" << endl;
                cout << "Ongkir   : Rp" << ongkir << endl;
                cout << "Estimasi : " << waktu << " menit" << endl;
                cout << "========================================" << endl;

                pindahKurirKeBelakang(p, q);
            }
        }
    }
}

void menuRekomendasi(ListRestoran L){
    string pilihan = "";

    judul("REKOMENDASI HARI INI");
    if (isEmptyRestoran(L)){
        cout << "(belum ada restoran)" << endl;
    }else{
        cout << "  [1] Rating tertinggi" << endl;
        cout << "  [2] Jarak terdekat" << endl;
        cout << "Pilih rekomendasi : ";
        cin >> pilihan;

        if (pilihan == "1"){
            adrRestoran terbaik = searchRatingTertinggi(L);
            cout << "Rating tertinggi : " << terbaik->info.nama
                 << " (" << terbaik->info.rating << " / 5)" << endl;
        }else if (pilihan == "2"){
            adrRestoran terdekat = searchJarakTerdekat(L);
            cout << "Paling dekat     : " << terdekat->info.nama
                 << " (" << terdekat->info.jarak << " km)" << endl;
        }else{
            cout << "Pilihan tidak tersedia." << endl;
        }
    }
}

void menuUrutkan(ListRestoran L){
    string berdasarkan = "";
    string traversal = "";
    adrNode root;

    judul("URUTKAN RESTORAN (BST)");
    if (isEmptyRestoran(L)){
        cout << "(belum ada restoran)" << endl;
    }else{
        cout << "  [1] Berdasarkan Rating" << endl;
        cout << "  [2] Berdasarkan Jarak" << endl;
        cout << "Pilih kriteria : ";
        cin >> berdasarkan;

        if (berdasarkan != "1" && berdasarkan != "2"){
            cout << "Pilihan tidak tersedia." << endl;
        }else{
            cout << endl;
            cout << "Pilih metode traversal BST:" << endl;
            cout << "  [1] Inorder   (Left -> Root -> Right)" << endl;
            cout << "  [2] Preorder  (Root -> Left -> Right)" << endl;
            cout << "  [3] Postorder (Left -> Right -> Root)" << endl;
            cout << "Pilih traversal : ";
            cin >> traversal;

            if (traversal != "1" && traversal != "2" && traversal != "3"){
                cout << "Pilihan tidak tersedia." << endl;
            }else{
                buildBST(L, root, berdasarkan);
                cout << "----------------------------------------" << endl;
                if (berdasarkan == "1"){
                    cout << "BST berdasarkan: Rating" << endl;
                }else{
                    cout << "BST berdasarkan: Jarak" << endl;
                }

                if (traversal == "1"){
                    cout << "Traversal      : Inorder" << endl;
                    cout << "----------------------------------------" << endl;
                    displayInOrder(root);
                }else if (traversal == "2"){
                    cout << "Traversal      : Preorder" << endl;
                    cout << "----------------------------------------" << endl;
                    displayPreOrder(root);
                }else{
                    cout << "Traversal      : Postorder" << endl;
                    cout << "----------------------------------------" << endl;
                    displayPostOrder(root);
                }
                cout << "----------------------------------------" << endl;
            }
        }
    }
}
