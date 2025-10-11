#include <iostream>
using namespace std;

typedef string NamaMhs;   // Nama mahasiswa
typedef int NilaiMhs;     // Nilai mahasiswa
typedef struct NodeList *Alamat; // Pointer ke node (alamat memori)

// Struktur satu node dalam linked list
typedef struct NodeList {
    NamaMhs nama;          // Nama mahasiswa
    NilaiMhs nilai;        // Nilai mahasiswa
    Alamat next;           // Penunjuk ke node berikut
} Elemen;

// Struktur list utama
typedef struct DaftarMahasiswa {
    Alamat pertama;        // Pointer ke elemen pertama
} ListMhs;


// Buat list kosong
void bikinKosong(ListMhs *L) {
    (*L).pertama = NULL;
}

// Cek list kosong atau nggak
bool kosong(ListMhs L) {
    return L.pertama == NULL;
}

// Alokasi node baru
Alamat buatNode(NamaMhs isiNama, NilaiMhs isiNilai) {
    Alamat nodeBaru = new Elemen;
    nodeBaru->nama = isiNama;
    nodeBaru->nilai = isiNilai;
    nodeBaru->next = NULL;
    return nodeBaru;
}

// Dealokasi node (hapus dari memori)
void hapusNode(Alamat target) {
    delete target;
}

// Tambah data di depan (insert first)
void tambahDepan(ListMhs *L, NamaMhs isiNama, NilaiMhs isiNilai) {
    Alamat nodeBaru = buatNode(isiNama, isiNilai);
    nodeBaru->next = (*L).pertama;
    (*L).pertama = nodeBaru;
}

// Tambah data setelah node tertentu
void tambahSetelah(Alamat sebelum, NamaMhs isiNama, NilaiMhs isiNilai) {
    Alamat nodeBaru = buatNode(isiNama, isiNilai);
    nodeBaru->next = sebelum->next;
    sebelum->next = nodeBaru;
}

// Tambah data otomatis urut (berdasarkan nama)
void tambahAutoUrut(ListMhs *L, NamaMhs isiNama, NilaiMhs isiNilai) {
    // Kalau list masih kosong atau nama pertama lebih besar, urut abjad
    if (kosong(*L) || (*L).pertama->nama > isiNama) {
        tambahDepan(L, isiNama, isiNilai);
    } else {
        Alamat bantu = (*L).pertama;
        while (bantu->next != NULL && bantu->next->nama < isiNama) {
            bantu = bantu->next;
        }
        tambahSetelah(bantu, isiNama, isiNilai);
    }
}

// Hapus elemen pertama
void hapusDepan(ListMhs *L, NamaMhs *namaHapus) {
    if (!kosong(*L)) {
        Alamat tmp = (*L).pertama;
        *namaHapus = tmp->nama;
        (*L).pertama = (*L).pertama->next;
        tmp->next = NULL;
        hapusNode(tmp);
    }
}

// Hapus elemen setelah node tertentu
void hapusSetelah(Alamat sebelum, NamaMhs *namaHapus) {
    if (sebelum->next != NULL) {
        Alamat tmp = sebelum->next;
        *namaHapus = tmp->nama;
        sebelum->next = tmp->next;
        tmp->next = NULL;
        hapusNode(tmp);
    }
}

// Hapus elemen terakhir
void hapusBelakang(ListMhs *L, NamaMhs *namaHapus) {
    if (!kosong(*L)) {
        Alamat bantu = (*L).pertama;
        Alamat sebelum = NULL;

        while (bantu->next != NULL) {
            sebelum = bantu;
            bantu = bantu->next;
        }

        if (bantu == (*L).pertama) {
            hapusDepan(L, namaHapus);
        } else {
            hapusSetelah(sebelum, namaHapus);
        }
    }
}

// Cetak semua isi list
void tampilList(ListMhs L) {
    Alamat bantu = L.pertama;
    int nomor = 1;
    cout << "\nDaftar Mahasiswa & Nilainya:" << endl;

    while (bantu != NULL) {
        cout << nomor << ". " << bantu->nama << "  | " << bantu->nilai << endl;
        bantu = bantu->next;
        nomor++;
    }

    if (nomor == 1)
        cout << "Masih kosong bro..." << endl;
}

// Cari mahasiswa berdasarkan nama
Alamat cariNama(ListMhs L, NamaMhs dicari) {
    Alamat bantu = L.pertama;
    bool ketemu = false;

    while (bantu != NULL && !ketemu) {
        if (bantu->nama == dicari) {
            ketemu = true;
        } else {
            bantu = bantu->next;
        }
    }
    return bantu;
}

// Fungsi untuk cari data lewat input
void cariData(ListMhs data) {
    string dicari;
    cout << "Masukkan nama yang mau dicari: ";
    cin >> dicari;

    Alamat hasil = cariNama(data, dicari);
    if (hasil != NULL) {
        cout << "Ketemuw! " << hasil->nama 
             << " punya nilai: " << hasil->nilai << endl;
    } else {
        cout << "Gx ketemu bro..." << endl;
    }
}


int main() {
    ListMhs data;
    bikinKosong(&data); // Inisialisasi awal

    int pilihan;
    int nilaiInput = 0;
    string namaInput, namaHapus;

    do {
        cout << "\n=== MENU LINKED LIST MAHASISWA ===" << endl;
        cout << "1. Tambah Data" << endl;
        cout << "2. Hapus Data Pertama" << endl;
        cout << "3. Hapus Data Terakhir" << endl;
        cout << "4. Cari Data Mahasiswa" << endl;
        cout << "5. Lihat Semua Data" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                cout << "Masukkan Nama Mahasiswa: ";
                cin >> namaInput;
                cout << "Masukkan Nilai Mahasiswa: ";
                cin >> nilaiInput;
                tambahAutoUrut(&data, namaInput, nilaiInput);
                break;

            case 2:
                hapusDepan(&data, &namaHapus);
                cout << "Data dihapus: " << namaHapus << endl;
                break;

            case 3:
                hapusBelakang(&data, &namaHapus);
                cout << "Data dihapus: " << namaHapus << endl;
                break;

            case 4:
                cariData(data);
                break;

            case 5:
                tampilList(data);
                break;

            case 0:
                cout << "Mantap King!" << endl;
                break;

            default:
                cout << "Pilihan ga valid, coba lagi ya..." << endl;
        }

    } while (pilihan != 0);

    return 0;
}
