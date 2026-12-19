#include <iostream>
#include <string>
#include <conio.h>
#include <cstdlib>
using namespace std;

int jumlah_mhs;
int indexProdi[6];
const int batas = 1000;
struct mahasiswa
{
    string nama, nim, prodi, kelas;
};

mahasiswa mhs[10000];

void bersih()
{
    //system("cls");
    clrscr();
    /*  NOTE !!
    khusus android gunakan clrscr()
    dan buatlah system("cls") menjadi komentar
    */
}

void skip()
{
    cin.ignore();
    cout << "\npress Enter to continue";
    cin.get();
}

void warning()
{
    cout << "!! Perhatian, Ini merupakan prototype\n   Versi final mungkin akan berbeda";
    cout << "\n\n!! Masukan kata kunci \"alhamdulillah\"\n   untuk keluar dari program\n\n";
    cout << "\n\n!! Versi ini masih beta \n"
         << endl;
}

string kapital(string teks)
{
    for (char &c : teks)
    {
        c = toupper(c);
    }
    return teks;
}

string namaCewek()
{
    string namaDepan[50] = {
        "Sari", "Ratna", "Dewi", "Ayu", "Putri", "Wulan", "Ningrum", "Raras", "Citra", "Arum",
        "Rani", "Melati", "Lestari", "Sekar", "Rahayu", "Rina", "Mega", "Larasti", "Rembulan", "Anjani",
        "Rengganis", "Kirana", "Yuni", "Larasati", "Dian", "Indah", "Risma", "Sinta", "Rika", "Tiara",
        "Fina", "Maya", "Bella", "Dara", "Nisa", "Bunga", "Lina", "Elisa", "Nada", "Mira",
        "Winda", "April", "Nadia", "Alya", "Tari", "Nirmala", "Vina", "Lia", "Hana", "Salsa"};

    string namaTengah[50] = {
        "Kartika", "Wulandari", "Puspita", "Handayani", "Kinasih", "Ningrum", "Ratrani", "Sukesi", "Jayanti", "Laksmi",
        "Setyowati", "Pertiwi", "Anggraini", "Wening", "Ratri", "Cempaka", "Sundari", "Arimbi", "Sarasti", "Wahyuni",
        "Prameswari", "Sukmawati", "Rahayu", "Cahyani", "Rukmini", "Sundari", "Lestari", "Rindang", "Anggun", "Prawita",
        "Manik", "Pratiwi", "Asih", "Naraswari", "Rinanti", "Permatasari", "Weningtyas", "Ayuwangi", "Sasmita", "Pancarani",
        "Utami", "Hayuning", "Juwita", "Artiwi", "Savitri", "Lestiyani", "Widuri", "Samudra", "Permata", "Sukma"};

    string namaBelakang[50] = {
        "Putri", "Wati", "Sari", "Lestari", "Handayani", "Rahmawati", "Puspitasari", "Anggraini", "Jayanti", "Ningrum",
        "Kartikasari", "Pratiwi", "Wulandari", "Rahayu", "Kinasih", "Cahyani", "Utami", "Dewanti", "Laksmi", "Sukmawati",
        "Sukesi", "Pertiwi", "Rukmini", "Ayuwangi", "Rinanti", "Savitri", "Larasati", "Ratrani", "Weningtyas", "Cempaka",
        "Sundari", "Manik", "Juwita", "Sarasti", "Permatasari", "Lestiyani", "Sasmita", "Prawita", "Hayuning", "Anggun",
        "Widyastuti", "Wahyuningsih", "Rindang", "Pancarani", "Permata", "Rinenggo", "Pudjiastuti", "Widuri", "Kartini", "Kusumawati"};

    int d = rand() % 50;
    int t = rand() % 50;
    int b = rand() % 50;

    return namaDepan[d] + " " + namaTengah[t] + " " + namaBelakang[b];
}

int kodeProdi(){
return 1+(rand() % 6);
}

string nimAuto(int i){
string noProdi = to_string(i);
if (i < 10){
noProdi = "0" + noProdi;
}
i --;
indexProdi[i]++;
int j = indexProdi[i];
string noMhs = to_string(j);
if (j < 10){
noMhs = "00" + noMhs;
}
else if(j < 100){
noMhs = "0" + noMhs;
}
return "25" + noProdi + noMhs;
}

string prodiAuto(int i){;
if (i == 1) return "Teknik Informatika";
else if (i == 2) return "Sistem Informasi";
else if (i == 3) return "Teknik Komputer";
else if (i == 4) return "Ilmu Komputer";
else if (i == 5) return "Teknologi Informasi";
else if (i == 6) return "Rekayasa Perangkat Lunak";
else return "Anomali";
}

string kelasAuto(int i){
i--;
string kProdi;
char kKelas;
int j = indexProdi[i]-1;
if (i == 0) kProdi = "TIF-";
else if (i == 1) kProdi = "SIF-";
else if (i == 2) kProdi = "TKO-";
else if (i == 3) kProdi = "IKO-";
else if (i == 4) kProdi = "TIN-";
else if (i == 5) kProdi = "RPL-";
else kProdi = "ANM-";
int index = (j/10);
kKelas = 'A' + index;
return kProdi + kKelas;
}

void tampilkan_data()
{
    bersih();
    if (jumlah_mhs == 0)
    {
        cout << "belum ada data, silakan tambahkan dulu!" << endl;
    }
    else
    {
        cout << "menampilkan semua data ...\n\n";
    }
    for (int i = 0; i < jumlah_mhs; i++)
    {
        cout << "data ke-" << i + 1 << endl;
        cout << "nama  : " << mhs[i].nama << endl;
        cout << "nim   : " << mhs[i].nim << endl;
        cout << "prodi : " << mhs[i].prodi << endl;
        cout << "kelas : " << mhs[i].kelas << endl;
        cout << "==============================" << endl;
    }
}

void tambahAuto(int jumlah){
for(int i = 0; i < jumlah; i++){
int j = kodeProdi();
mhs[i].nama = namaCewek();
mhs[i].nim = nimAuto(j);
mhs[i].prodi = prodiAuto(j);
mhs[i].kelas = kelasAuto(j);
jumlah_mhs++;
}
}

void tambahMhs()
{
    bersih();
    string pilihan, nama, nim, prodi, kelas;
    
    
    for (int i = jumlah_mhs; i < sizeof(mhs) / sizeof(mahasiswa); i++)
    {
        cout << "data mahasiswa yang ke-" << i + 1 << endl;
        cout << "masukan nama mahasiswa: ";
        cin.ignore();
        getline(cin, nama);
        mhs[i].nama = nama;
        cout << "masukan nim: ";
        getline(cin, nim);
        mhs[i].nim = nim;
        cout << "masukan prodi: ";
        getline(cin, prodi);
        mhs[i].prodi = prodi;
        cout << "masukan kelas: ";
        getline(cin, kelas);
        mhs[i].kelas = kelas;
        cout << "mau menambahkan lagi? (y/n)" << endl;
        cin >> pilihan;
        jumlah_mhs++;
        if (pilihan == "n" || pilihan == "N")
        {
            break;
        }
    }
    cout << "data berhasil ditambahkan!\n";
    skip();
}

void ubahMhs()
{
    int no;
    string temp;
    bersih();
    
    if (jumlah_mhs == 0)
    {
        cout << "belum ada data, silakan tambahkan dulu!" << endl;
    }
    else{
    tampilkan_data();
    cout << "\npilih index data yang ingin di ubah : ";
    cin >> no;
    no --;
    bersih();
    cout << "silakan ubah sesuka hati\n";
    cout << "tekan Enter jika tidak ingin mengubah\n";
    cout << "nama lama  : " << mhs[no].nama << endl;
    cout << "nama baru  : ";
    cin.ignore();
    getline(cin, temp);
    if (!temp.empty()) mhs[no].nama = temp;
    
    cout << "nim lama   : " << mhs[no].nim << endl;
    cout << "nim baru   : ";
    getline(cin, temp);
    if (!temp.empty()) mhs[no].nim = temp;
    
    cout << "prodi lama : " << mhs[no].prodi << endl;
    cout << "prodi baru : ";
    getline(cin, temp);
    if (!temp.empty()) mhs[no].prodi = temp;
    
    cout << "kelas lama : " << mhs[no].kelas << endl;
    cout << "kelas baru : ";
    getline(cin, temp);
    if (!temp.empty()) mhs[no].kelas = temp;
    
    cout << "\nPerubahan data telah tersimpan" << endl;
    }
    skip();
}
void cariNIM(string nim)
{
    bool ketemu = false;
    for (int i = 0; i < sizeof(mhs) / sizeof(mahasiswa); i++)
    {
        if (mhs[i].nim == nim)
        {
            ketemu = true;
            cout << "data ditemukan!" << endl;
            cout << mhs[i].nama << endl;
            cout << mhs[i].nim << endl;
            cout << mhs[i].kelas << endl;
            cout << mhs[i].prodi << endl;
        }
    }
    if (ketemu == false)
    {
        cout << "\ndata tidak ditemukan!" << endl;
    }
    skip();
}

void cariNama(string nama)
{
    nama = kapital(nama);
    bool ketemu = false;
    for (int i = 0; i < sizeof(mhs) / sizeof(mahasiswa); i++)
    {
        if (kapital(mhs[i].nama) == nama)
        {
            ketemu = true;
            cout << "data ditemukan!" << endl;
            cout << mhs[i].nama << endl;
            cout << mhs[i].nim << endl;
            cout << mhs[i].kelas << endl;
            cout << mhs[i].prodi << endl;
        }
    }
    if (ketemu == false)
    {
        cout << "\ndata tidak ditemukan!" << endl;
    }
    skip();
}

void cariMhs()
{
    struct carimhs
    {
        string nama, nim, pilihan;
    };
    carimhs cari;

    bersih();

    cout << "ini adalah menu untuk mencari mahasiswa:\n";
    cout << "cari berdasarkan:\n";
    cout << "1.Nim\n";
    cout << "2.Nama\n";

    cout << "pilih menu : ";
    cin >> cari.pilihan;
    if (cari.pilihan == "1")
    {
        cout << "\nmasukan nim mahasiswa : ";
        cin >> cari.nim;
        cariNIM(cari.nim);
    }
    else if (cari.pilihan == "2")
    {
        cout << "\nmasukan nama mahasiswa : ";
        cin >> cari.nama;
        cariNama(cari.nama);
    }
    else
    {
        cout << "\npilhan tidak ditemukan\n";
        skip();
    }
}

void hapusMhs()
{
    int no;
    bersih();
    if (jumlah_mhs == 0)
    {
        cout << "belum ada data, silakan tambahkan dulu!" << endl;
    }
    else{
    tampilkan_data();
    cout << "masukan index ke berapa yang ingin dihapus: ";
    cin >> no;
    no --;
    for (int i = no; i < jumlah_mhs; i++){
    mhs[i].nama = mhs[i+1].nama;
    mhs[i].nim = mhs[i+1].nim;
    mhs[i].prodi = mhs[i+1].prodi;
    mhs[i].kelas = mhs[i+1].kelas;
    }
    jumlah_mhs--;
    cout << "\nData berhasil dihapus\n";
    }
    skip();
}

void menu()
{
    string pilihan;
    bersih();
    cout << "selamat datang!" << endl;
    cout << "apakah ingin menggunakan data dummy? (y/n)" << endl;
    cin >> pilihan;
    if (pilihan == "y" || pilihan == "Y")
    {
    int jumlah;
    cout << "berapa banyak data dummy yang ingin ditambahkan : ";
    cin >> jumlah;
        tambahAuto(jumlah);
        cout << "\ndata dummy telah ditambahkan!" << endl;
    }
    skip();
    do
    {
        bersih();
        warning();

        cout << "pilih menu dibawah ini!\n";
        cout << "1. tambah mahasiswa baru\n";
        cout << "2. ubah data mahasiswa\n";
        cout << "3. cari mahasiswa\n";
        cout << "4. hapus data mahasiswa\n";
        cout << "5. tampilkan semua data\n";
        cout << "pilihan: ";
        cin >> pilihan;
        if (pilihan == "1")
        {
            tambahMhs();
        }
        else if (pilihan == "2")
        {
            ubahMhs();
        }
        else if (pilihan == "3")
        {
            cariMhs();
        }
        else if (pilihan == "4")
        {
            hapusMhs();
        }
        else if (pilihan == "5")
        {
            tampilkan_data();
            skip();
        }
        else
        {
            if (pilihan != "alhamdulillah")
            {
                cout << "pilihan tidak valid!\n";
                skip();
            }
        }
    } while (pilihan != "alhamdulillah");
}

int main()
{
    menu();
    cout << "program berjalan dengan sukses!\n";
    skip();

    return 0;
}