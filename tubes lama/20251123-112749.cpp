#include <iostream>
#include <string>    //untuk merubah bilangan numerik menjadi string menggunakan fungsi to_string() 
#include <conio.h>    //untuk clear screen android/selain windows
#include <cstdlib>    //untuk fungsi random
using namespace std;

int jumlah_mhs;    //jumlah mahasiswa total
int indexTemp;
int indexProdi[6];
string tempIsi[999];    //jumlah mahasiswa per prodi
string tempData[999];

struct mahasiswa    //mengandung atribut dari mahasiswa
{
    string nama, nim, prodi, kelas;
};

mahasiswa mhs[10000]; //array dari mahasiswa diberi limit

string prodi[6] = {"Teknik Informatika","Sistem Informasi","Teknik Komputer","Ilmu Komputer","Teknologi Informasi","Rekayasa Perangkat Lunak"};
string kodeProdi[6] = {"INFOR-","SISFOR-","TKOM-","IKOM-","TEKFOR-","RPL-"};
//array untuk prodi dan kode prodinya

void bersih()    //fungsi untuk membersihkan layar
{
    //system("cls");
    clrscr();
    /*  NOTE !!
    khusus android gunakan clrscr()
    dan buatlah system("cls") menjadi komentar
    */
}

void skip()    //fungsi meminta konfirmasi dari user untuk melanjutkan program
{
    cin.ignore();
    cout << "\npress Enter to continue";
    cin.get();
}

void warning()    //pemberitahuan dari developer bahwa program ini masih beta
{
    cout << "!! Perhatian, Ini merupakan prototype\n   Versi final mungkin akan berbeda";
    cout << "\n\n!! Masukan kata kunci \"alhamdulillah\"\n   untuk keluar dari program\n\n";
    cout << "\n\n!! Versi ini masih beta \n"
         << endl;
}

string kapital(string teks)    //fungsi untuk mengubah kalimat menjadi kapital
{
    for (char &c : teks)
    {
        c = toupper(c);
    }
    return teks;
}

string namaCewek()    //fungsi mengembalikan nama cewek acak
{    // array nama depan
    string namaDepan[50] = {
        "Sari", "Ratna", "Dewi", "Ayu", "Putri", "Wulan", "Ningrum", "Raras", "Citra", "Arum",
        "Rani", "Melati", "Lestari", "Sekar", "Rahayu", "Rina", "Mega", "Larasti", "Rembulan", "Anjani",
        "Rengganis", "Kirana", "Yuni", "Larasati", "Dian", "Indah", "Risma", "Sinta", "Rika", "Tiara",
        "Fina", "Maya", "Bella", "Dara", "Nisa", "Bunga", "Lina", "Elisa", "Nada", "Mira",
        "Winda", "April", "Nadia", "Alya", "Tari", "Nirmala", "Vina", "Lia", "Hana", "Salsa"};
    // array nama tengah
    string namaTengah[50] = {
        "Kartika", "Wulandari", "Puspita", "Handayani", "Kinasih", "Ningrum", "Ratrani", "Sukesi", "Jayanti", "Laksmi",
        "Setyowati", "Pertiwi", "Anggraini", "Wening", "Ratri", "Cempaka", "Sundari", "Arimbi", "Sarasti", "Wahyuni",
        "Prameswari", "Sukmawati", "Rahayu", "Cahyani", "Rukmini", "Sundari", "Lestari", "Rindang", "Anggun", "Prawita",
        "Manik", "Pratiwi", "Asih", "Naraswari", "Rinanti", "Permatasari", "Weningtyas", "Ayuwangi", "Sasmita", "Pancarani",
        "Utami", "Hayuning", "Juwita", "Artiwi", "Savitri", "Lestiyani", "Widuri", "Samudra", "Permata", "Sukma"};
    // array nama belakang
    string namaBelakang[50] = {
        "Putri", "Wati", "Sari", "Lestari", "Handayani", "Rahmawati", "Puspitasari", "Anggraini", "Jayanti", "Ningrum",
        "Kartikasari", "Pratiwi", "Wulandari", "Rahayu", "Kinasih", "Cahyani", "Utami", "Dewanti", "Laksmi", "Sukmawati",
        "Sukesi", "Pertiwi", "Rukmini", "Ayuwangi", "Rinanti", "Savitri", "Larasati", "Ratrani", "Weningtyas", "Cempaka",
        "Sundari", "Manik", "Juwita", "Sarasti", "Permatasari", "Lestiyani", "Sasmita", "Prawita", "Hayuning", "Anggun",
        "Widyastuti", "Wahyuningsih", "Rindang", "Pancarani", "Permata", "Rinenggo", "Pudjiastuti", "Widuri", "Kartini", "Kusumawati"};
    // melakukan fungsi rand() agar nama yang keluar acak
    int d = rand() % 50;
    int t = rand() % 50;
    int b = rand() % 50;

    return namaDepan[d] + " " + namaTengah[t] + " " + namaBelakang[b];
}    //nilai kembalian(nama 3 kata) 

int acakProdi(){    //fungsi untuk mengacak prodi
return 1+(rand() % 6);
}

string nimAuto(int i){
string noProdi = to_string(i);    //mengubah integer menjadi string
if (i < 10){
noProdi = "0" + noProdi;    // jika kode prodi < 10 maka di depan nya harus ada 0
}
i --;
indexProdi[i]++;    // menambahkan jumlah mahasiswa per prodi karena nimnya sudah dibuat
int j = indexProdi[i];
string noMhs = to_string(j);
if (j < 10){
noMhs = "00" + noMhs;    // sama seperti kode prodi, kode indeks dari mahasiswa juga harus diawali 00 jika < 10 dan 0 jika < 100
}
else if(j < 100){
noMhs = "0" + noMhs;
}
return "25" + noProdi + noMhs;
}

string prodiAuto(int i){    // memberikan nama prodi acak yang sesuai dengan kode pada NIM
return prodi[i-1];
}

string kelasAuto(int i){     //fungsi untuk membuat kelas otomatis (A, B, C, dst.) 
i--;
char kKelas;
int j = indexProdi[i]-1;
int index = (j/10);    //masing2 kelas di beri limit 10 mahasiswa
kKelas = 'A' + index;    // memberikan huruf dari kelas mis. A, B, dst. 
return kodeProdi[i] + kKelas;
}

void clearTemp(){
    for (int i = 999; i > 0; i--){
    tempIsi[i-1] = tempIsi[i];
    }
}

void clearTempData(){
    for (int i = 999; i > 0; i--){
    tempData[i-1] = tempData[i];
    }
}

void pilihanIsi(string jenis, int pilihan, int kode = 0){
    bersih();
    clearTempData();
    indexTemp = 1;
    cout << "menampilkan data " << jenis << " " << tempIsi[pilihan-1] << endl << endl;
    if(kode == 1 || kode == 2){
    cout << "!!  index disini merujuk pada \n    index array aslinya\n\n";
    }
    for (int i = 0; i < jumlah_mhs; i++){
        if (jenis == "kelas"){
            if (mhs[i].kelas == tempIsi[pilihan-1]){
                if (kode == 2){
                    tempData[indexTemp-1] = mhs[i].nim;
                }
                cout << "data ke-" << indexTemp << endl;
                cout << "nama  : " << mhs[i].nama << endl;
                cout << "nim   : " << mhs[i].nim << endl;
                cout << "prodi : " << mhs[i].prodi << endl;
                cout << "kelas : " << mhs[i].kelas << endl;
                cout << "==============================" << endl;
                indexTemp++;
            }
        }
        else if (jenis == "prodi"){
            if (mhs[i].prodi == tempIsi[pilihan-1]){
                if (kode == 2){
                    tempData[indexTemp-1] = mhs[i].nim;
                }
                cout << "data ke-" << indexTemp << endl;
                cout << "nama  : " << mhs[i].nama << endl;
                cout << "nim   : " << mhs[i].nim << endl;
                cout << "prodi : " << mhs[i].prodi << endl;
                cout << "kelas : " << mhs[i].kelas << endl;
                cout << "==============================" << endl;
                indexTemp++;
            }
        }
    }
}

void tampilkanIsi(string jenis, int kode = 0){
    bersih(); 
    clearTemp();
    int input;
    indexTemp = 0;
    cout << "silakan pilih " << jenis << endl << endl;
    
    for (int i = 0; i < jumlah_mhs; i++){
        if (jenis == "kelas"){
            if (mhs[i].kelas != mhs[i+1].kelas){
                bool beda = true;
                for (int j = 0; j <= indexTemp; j++){
                    if (tempIsi[j] == mhs[i].kelas){
                        beda = false;
                        break;
                    }
                }
                if (beda){
                    cout << indexTemp+1 << ". " << mhs[i].kelas << endl;
                    tempIsi[indexTemp] = mhs[i].kelas;
                    indexTemp++;
                }
            }
        }
        else if (jenis == "prodi"){
            if (mhs[i].prodi != mhs[i+1].prodi){
                bool beda = true;
                for (int j = 0; j <= indexTemp; j++){
                    if (tempIsi[j] == mhs[i].prodi){
                        beda = false;
                        break;
                    }
                }
                if (beda){
                    cout << indexTemp+1 << ". " << mhs[i].prodi << endl;
                    tempIsi[indexTemp] = mhs[i].prodi;
                    indexTemp++;
                }
            }
        }
    }
    if(kode == 3){
    //hapusPilihan(jenis, input-1);
    return;
    }
    cout << "\nmasukan pilihan : ";
    cin >> input;
    pilihanIsi(jenis, input, kode);
    if(kode == 1 || kode == 2) return;
    skip();
}

void tampilkanSemua(int kode = 0)    // menampilkan semua data mahasiswa
{
    bersih();
    cout << "menampilkan semua data ...\n\n";
    for (int i = 0; i < jumlah_mhs; i++)    // looping untuk menampilkan semua data berdasarkan indeks pada jumlah_mhs
    {
        cout << "data ke-" << i + 1 << endl;
        cout << "nama  : " << mhs[i].nama << endl;
        cout << "nim   : " << mhs[i].nim << endl;
        cout << "prodi : " << mhs[i].prodi << endl;
        cout << "kelas : " << mhs[i].kelas << endl;
        cout << "==============================" << endl;
    }
    if(kode == 1 || kode == 2) return;
    skip();
}

void tampilkan_data(int kode = 0){
    bersih();
    string pilihan;
    if (jumlah_mhs == 0)    // akan keluar jika belum ada mahasiswa
    {
        cout << "belum ada data, silakan tambahkan dulu!" << endl;
        skip();
        return;
    }
    cout << "silakan pilih jenis tampilan data" << endl;
    cout << "1. tampilkan semua (awas ngeleg)" << endl;
    cout << "2. tampilkan berdasarkan kelas" << endl;
    cout << "3. tampilkan berdasarkan prodi" << endl;
    cout << "pilihan : ";
    cin >> pilihan;
    if (pilihan == "1") {
    tampilkanSemua(kode);
    }
    else if (pilihan == "2") tampilkanIsi("kelas", kode);
    else if (pilihan == "3") tampilkanIsi("prodi", kode);
    else{
    cout << "pilihan kamu tidak valid! " << endl;
    skip();
    }
}

void tambahManual()    // menambahkan data mahasiswa berdasarkam inputan user
{
    bersih();
    string pilihan, nama, nim, prodi, kelas;
    
    
    for (int i = jumlah_mhs; i < sizeof(mhs) / sizeof(mahasiswa); i++)    // dibuat looping agar dapat membuat beberapa data mahasiswa sekaligus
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
        cout << "mau menambahkan lagi? (y/n)" << endl;    // konfirmasi apakah ingin membuat data baru lagi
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

void tambahAuto(){    //fitur auto agar membuat data dummy tidak manual
int jumlah;
bersih();
    cout << "masukan jumlah data dummy yang ingin ditambahkan : ";
    cin >> jumlah;
    jumlah += jumlah_mhs;
for(int i = jumlah_mhs; i < jumlah; i++){
    int j = acakProdi();
    mhs[i].nama = namaCewek();
    mhs[i].nim = nimAuto(j);
    mhs[i].prodi = prodiAuto(j);
    mhs[i].kelas = kelasAuto(j);
    jumlah_mhs++;
}
    cout << "\ndata dummy berhasil ditambahkan\n";
    skip();
}
void tambahMhs(){
string pilihan;
bersih();
cout << "silakan pilih metode tambah data\n";
cout << "1. tambah data satuan (manual)\n";
cout << "2. tambah data dummy (otomatis)\n";
cout << "pilihan : ";
cin >> pilihan;
if(pilihan == "1") tambahManual();
else if(pilihan == "2") tambahAuto();
else{
cout << "pilihan tidak valid!\n\n";
skip();
}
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
    tampilkan_data(1);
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

bool cekNama(string nama, string dicari){
    if (dicari.length() > nama.length()) return false;
    for (int i = 0; i <= nama.length() - dicari.length(); i++){
        bool ketemu = true;
        for (int j = 0; j < dicari.length(); j++){
            if (nama[i + j] != dicari[j]){
            ketemu = false;
            break;
            }
        }
        if (ketemu) return true;
    }
    return false;
}

void cariNama(string dicari)
{   
    bersih();
    bool ketemu;
    int index = 0;
    dicari = kapital(dicari);
    cout << endl;
    for (int i = 0; i < jumlah_mhs; i++){
        string nama = kapital(mhs[i].nama);
        if (cekNama(nama, dicari)){
            index++;
            cout << "data ke-" << index << endl;
            cout << "nama  : " << mhs[i].nama << endl;
            cout << "nim   : " << mhs[i].nim << endl;
            cout << "prodi : " << mhs[i].prodi << endl;
            cout << "kelas : " << mhs[i].kelas << endl;
            cout << "==============================" << endl;
            ketemu = true;
        }
    }
    if (ketemu){
        cout << "\nsebanyak " << index << " data ditemukan!\n";
    }
    else if (!ketemu){
            cout << "data tidak ditemukan!" << endl;
        }
    skip();
}

void cariMhs()
{
    bersih();
    string pilihan, nama, nim;
    if (jumlah_mhs == 0)    // akan keluar jika belum ada mahasiswa
    {
        cout << "belum ada data, silakan tambahkan dulu!" << endl;
        skip();
        return;
    }
    cout << "ini adalah menu untuk mencari mahasiswa:\n";
    cout << "cari berdasarkan:\n";
    cout << "1.Nim\n";
    cout << "2.Nama\n";

    cout << "pilih menu : ";
    cin >> pilihan;
    if (pilihan == "1")
    {
        cout << "\nmasukan nim mahasiswa : ";
        cin >> nim;
        cariNIM(nim);
    }
    else if (pilihan == "2")
    {
        cout << "\nmasukan nama mahasiswa : ";
        cin >> nama;
        cariNama(nama);
    }
    else
    {
        cout << "\npilhan tidak ditemukan\n";
        skip();
    }
}

void hapusPilihan(string jenis){
    int index, j;
    tampilkanIsi(jenis, 3);
    cout << "masukan index " << jenis << " yang ingin dihapus: ";
    cin >> index;
    for (int i = 0; i < jumlah_mhs; i++){
    if (jenis == "kelas"){
        if (mhs[i].kelas == tempIsi[index-1]){
            j = i;
            for (j; j < jumlah_mhs; j++){
                mhs[j].nama = mhs[j+1].nama;
                mhs[j].nim = mhs[j+1].nim;
                mhs[j].prodi = mhs[j+1].prodi;
                mhs[j].kelas = mhs[j+1].kelas;
            }
            jumlah_mhs--;
            i--;
        }
    }
    if (jenis == "prodi"){
        if (mhs[i].prodi == tempIsi[index-1]){
            int j = i;
            for (j; j < jumlah_mhs; j++){
                mhs[j].nama = mhs[j+1].nama;
                mhs[j].nim = mhs[j+1].nim;
                mhs[j].prodi = mhs[j+1].prodi;
                mhs[j].kelas = mhs[j+1].kelas;
            }
            jumlah_mhs--;
            i--;
        }
    }
    }
    //jumlah_mhs--;
    cout << "\nData " << jenis << " " << tempIsi[index-1] << " berhasil dihapus\n";
}

void hapusSemua(){
    for (int i = jumlah_mhs; i > 0; i--){
    mhs[i-1].nama = mhs[i].nama;
    mhs[i-1].nim = mhs[i].nim;
    mhs[i-1].prodi = mhs[i].prodi;
    mhs[i-1].kelas = mhs[i].kelas;
    jumlah_mhs--;
    }
    cout << "\nSEMUA DATA berhasil dihapus\n";
}

void hapusSatuan()
{
    int no;
    bersih();
    tampilkan_data(2);
    cout << "masukan index ke berapa yang ingin dihapus: ";
    cin >> no;
    if (indexTemp > 0){
        for(int i = 0; i < jumlah_mhs; i++){
            if (mhs[i].nim == tempData[no-1]){
                no = i+1;
                break;
            }
        }
    }
    no--;
    for (int i = no; i < jumlah_mhs; i++){
    mhs[i].nama = mhs[i+1].nama;
    mhs[i].nim = mhs[i+1].nim;
    mhs[i].prodi = mhs[i+1].prodi;
    mhs[i].kelas = mhs[i+1].kelas;
    }
    jumlah_mhs--;
    cout << "\nData berhasil dihapus\n";
}

void hapusMhs(){
    string pilihan;
    bersih();
    if (jumlah_mhs == 0)
    {
        cout << "belum ada data, silakan tambahkan dulu!" << endl;
        skip();
        return;
    }
    cout << "pilih jenis pengapusan data\n";
    cout << "1. hapus data satu mahasiswa\n";
    cout << "2. hapus semua data 1 prodi\n";
    cout << "3. hapus semua data 1 kelas\n";
    cout << "4. hapus semua data mahasiswa\n";
    cin >> pilihan;
    if(pilihan == "1") hapusSatuan();
    else if(pilihan == "2") hapusPilihan("prodi");
    else if(pilihan == "3") hapusPilihan("kelas");
    else if(pilihan == "4") hapusSemua();
    skip();
}

void menu()
{
    string pilihan;
    bersih();
    cout << "selamat datang!\n\n";
    do
    {
        bersih();
        warning();

        cout << "pilih menu dibawah ini!\n";
        cout << "1. tambah mahasiswa baru\n";
        cout << "2. ubah data mahasiswa\n";
        cout << "3. cari mahasiswa\n";
        cout << "4. hapus data mahasiswa\n";
        cout << "5. tampilkan data mahasiswa\n";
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
    cout << "\nprogram berjalan dengan sukses!\n";
    skip();

    return 0;
}