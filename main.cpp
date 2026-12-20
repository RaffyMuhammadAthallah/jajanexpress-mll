#include "mll.h"
// ---------------------------------------------------------------
// MAIN
// ---------------------------------------------------------------
int main(){
    ListRestoran L;
    createListRestoran(L);

    // ---------------- PILIHAN DATA AWAL ----------------
    string pilihanAwal = "";
    while (pilihanAwal != "1" && pilihanAwal != "2" && pilihanAwal != "0"){
        tampilMenuAwal();
        pilihanAwal = "0"; // kalau input gagal terbaca, program keluar
        cout << "Pilih mode awal : ";
        cin >> pilihanAwal;

        if (pilihanAwal == "1"){
            isiDataAwal(L);
        }else if (pilihanAwal == "2"){
            menuInputManualAwal(L);
        }else if (pilihanAwal == "0"){
            judul("Terima kasih sudah jajan di JajanExpress!");
        }else{
            cout << "Pilihan tidak tersedia." << endl;
        }
    }

    // ---------------- MENU ----------------
    if (pilihanAwal != "0"){
        string pilihan = "";
        while (pilihan != "0"){
            tampilMenu();
            pilihan = "0"; // kalau input gagal terbaca, program keluar
            cout << "Pilih menu : ";
            cin >> pilihan;

            if (pilihan == "1"){
                judul("DAFTAR RESTORAN & KURIR");
                printInfo(L);
            }else if (pilihan == "2"){
                menuTambahRestoran(L);
            }else if (pilihan == "3"){
                menuTambahKurir(L);
            }else if (pilihan == "4"){
                menuHapusKurir(L);
            }else if (pilihan == "5"){
                menuHapusRestoran(L);
            }else if (pilihan == "6"){
                menuPesan(L);
            }else if (pilihan == "7"){
                menuRekomendasi(L);
            }else if (pilihan == "8"){
                menuUrutkan(L);
            }else if (pilihan == "0"){
                judul("Terima kasih sudah jajan di JajanExpress!");
            }else{
                cout << "Pilihan tidak tersedia." << endl;
            }
        }
    }

    deleteSemua(L);
    return 0;
}
