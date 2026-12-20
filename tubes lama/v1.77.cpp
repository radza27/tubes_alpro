#include <iostream>
#include <fstream>
#include <string>    //untuk merubah bilangan numerik menjadi string menggunakan fungsi to_string() 
#include <conio.h>    //untuk clear screen android/selain windows
#include <cstdlib>    //untuk fungsi random
using namespace std;

const int batas = 987978;
bool hapusJenis = false, ubah_hapus = false;
int jumlah_mhs;    //jumlah mahasiswa total
int indexTemp;
int indexProdi[100][100][100];
string tempIsi[batas];    //jumlah mahasiswa per prodi
string tempData[batas];

struct mahasiswa    //mengandung atribut dari mahasiswa
{
    string nama, nim, jurusan, prodi, kelas;
    char gender;
    int umur, tahun;
    float ipk;
};

mahasiswa mhs[batas]; //array dari mahasiswa diberi limit

string jurusan[6] = {"Informatika","Teknik","Kesehatan","Hukum","Ilmu Budaya","Ekonomi dan Bisnis"};
string prodi[6][6] = {{"Teknik Informatika","Sistem Informasi","Teknik Komputer","Ilmu Komputer",
    "Teknologi Informasi","Rekayasa Perangkat Lunak"},{"Teknik Mesin","Teknik Sipil","Teknik Elektro",
    "Teknik Industri","Perancangan Manufaktur","Perancangan Arsitektur"},{"Kedokteran","Keperawatan",
    "Kebidanan","Kesehatan Masyarakat","Ahli Gizi","Farmasi"},{"Ilmu Hukum","Hukum Pidana","Hukum Perdata",
    "Hukum Tata Negara","Hukum Administrasi Negara","Hukum Internasional"},{"Sastra Indonesia",
    "Sastra Inggris","Sastra Jawa","Sastra Sunda","Sastra Jepang","Sastra Arab"},{"Manajemen","Akuntansi",
    "Ekonomi Pembangunan","Bisnis Digital","Kewirausahaan","Keuangan dan Perbankan"}};
string kodeProdi[6][6] = {{"INFOR-","SISFOR-","TKOM-","IKOM-","TINFOR-","RPL-"},{"TM-","TSIP-","ELEK-","INDUS-",
    "MANUF-","ARSI-"},{"KDR-","KPR-","KBD-","KESMAS-","AGZ-","FARM-"},{"IHUM-","HPID-","HPDT-","TANEG-","ADNEG-","HI-"},
    {"SASIND-","SASING-","SASWA-","SASDA-","SASJEP-","SASARB-"},{"MNJ-","AKT-","EKPBG-","BISDIG-","KWRUS-","KEUPBA-"}};
//array untuk prodi dan kode prodinya

void bersih()    //fungsi untuk membersihkan layar
{
    //system("cls");
    system("clear");
    //cout << "\033[2J\033[1;1H";
    /*  NOTE !!
    khusus android gunakan system("clear")
    dan buatlah system("cls") menjadi komentar
    */
}

void skip()    //fungsi meminta konfirmasi dari user untuk melanjutkan program
{
    //cin.ignore();
    cout << "\npress Enter to continue";
    cin.get();
}

void warning()    //pemberitahuan dari developer bahwa program ini masih beta
{
    cout << "!! Perhatian, Ini merupakan versi beta\n   Versi final mungkin akan berbeda\n\n";
    cout << "!! Versi saat ini: v1.7\n" << endl;
}

void invalid(){
    cout << "\nPilihan/Input Tidak Valid!\n";
    cout << "Harap Masukan Sesuai Perintah!\n";
}

// ==============  FUNGSI ALAT BANTU

string kapital(string teks)    //fungsi untuk mengubah kalimat menjadi kapital
{
    for (char &c : teks)
    {
        if (c >= 'a' && c <= 'z') {  // jika huruf kecil
            c = c - 32;              // ubah ke huruf besar
        }
    }
    return teks;
}

bool cumaAngka(string teks) {
    if (teks.empty()) return false;
    for (char c : teks) 
    {
        if (c < '0' || c > '9')
        {
            return false;
        }    
    }
    return true;
}

bool cumaHuruf(string teks, int kode = 0) 
{
    if (teks.empty()) return false;
    for (char c : teks) 
    {
        if (kode == 1){
            if (c == '-') continue;
        }
        if (kode == 0){
            if (c == ' ') continue;
        }
        if (c >= 'A' && c <= 'Z') continue;
        if (c >= 'a' && c <= 'z') continue;
        return false;
    }
    return true;
}

int keIntejer(string teks) 
{
    int hasil = 0;
    for (char c : teks) 
    {
        int digit = c - '0';       
        hasil = hasil * 10 + digit; 
    }
    return hasil;
}

string keSetring(int angka) 
{
    string teks;
    if (angka == 0) return "0";
    while (angka > 0) 
    {
        int digit = angka % 10;
        teks += char('0' + digit);
        angka /= 10;
    }
    string hasil = "";
    for (int i = teks.size() - 1; i >= 0; i--) 
    {
        hasil += teks[i];
    }
    return hasil;
}

// ==============  FUNGSI SIMPAN DAN MUAT DATA

void muat_data() {
    ifstream file("data.txt");
    
    if (!file.is_open()) {
        cout << "File belum ada, mulai dari kosong.\n";
        skip();
        return;
    }
    
    while (true) {
        if (!getline(file, mhs[jumlah_mhs].nama)){
            break;}
            
        file >> mhs[jumlah_mhs].gender;
        file >> mhs[jumlah_mhs].umur;
        file >> mhs[jumlah_mhs].tahun;
        file >> mhs[jumlah_mhs].ipk;
        file.ignore();
        getline(file, mhs[jumlah_mhs].nim);
        getline(file, mhs[jumlah_mhs].jurusan);
        getline(file, mhs[jumlah_mhs].prodi);
        getline(file, mhs[jumlah_mhs].kelas);
        
        jumlah_mhs++;
    }
    file.close();
}

void simpan_data() {
    ofstream file("data.txt");

    for (int i = 0; i < jumlah_mhs; i++) {
        file << mhs[i].nama << "\n";
        file << mhs[i].gender << "\n";
        file << mhs[i].umur << "\n";
        file << mhs[i].tahun << "\n";
        file << mhs[i].ipk << "\n";
        file << mhs[i].nim << "\n";
        file << mhs[i].jurusan << "\n";
        file << mhs[i].prodi << "\n";
        file << mhs[i].kelas << "\n";
    }

    file.close();
}

// ==============  DATA DUMMY NAMA PRODI DAN KODE KELAS

string namaCewek()    //fungsi mengembalikan nama cewek acak
{    // array nama depan
        string namaDepan[50] = {
    "Aaliyah","Adelina","Adinda","Alesha","Alisha",
    "Ameera","Anindya","Arsya","Aurelia","Azzahra",
    "Bella","Caitlyn","Callista","Carissa","Celine",
    "Chelsea","Chika","Claire","Cindy","Dahlia",
    "Davina","Delisha","Eileen","Elora","Evelyn",
    "Fadhila","Fanny","Felisha","Gisella","Ghina",
    "Haura","Indira","Jasmine","Kayla","Keira",
    "Lavina","Livia","Maura","Meisya","Nadira",
    "Nayla","Nayrina","Priscilla","Qianna","Rania",
    "Safira","Salma","Talitha","Vania","Zahira"
};

    // array nama tengah
    string namaTengah[50] = {
    "Alya", "Anisa", "Aqeela", "Ardita", "Adiva",
    "Belinda", "Berliana", "Cahaya", "Cassandra", "Ceria",
    "Damaira", "Dewinta", "Eriska", "Elvira", "Elmira",
    "Farella", "Fathia", "Fiorenza", "Ghania", "Grisel",
    "Hafiza", "Hanifa", "Hazel", "Indah", "Isvara",
    "Jelita", "Jeliana", "Kadira", "Kamila", "Larissa",
    "Lunaria", "Mahira", "Malika", "Nailah", "Nadifa",
    "Nayesha", "Olivia", "Orlin", "Pavita", "Qaisya",
    "Qanita", "Rafaela", "Ravina", "Samira", "Salsabila",
    "Tazkia", "Tsurayya", "Valerie", "Zalina", "Zamira"
};
    // array nama belakang
    string namaBelakang[50] = {
    "Anindita", "Azzahra", "Bahriyani", "Cendikia", "Damayanti",
    "Ekananda", "Fatimah", "Ghassani", "Harumi", "Iskandari",
    "Juwita", "Kartasasmita", "Lestari", "Maheswari", "Nandita",
    "Oktaviani", "Prameswari", "Qalbi", "Rachmania", "Sakinah",
    "Syahira", "Tandriyani", "Utami", "Virdiana", "Widiastuti",
    "Yasminah", "Zhafira", "Nirmala", "Putriyana", "Rahayu",
    "Anggraeni", "Auliansyah", "Kusumadewi", "Muliani", "Najmira",
    "Permatasari", "Ramadhani", "Suryani", "Tiara", "Ulfa",
    "Wulaningrum", "Yuliani", "Ardiyani", "Sarasvati", "Maulida",
    "Azkiya", "Nurjannah", "Kiranasari", "Safitri", "Rahmania"
};
    // melakukan fungsi rand() agar nama yang keluar acak
    int d = rand() % 50;
    int t = rand() % 50;
    int b = rand() % 50;

    return namaDepan[d] + " " + namaTengah[t] + " " + namaBelakang[b];
}    //nilai kembalian(nama 3 kata) 

string namaCowok(){
    string namaDepan[50] = {
    "Rizky", "Farel", "Dimas", "Reza", "Rafli",
    "Fauzan", "Ilham", "Naufal", "Hilmi", "Gilang",
    "Arya", "Bagas", "Putra", "Raka", "Fadlan",
    "Hanif", "Zidan", "Syahrul", "Aksa", "Fathan",
    "Javier", "Rafi", "Kevin", "Yusuf", "Adriel",
    "Abian", "Marvel", "Hafiz", "Devan", "Nixon",
    "Rayhan", "Iqbal", "Daiva", "Mustamiin", "Rapa",
    "Darren", "Selvino", "Kaysan", "Ariel", "Vano",
    "Aryo", "Zaki", "Arvino", "Firo", "Kendra",
    "Naldo", "Revan", "Vernando", "Aksal", "Kenzo"};
    
    string namaTengah[50] = {
    "Aditya", "Pratama", "Bintang", "Maulana", "Saputra",
    "Alfarizi", "Ramdhan", "Wirawan", "Nugraha", "Pranata",
    "Satria", "Kusuma", "Mahendra", "Eka", "Dharma",
    "Wibowo", "Sentosa", "Fadhillah", "Yudha", "Raihan",
    "Ananda", "Fakhri", "Fauzi", "Kurniawan", "Wicaksono",
    "Naufani", "Gumilang", "Aryasena", "Dwi", "Tri",
    "Jatmiko", "Utama", "Adnan", "Fariq", "Haikal",
    "Ramadhan", "Najib", "Rizqullah", "Satriyo", "Sanjaya",
    "Fayyadh", "Akmal", "Arfandi", "Wisesa", "Alamsyah",
    "Prakoso", "Fathur", "Haqqi", "Aryaputra", "Dirgantara"};
    
    string namaBelakang[50] = {
    "Altaira", "Mahesya", "Ardava", "Nayandra", "Pradipta",
    "Ravindra", "Alviano", "Maheswara", "Evander", "Aleyandro",
    "Zafran", "Ravenzo", "Averin", "Elvano", "Ferland",
    "Marcellio", "Agnar", "Devansyah", "Xavero", "Almero",
    "Brayandra", "Daviano", "Ranzio", "Kairuva", "Arvento",
    "Revano", "Skyandra", "Raynero", "Fiorenzo", "Valiano",
    "Sanjero", "Ardiano", "Zaviano", "Erlandio", "Alvarino",
    "Navaro", "Kenrivo", "Ezandro", "Vandero", "Ravino",
    "Diorenzo", "Averio", "Syandero", "Maevandro", "Renanto",
    "Zaynara", "Arseno", "Kalvero", "Caviro", "Ranvero"};

    int d = rand() % 50;
    int t = rand() % 50;
    int b = rand() % 50;

    return namaDepan[d] + " " + namaTengah[t] + " " + namaBelakang[b];
}

char genderAuto(int i){
if (i == 1) return 'P';
else return 'L';
}

string namaAuto(int i){
if (i == 1) return namaCewek();
else return namaCowok();
}

string nimAuto(int thn, int jur, int prod){
thn = 25-thn;
jur ++;
prod ++;
string noTahun = keSetring(thn);
string noProdi = keSetring(jur) + keSetring(prod);    //mengubah integer menjadi string
if (jur == 0){
noProdi = "0" + noProdi;    // jika kode prodi < 10 maka di depan nya harus ada 0
}
indexProdi[thn][jur][prod]++;
int j = indexProdi[thn][jur][prod];
string noMhs = keSetring(j);
if (j < 10){
noMhs = "00" + noMhs;    // sama seperti kode prodi, kode indeks dari mahasiswa juga harus diawali 00 jika < 10 dan 0 jika < 100
}
else if(j < 100){
noMhs = "0" + noMhs;
}
return noTahun + noProdi + noMhs;
}

string kelasAuto(int thn, int jur, int prod){     //fungsi untuk membuat kelas otomatis (A, B, C, dst.) 
char kKelas;
thn = 25-thn;
jur ++;
prod ++;
int j = indexProdi[thn][jur][prod]-1;
int index = (j/10);    //masing2 kelas di beri limit 10 mahasiswa
kKelas = 'A' + index;    // memberikan huruf dari kelas mis. A, B, dst. 
if(jur > 5 || prod > 5){
return string("CUSTOM-") + kKelas;
}
return kodeProdi[jur-1][prod-1] + kKelas;
}

float ipkAuto(){
int i = (rand() % 400);
for (i; i < 250; i += 100);
if(i % 10 == 0) i++;
float f = i;
return f/100;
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

// ==============  FUNGSI MENAMPILKAN DATA

void daftar_data(string jenis, int pilihan){
    bersih();
    clearTempData();
    indexTemp = 0;
    cout << "menampilkan data " << jenis << " " << tempIsi[pilihan-1] << endl << endl;
    for (int i = 0; i < jumlah_mhs; i++){
        bool cocok = false;
        if ((jenis == "kelas") && (mhs[i].kelas == tempIsi[pilihan-1])){
            cocok = true;
        }
        else if ((jenis == "prodi") && (mhs[i].prodi == tempIsi[pilihan-1])){
            cocok = true;
        }
        else if ((jenis == "jurusan") && (mhs[i].jurusan == tempIsi[pilihan-1])){
            cocok = true;
        }
        else if ((jenis == "angkatan") && (keSetring(mhs[i].tahun) == tempIsi[pilihan-1])){
            cocok = true;
        }
        else if ((jenis == "umur") && (keSetring(mhs[i].umur) == tempIsi[pilihan-1])){
            cocok = true;
        }
        if (cocok){
            tempData[indexTemp] = mhs[i].nim;
        cout << "data ke-" << indexTemp+1 << endl;
        cout << "Nama     : " << mhs[i].nama << endl;
        cout << "Gender   : " << mhs[i].gender << endl;
        cout << "Umur     : " << mhs[i].umur << " tahun" << endl;
        cout << "Angkatan : " << mhs[i].tahun << endl;
        cout << "NIM      : " << mhs[i].nim << endl;
        cout << "Jurusan  : " << mhs[i].jurusan << endl;
        cout << "Prodi    : " << mhs[i].prodi << endl;
        cout << "Kelas    : " << mhs[i].kelas << endl;
        cout << "IPK      : " << mhs[i].ipk << endl;
        cout << "==============================" << endl;
            indexTemp++;
        }
    }
    if ((hapusJenis) || (ubah_hapus)){
    return;
    }
    skip();
}

void daftar_isi(string jenis){
    bersih(); 
    clearTemp();
    int input;
    string temp;
    bool beda;
    indexTemp = 0;
    cout << "silakan pilih " << jenis << endl << endl;
    
    for (int i = 0; i < jumlah_mhs; i++)
    {
        beda = false;
        if ((jenis == "kelas") && (mhs[i].kelas != mhs[i+1].kelas)){
            temp = mhs[i].kelas;
            beda = true;
        }
        else if ((jenis == "prodi") && (mhs[i].prodi != mhs[i+1].prodi)){
            temp = mhs[i].prodi;
            beda = true;
        }
        else if ((jenis == "jurusan") && (mhs[i].jurusan != mhs[i+1].jurusan)){
            temp = mhs[i].jurusan;
            beda = true;
        }
        else if ((jenis == "angkatan") && (mhs[i].tahun != mhs[i+1].tahun)){
            temp = keSetring(mhs[i].tahun);
            beda = true;
        }
        else if ((jenis == "umur") && (mhs[i].umur != mhs[i+1].umur)){
            temp = keSetring(mhs[i].umur);
            beda = true;
        }
        for (int j = 0; j <= indexTemp; j++){
            if (tempIsi[j] == temp){
                beda = false;
                break;
            }
        }
        if (beda){
            cout << indexTemp+1 << ". " << temp << endl;
            tempIsi[indexTemp] = temp;
            indexTemp++;
        }
    }
    if(hapusJenis) return;    
    cout << "\nKetik 0 untuk kembali ke menu utama\n\n";
    cout << "masukan pilihan : ";
    getline(cin, temp);
    if (!cumaAngka)
    {
        bersih();
        invalid();
        ubah_hapus = 0;
        skip();
        return;
    }
    else if(temp == "0") 
    {
        ubah_hapus = 0;
        return;
    }
    input = keIntejer(temp);
    if((input < 1) || (input > indexTemp))
    {
        bersih();
        invalid();
        ubah_hapus = 0;
        skip();
        return;
    }
    daftar_data(jenis, input);
}

void tampilkan_semua()
{
    bersih();
    int j = 1;
    cout << "menampilkan semua data ...\n\n";
    for (int i = 0; i < jumlah_mhs; i++)    // looping untuk menampilkan semua data berdasarkan indeks pada jumlah_mhs
    {
        cout << "data ke-" << i + 1 << endl;
        cout << "Nama     : " << mhs[i].nama << endl;
        cout << "Gender   : " << mhs[i].gender << endl;
        cout << "Umur     : " << mhs[i].umur << " tahun" << endl;
        cout << "Angkatan : " << mhs[i].tahun << endl;
        cout << "NIM      : " << mhs[i].nim << endl;
        cout << "Jurusan  : " << mhs[i].jurusan << endl;
        cout << "Prodi    : " << mhs[i].prodi << endl;
        cout << "Kelas    : " << mhs[i].kelas << endl;
        cout << "IPK      : " << mhs[i].ipk << endl;
        cout << "==============================" << endl;
        
        if (i+1 == j*50){
            cout << "\nmenampilkan " << j*50 << " dari " << jumlah_mhs << " data\n";
            j++;
            skip();
            cout << endl;
        }
    }
    if ((hapusJenis) || (ubah_hapus)) return;
    skip();
}

void tampilkan_data(){
    bersih();
    string pilihan;
    if (jumlah_mhs == 0)    // akan keluar jika belum ada mahasiswa
    {
        cout << "belum ada data, silakan tambahkan dulu!" << endl;
        skip();
        return;
    }
    cout << "silakan pilih jenis tampilan data\n" << endl;
    cout << "1. Tampilkan semua (awas ngeleg)" << endl;
    cout << "2. Tampilkan berdasarkan kelas" << endl;
    cout << "3. Tampilkan berdasarkan prodi" << endl;
    cout << "4. Tampilkan berdasarkan jurusan" << endl;
    cout << "5. Tampilkan berdasarkan angkatan" << endl;
    cout << "6. Tampilkan berdasarkan umur" << endl;
    cout << "7. Kembali ke menu utama\n" << endl;
    cout << "pilihan : ";
    getline(cin, pilihan);
    if (pilihan == "1") {
    tampilkan_semua();
    }
        else if (pilihan == "2") daftar_isi("kelas");
        else if (pilihan == "3") daftar_isi("prodi");
        else if (pilihan == "4") daftar_isi("jurusan");
        else if (pilihan == "5") daftar_isi("angkatan");
        else if (pilihan == "6") daftar_isi("umur");
        else if (pilihan == "7") 
        {
            ubah_hapus = 0;
            hapusJenis = 0;
            return;
        }
    else
    {
        bersih();
        invalid();
        skip();
        ubah_hapus = 0;
        hapusJenis = 0;
        return;
    }
}

bool cekNim(string nim){
if(jumlah_mhs == 0) return false;
for(int i = 0; i < jumlah_mhs; i++)
    {
        if(mhs[i].nim == nim) 
        {
            return false;
        }
    }
return true;
}

void error(){
    cout << "\nERROR !!\n";
    cout << "Gagal menambahkan data Mahasiswa\n";
    cout << "TRY AGAIN WITH ANOTHER INPUT PLEASE !!\n\n";
}

void tambahManual()    // menambahkan data mahasiswa berdasarkam inputan user
{
    bersih();
    string pilihan, nama, nim, prodi, kelas;
    
    
    for (int i = jumlah_mhs; i < sizeof(mhs) / sizeof(mahasiswa); i++)    // dibuat looping agar dapat membuat beberapa data mahasiswa sekaligus
    {
        cout << "data mahasiswa yang ke-" << i + 1 << endl;
        cout << "masukan nama mahasiswa: ";
        getline(cin, nama);
        mhs[i].nama = nama;
        cout << "masukan nim: ";
        getline(cin, nim);
        cekNim(nim);
        if (!cekNim(nim) && jumlah_mhs > 0){
        error();
        cout << "NIM ini sudah digunakan, silakan masukan NIM lain.\n";
        return;
        }
        mhs[i].nim = nim;
        cout << "masukan prodi: ";
        getline(cin, prodi);
        mhs[i].prodi = prodi;
        cout << "masukan kelas: ";
        getline(cin, kelas);
        mhs[i].kelas = kelas;
        cout << "mau menambahkan lagi? (y/n)" << endl;    // konfirmasi apakah ingin membuat data baru lagi
        getline(cin, pilihan);
        jumlah_mhs++;
        if (pilihan == "n" || pilihan == "N")
        {
            break;
        }
        else if(pilihan != "y" || pilihan != "Y"){
            invalid();
            cout << "\ndata berhasil ditambahkan!\n";
            return;
        }
    }
    cout << "\ndata berhasil ditambahkan!\n";
    //skip();
}

void tambahAuto(int gender = 0, int umur = 0, int tahun = 0, string Jurusan = "", string Prodi = ""){    //fitur auto agar membuat data dummy tidak manual
int jumlah;
string temp;

    while (true){
    bersih();
    cout << "masukan jumlah data dummy yang ingin ditambahkan (max. 100)\n";
    cout  << "jumlah  : ";
    getline(cin, temp);
    if(!cumaAngka(temp))
    {
        invalid();
        skip();
    }
    jumlah = keIntejer(temp);
    if(jumlah > 100) {
        cout << "\njangan banyak2 boss nanti ngeleg\n";
        skip();
    }
    else break;
    }
    bersih();
    cout << "\nsebanyak " << jumlah << " data dummy berhasil ditambahkan\n";
    jumlah += jumlah_mhs;
for(int i = jumlah_mhs; i < jumlah; i++){

    int prod = rand()%6;
    int jur = rand()%6;
    int thn = rand()%6;
    int cwk = rand()%2;
    
    if (gender != 0){
        cwk = gender - 1;
    }
    if (tahun != 0){
        thn = tahun-1;
    }
    
    mhs[i].nama = namaAuto(cwk);
    mhs[i].gender = genderAuto(cwk);
    if (umur != 0){
        mhs[i].umur = umur;
    }
    else{
        mhs[i].umur = 17+thn+(rand()%3);
    }
    if (!Prodi.empty()){
        mhs[i].prodi = Prodi;
        for (int i = 0; i < 6; i++){
            bool cocok = 0;
            for (int j = 0; j < 6; j++){
                if(prodi[i][j] == Prodi){
                    prod = j;
                    jur = i;
                    cocok = 1;
                    break;
                }
            }
            if (cocok) break;
            else if(!cocok){
                prod = 8;
            }
        }
    }
    else{
        mhs[i].prodi = prodi[jur][prod];
    }
    if (!Jurusan.empty()){
        mhs[i].jurusan = Jurusan;
        for (int i = 0; i < 6; i++){
            if(jurusan[i] == Jurusan){
                jur = i;
                break;
            }
            else{
                jur = 8;
            }
        }
    }
    else{
        mhs[i].jurusan = jurusan[jur];
    }
    
    mhs[i].tahun = 2025-thn;
    mhs[i].nim = nimAuto(thn, jur, prod);
    mhs[i].kelas = kelasAuto(thn, jur, prod);
    mhs[i].ipk = ipkAuto();
    jumlah_mhs++;
}
}

void pesanSemiAuto(){
    cout << "kosongkan jika tidak ada ketentuan\n" << endl;
    cout << "ketik 0 untuk kembali ke menu utama\n" << endl;
}

bool validasi_input(string jenis, string temp){
    if(jenis == "jurprod" && cumaHuruf(temp)) return 1;
    else if((jenis == "tahun" && cumaAngka(temp)) && (keIntejer(temp) >= 2015 && keIntejer(temp) <= 2025)){
        return 1;
    } 
    else if((jenis == "umur" && cumaAngka(temp)) && (keIntejer(temp) >= 17 && keIntejer(temp) <= 25)){
        return 1;
    } 
    else if((jenis == "gender" && cumaAngka(temp)) && (keIntejer(temp) >= 1 && keIntejer(temp) <= 3)){
        return 1;
    } 
    else if(jenis == "gender" && temp.empty()) return 0;
    else if((jenis == "nim" && cumaAngka(temp)) && temp.length() < 8) return 1;
    else if((jenis == "kelas" && cumaHuruf(temp, 1)) && temp.length() < 11) return 1;
    else if(temp.empty() || temp == "0") return 1;
    
    return 0;
}

void tambahAutoInput(){
    bersih();
    string temp, jurusan, prodi;
    int tahun, umur, gender = 0;
    
    do{
        bersih();
        cout << "Pilih Jenis Gender : \n" << endl;
        cout << "1. Laki-Laki" << endl;
        cout << "2. Perempuan" << endl;
        cout << "3. Random" << endl;
        cout << "0. Ke menu utama\n" << endl;
        cout << "pilihan : ";
        getline(cin, temp);
        if (temp == "1"){
            gender = keIntejer(temp);
        }
        else if (temp == "2"){
            gender = keIntejer(temp);
        }
        else if (!validasi_input("gender", temp)){
            invalid();
            skip();
        }
    } while(!validasi_input("gender", temp));
    if(temp == "0"){
        return;
    }
    
    do{
        bersih();
        pesanSemiAuto();
        cout << "!! Inputkan hanya HURUF dan SPASI\n" << endl;
        cout << "Tentukan Jurusan : ";
        getline(cin, temp);
        if (validasi_input("jurprod", temp) && (!temp.empty())){
        jurusan = temp;
        }
        else if (!validasi_input("jurprod", temp)){
            invalid();
            skip();
        }
    } while(!validasi_input("jurprod", temp));
    if(temp == "0"){
        return;
    }
    
    do{
        bersih();
        pesanSemiAuto();
        cout << "!! Inputkan hanya HURUF dan SPASI\n" << endl;
        cout << "Tentukan Prodi : ";
        getline(cin, temp);
        if (validasi_input("jurprod", temp) && (!temp.empty())){
        prodi = temp;
        }
        else if (!validasi_input("jurprod", temp)){
            invalid();
            skip();
        }
    } while(!validasi_input("jurprod", temp));
    if(temp == "0"){
        return;
    }
     
    do{
        bersih();
        pesanSemiAuto();
        cout << "!! Inputkan hanya ANGKA antara 2015-2025\n" << endl;
        cout << "Tentukan Angkatan (Tahun Masuk) : ";
        getline(cin, temp);
        if (validasi_input("tahun", temp) && (!temp.empty())){
            tahun = keIntejer(temp);
            tahun = 2026 - tahun;
        }
        else if (!validasi_input("tahun", temp)){
            invalid();
            skip();
        }
    } while(!validasi_input("tahun", temp));
    if(temp == "0"){
        return;
    }
    
    do{
        bersih();
        pesanSemiAuto();
        cout << "!! Inputkan hanya ANGKA antara 17-25\n" << endl;
        cout << "Tentukan Umur : ";
        getline(cin, temp);
        if (validasi_input("umur", temp) && (!temp.empty())){
            umur = keIntejer(temp);
        }
        else if (!validasi_input("umur", temp)){
            invalid();
            skip();
        }
    } while(!validasi_input("umur", temp));
    if(temp == "0"){
        return;
    }
    
    tambahAuto(gender, umur, tahun, jurusan, prodi);
}

void tambahAutoPilihan(){
    bersih();
    string temp, jur, prod;
    int tahun = 0, umur = 0, gender = 0, no, noJur;
    
    do{
        bersih();
        cout << "Pilih Jenis Gender : \n" << endl;
        cout << "1. Laki-Laki" << endl;
        cout << "2. Perempuan" << endl;
        cout << "3. Random" << endl;
        cout << "0. Ke menu utama\n" << endl;
        cout << "pilihan : ";
        getline(cin, temp);
        if (temp == "1"){
            gender = keIntejer(temp);
        }
        else if (temp == "2"){
            gender = keIntejer(temp);
        }
        else if (!validasi_input("gender", temp)){
            invalid();
            skip();
        }
    } while(!validasi_input("gender", temp));
    if(temp == "0"){
        return;
    }
    
    while (true){
        bersih();
        cout << "Silakan Pilih Jurusan\n\n";
        for (int i = 0; i < 6; i++){
        cout << i+1 <<  ". " << jurusan[i] <<endl;
        }
        cout << endl;
        pesanSemiAuto();
        cout << "Pilihan : ";
        getline(cin, temp);
        if (temp.empty() || temp == "0"){
            break;
        }
        else if(cumaAngka(temp) && (keIntejer(temp) > 0 && keIntejer(temp) < 7)){
            no = keIntejer(temp) - 1;
            jur = jurusan[no];
            noJur = no;
            break;
        }
        else{
            invalid();
            skip();
        }
        
    }
    if(temp == "0"){
        return;
    }
    
    while (true){
        bersih();
        cout << "Silakan Pilih Prodi\n\n";
        for (int i = 0; i < 6; i++){
            if(jur.empty()){
                for(int j = 0; j < 6; j++){
                    cout << (6*i)+j+1 << ". " << prodi[i][j] << endl;
                }
            }
            else if(jur == jurusan[i]){
                for(int j = 0; j < 6; j++){
                    cout << j+1 << ". " << prodi[i][j] << endl;
                }
                break;
            }
        }
        cout << endl;
        pesanSemiAuto();
        cout << "Pilihan : ";
        getline(cin, temp);
        if (temp.empty() || temp == "0"){
            break;
        }
        else if((cumaAngka(temp) && (!jur.empty())) && (keIntejer(temp) > 0 && keIntejer(temp) < 7)){
            no = keIntejer(temp) - 1;
            prod = prodi[noJur][no];
            break;
        }
        else if((cumaAngka(temp) && (jur.empty())) && (keIntejer(temp) > 0 && keIntejer(temp) < 37)){
            no = keIntejer(temp) - 1;
            noJur = no/6;
            no %= 6;
            prod = prodi[noJur][no];
            break;
        }
        else{
            invalid();
            skip();
        }
    }
    if(temp == "0"){
        return;
    }
    
    while (true){
        bersih();
        cout << "Silakan Pilih Angkatan\n\n";
        for (int i = 0; i < 9; i++){
        cout << i+1 <<  ". " << 2025-i <<endl;
        }
        cout << endl;
        pesanSemiAuto();
        cout << "Pilihan : ";
        getline(cin, temp);
        if (temp.empty() || temp == "0"){
            break;
        }
        else if(cumaAngka(temp) && (keIntejer(temp) > 0 && keIntejer(temp) < 10)){
            tahun = keIntejer(temp);
            break;
        }
        else{
            invalid();
            skip();
        }
    }
    if(temp == "0"){
        return;
    }
    
    while (true){
        bersih();
        cout << "Silakan Pilih Umur\n\n";
        for (int i = 0; i < 9; i++){
        cout << i+1 <<  ". " << 17+i <<endl;
        }
        cout << endl;
        pesanSemiAuto();
        cout << "Pilihan : ";
        getline(cin, temp);
        if (temp.empty() || temp == "0"){
            break;
        }
        else if(cumaAngka(temp) && (keIntejer(temp) > 0 && keIntejer(temp) < 10)){
            umur = keIntejer(temp) + 16;
            break;
        }
        else{
            invalid();
            skip();
        }
    }
    if(temp == "0"){
        return;
    }
   
    tambahAuto(gender, umur, tahun, jur, prod);
}

void tambahMhs(){
string pilihan;
bersih();
cout << "Pilih metode tambah data\n";
cout << "1. Tambah Data Mahasiswa\n";
cout << "2. Tambah Data Dummy (Random)\n";
cout << "3. Tambah Data Dummy (by Input)\n";
cout << "4. Tambah Data Dummy (by Pilihan)\n   (dalam pengerjaan)\n";
cout << "5. Kembali ke menu utama\n";
cout << "\npilihan : ";
getline(cin, pilihan);
if(pilihan == "1") tambahManual();
else if(pilihan == "2") tambahAuto();
else if(pilihan == "3") tambahAutoInput();
else if(pilihan == "4") tambahAutoPilihan();
else if(pilihan == "5") return;
else{
invalid();
skip();
return;
}
skip();
}

void pesanUbah() {
bersih();
    cout << "silakan ubah sesuka hati*\n\n";
    cout << "kosongkan jika tidak ingin mengubah\n\n";
    cout << "ketik 0 untuk kembali ke menu utama\n\n";
}

void ubahMhs()
{
    int no, angka;
    ubah_hapus = true;
    string temp;
    bersih();
    
    if (jumlah_mhs == 0)
    {
        cout << "belum ada data, silakan tambahkan dulu!" << endl;
    }
    else{
    tampilkan_data();
    if (!ubah_hapus) return;
    cout << "\nKetik 0 untuk kembali ke menu utama\n\n";
    cout << "pilih index data yang ingin di ubah : ";
    getline(cin, temp);
    if (!cumaAngka(temp))
    {
        invalid();
        skip();
        return;
    }
    else if(temp == "0") 
    {
        return;
    }
    no = keIntejer(temp);
    if((no < 1) || (no > indexTemp && indexTemp > 0) || (no > jumlah_mhs))
    {
        bersih();
        invalid();
        skip();
        return;
    }
    if (indexTemp > 0)
    {
        for(int i = 0; i < jumlah_mhs; i++)
        {
            if (mhs[i].nim == tempData[no-1])
            {
                no = i+1;
                break;
            }
        }
    }
    no --;
    do{
    bersih();
    pesanUbah();
    cout << "Inputkan Hanya Huruf dan Spasi !!\n" << endl;
    cout << "Nama Lama  : " << mhs[no].nama << endl;
    cout << "Nama Baru  : ";
    getline(cin, temp);
    if(temp.empty()) break;
    if (validasi_input("jurprod", temp) && (!temp.empty())) 
    {
        mhs[no].nama = temp;
    }
    else if (!validasi_input("jurprod", temp)) 
    {
        invalid();
        skip();
    }
    }while(!validasi_input("jurprod",temp));
    if (temp == "0") return;
    
    while(true){
        bersih();
        cout << "Ketik 0 untuk ke Menu Utama\n" << endl;
        cout << "Gender saat ini ";
        if (mhs[no].gender == 'L') cout << "Laki-Laki" << endl;
        else cout << "Perempuan" << endl;
        cout << "Apakah Ingin Merubah ke ";
        if (mhs[no].gender == 'P') cout << "Laki-Laki" << endl;
        else cout << "Perempuan" << endl;
        cout << "\nPilihan(y/n) : ";
        getline(cin, temp);
        temp = kapital(temp);
        if (temp == "Y") 
        {
            if (mhs[no].gender == 'P') mhs[no].gender = 'L';
            else mhs[no].gender = 'P';
            break;
        }
        else if (temp != "N" || temp != "0")
        {
            invalid();
            skip();
            continue;
        }
        break;
    }
    
    do{
    bersih();
    pesanUbah();
    cout << "Inputkan Hanya Angka Maks. 7 digit !!\n" << endl;
    cout << "NIM Lama  : " << mhs[no].nim << endl;
    cout << "NIM Baru  : ";
    getline(cin, temp);
    if(temp.empty()) break;
    if (validasi_input("nim", temp) && (!temp.empty())) 
    {
        mhs[no].nim = temp;
    }
    else if (!validasi_input("nim", temp)) 
    {
        invalid();
        skip();
    }
    }while(!validasi_input("nim",temp));
    if (temp == "0") return;
    
    do{
    bersih();
    pesanUbah();
    cout << "Inputkan Hanya Huruf dan Spasi !!\n" << endl;
    cout << "Jurusan Lama  : " << mhs[no].jurusan << endl;
    cout << "Jurusan Baru  : ";
    getline(cin, temp);
    if(temp.empty()) break;
    if (validasi_input("jurprod", temp) && (!temp.empty())) 
    {
        mhs[no].jurusan = temp;
    }
    else if (!validasi_input("jurprod", temp)) 
    {
        invalid();
        skip();
    }
    }while(!validasi_input("jurprod",temp));
    if (temp == "0") return;
    
    do{
    bersih();
    pesanUbah();
    cout << "Inputkan Hanya Huruf dan Spasi !!\n" << endl;
    cout << "Prodi Lama  : " << mhs[no].prodi << endl;
    cout << "Prodi Baru  : ";
    getline(cin, temp);
    if(temp.empty()) break;
    if (validasi_input("jurprod", temp) && (!temp.empty())) 
    {
        mhs[no].prodi = temp;
    }
    else if (!validasi_input("jurprod", temp)) 
    {
        invalid();
        skip();
    }
    }while(!validasi_input("jurprod",temp));
    if (temp == "0") return;
    
    do{
    bersih();
    pesanUbah();
    cout << "Inputkan Hanya Huruf dan Strip !!\n" << endl;
    cout << "Kelas Lama  : " << mhs[no].kelas << endl;
    cout << "Kelas Baru  : ";
    getline(cin, temp);
    if(temp.empty()) break;
    if (validasi_input("kelas", temp) && (!temp.empty())) 
    {
        mhs[no].kelas = temp;
    }
    else if (!validasi_input("kelas", temp)) 
    {
        invalid();
        skip();
    }
    }while(!validasi_input("kelas",temp));
    if (temp == "0") return;
    
    do{
    bersih();
    pesanUbah();
    cout << "Inputkan Hanya Angka antara 2015-2025 !!\n" << endl;
    cout << "Angkatan Lama  : " << mhs[no].tahun << endl;
    cout << "Angkatan Baru  : ";
    getline(cin, temp);
    if(temp.empty()) break;
    if (validasi_input("tahun", temp) && (!temp.empty())) 
    {
        angka = keIntejer(temp);
        mhs[no].tahun = angka;
    }
    else if (!validasi_input("tahun", temp)) 
    {
        invalid();
        skip();
    }
    }while(!validasi_input("tahun",temp));
    if (temp == "0") return;
    
    do{
    bersih();
    pesanUbah();
    cout << "Inputkan Hanya Angka antara 17-25 !!\n" << endl;
    cout << "Umur Lama  : " << mhs[no].umur << endl;
    cout << "Umur Baru  : ";
    getline(cin, temp);
    if(temp.empty()) break;
    if (validasi_input("umur", temp) && (!temp.empty())) 
    {
        angka = keIntejer(temp);
        mhs[no].umur = angka;
    }
    else if (!validasi_input("umur", temp)) 
    {
        invalid();
        skip();
    }
    }while(!validasi_input("umur",temp));
    if (temp == "0") return;
    
    cout << "\n\nPerubahan data telah tersimpan\n" << endl;
    }
    indexTemp = 0;
    ubah_hapus = false;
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
            cout << "data ditemukan!" << endl << endl;
            cout << "Nama     : " << mhs[i].nama << endl;
            cout << "Gender   : " << mhs[i].gender << endl;
            cout << "Umur     : " << mhs[i].umur << " tahun" << endl;
            cout << "Angkatan : " << mhs[i].tahun << endl;
            cout << "NIM      : " << mhs[i].nim << endl;
            cout << "Jurusan  : " << mhs[i].jurusan << endl;
            cout << "Prodi    : " << mhs[i].prodi << endl;
            cout << "Kelas    : " << mhs[i].kelas << endl;
            cout << "IPK      : " << mhs[i].ipk << endl;
            cout << "==============================" << endl;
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
            cout << "Nama     : " << mhs[i].nama << endl;
            cout << "Gender   : " << mhs[i].gender << endl;
            cout << "Umur     : " << mhs[i].umur << " tahun" << endl;
            cout << "Angkatan : " << mhs[i].tahun << endl;
            cout << "NIM      : " << mhs[i].nim << endl;
            cout << "Jurusan  : " << mhs[i].jurusan << endl;
            cout << "Prodi    : " << mhs[i].prodi << endl;
            cout << "Kelas    : " << mhs[i].kelas << endl;
            cout << "IPK      : " << mhs[i].ipk << endl;
            cout << "==============================" << endl;
            ketemu = true;
        }
    }
    if (ketemu){
        cout << "\nsebanyak " << index << " data ditemukan!\n";
    }
    else if (!ketemu){
            cout << "\ndata tidak ditemukan!" << endl;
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
    cout << "Pilih jenis pencarian\n\n";
    cout << "1. NIM\n";
    cout << "2. Nama\n";
    cout << "3. Kembali ke menu utama" << endl;
    cout << "\npilih menu : ";
    cin >> pilihan;
    bersih();
    if (pilihan == "1")
    {
        cout << "\nMasukan NIM Mahasiswa : ";
        cin >> nim;
        cariNIM(nim);
    }
    else if (pilihan == "2")
    {
        cout << "\nMasukan Nama Mahasiswa : ";
        cin >> nama;
        cariNama(nama);
    }
    else if (pilihan == "3")
    {
        return;
    }
    else
    {
        invalid();
        skip();
    }
}

// ==============  FUNGSI PENGHAPUSAN

void hapusSemua()
{
    bersih();
    for (int i = jumlah_mhs; i > 0; i--)
    {
    mhs[i-1].nama = mhs[i].nama;
    mhs[i-1].nim = mhs[i].nim;
    mhs[i-1].gender = mhs[i].gender;
    mhs[i-1].umur = mhs[i].umur;
    mhs[i-1].tahun = mhs[i].tahun;
    mhs[i-1].jurusan = mhs[i].jurusan;
    mhs[i-1].prodi = mhs[i].prodi;
    mhs[i-1].kelas = mhs[i].kelas;
    mhs[i-1].ipk = mhs[i].ipk;
    jumlah_mhs--;
    }
    cout << "\nSEMUA DATA berhasil dihapus\n";
    skip();
}

void hapusPilihan(string jenis)
{
    int index, j;
    string temp;
    hapusJenis = true;
    //bersih();
    daftar_isi(jenis);
    cout << "\nKetik 0 untuk kembali ke menu utama\n\n";
    cout << "masukan index " << jenis << " yang ingin dihapus: ";
    getline(cin, temp);
    if (!cumaAngka(temp)) 
    {
        bersih();
        invalid();
        skip();
        return;
    }
    else if(temp == "0") 
    {
        return;
    }
    index = keIntejer(temp);
    if((index < 1) || (index > indexTemp))
    {
        bersih();
        invalid();
        skip();
        return;
    }
    bersih();
    for (int i = 0; i < jumlah_mhs; i++)
    {
        bool cocok = false;
        if (jenis == "kelas" && mhs[i].kelas == tempIsi[index-1])
        {
            cocok = true;
        }
        else if (jenis == "prodi" && mhs[i].prodi == tempIsi[index-1])
        {
            cocok = true;
        }
        else if (jenis == "jurusan" && mhs[i].jurusan == tempIsi[index-1])
        {
            cocok = true;
        }
        else if (jenis == "angkatan" && keSetring(mhs[i].tahun) == tempIsi[index-1])
        {
            cocok = true;
        }
        if (cocok)
        {
            j = i;
            for (j; j < jumlah_mhs; j++)
            {
                mhs[j].nama = mhs[j+1].nama;
                mhs[j].nim = mhs[j+1].nim;
                mhs[j].gender = mhs[j+1].gender;
                mhs[j].umur = mhs[j+1].umur;
                mhs[j].tahun = mhs[j+1].tahun;
                mhs[j].jurusan = mhs[j+1].jurusan;
                mhs[j].prodi = mhs[j+1].prodi;
                mhs[j].kelas = mhs[j+1].kelas;
                mhs[j].ipk = mhs[j+1].ipk;
            }
            jumlah_mhs--;
            i--;
        }
    }
    hapusJenis = false;
    //bersih();
    cout << "\nData " << jenis << " " << tempIsi[index-1] << " berhasil dihapus\n";
    skip();
}

void hapusSatuan()
{
    int no;
    string temp;
    ubah_hapus = true;
    bersih();
    tampilkan_data();
    if (!ubah_hapus){
    return;
    }
    cout << "\nKetik 0 untuk kembali ke menu utama\n\n";
    cout << "masukan index ke berapa yang ingin dihapus: ";
    getline(cin, temp);
    if (!cumaAngka(temp)) 
    {
        bersih();
        invalid();
        skip();
        return;
    }
    else if(temp == "0") 
    {
        return;
    }
    no = keIntejer(temp);
    if((no < 1) || (no > indexTemp && indexTemp > 0) || (no > jumlah_mhs))
    {
        bersih();
        invalid();
        skip();
        return;
    }
    if (indexTemp > 0)
    {
        for(int i = 0; i < jumlah_mhs; i++)
        {
            if (mhs[i].nim == tempData[no-1])
            {
                no = i+1;
                break;
            }
        }
    }
    no--;
    for (int i = no; i < jumlah_mhs; i++)
    {
        mhs[i].nama = mhs[i+1].nama;
        mhs[i].nim = mhs[i+1].nim;
        mhs[i].gender = mhs[i+1].gender;
        mhs[i].umur = mhs[i+1].umur;
        mhs[i].tahun = mhs[i+1].tahun;
        mhs[i].jurusan = mhs[i+1].jurusan;
        mhs[i].prodi = mhs[i+1].prodi;
        mhs[i].kelas = mhs[i+1].kelas;
        mhs[i].ipk = mhs[i+1].ipk;
    }
    jumlah_mhs--;
    ubah_hapus = false;
    bersih();
    cout << "\nData berhasil dihapus\n";
    skip();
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
    cout << "pilih jenis pengapusan data\n\n";
    cout << "1. Hapus data satu mahasiswa\n";
    cout << "2. Hapus semua data 1 kelas\n";
    cout << "3. Hapus semua data 1 prodi\n";
    cout << "4. Hapus semua data 1 jurusan\n";
    cout << "5. Hapus semua data 1 angkatan\n";
    cout << "6. Hapus semua data mahasiswa\n";
    cout << "7. Kembali ke menu utama\n";
    cout << "\npilihan : ";
    getline(cin, pilihan);
    if(pilihan == "1") hapusSatuan();
    else if(pilihan == "2") hapusPilihan("kelas");
    else if(pilihan == "3") hapusPilihan("prodi");
    else if(pilihan == "4") hapusPilihan("jurusan");
    else if(pilihan == "5") hapusPilihan("angkatan");
    else if(pilihan == "6") hapusSemua();
    else if(pilihan == "7") return;
    else
    {
        bersih();
        invalid();
        skip();
        return;
    }
    if ((!hapusJenis) || (!ubah_hapus)) return;
    skip();
}

// ==============  FUNGSI PENGURUTAN

void urutin(mahasiswa array[], int no, string jenis)
{
    for (int i = 0; i < no - 1; i++) 
    {
        for (int j = 0; j < no - i - 1; j++) 
        {
            bool salahPosisi = false;
            if ((jenis == "nama-asc") && (array[j].nama > array[j + 1].nama))
            {
                salahPosisi = true;
            }
            else if ((jenis == "nama-dsc") && (array[j].nama < array[j + 1].nama))
            {
                salahPosisi = true;
            }
            else if ((jenis == "nim-asc") && (array[j].nim > array[j + 1].nim))
            {
                salahPosisi = true;
            }
            else if ((jenis == "nim-dsc") && (array[j].nim < array[j + 1].nim))
            {
                salahPosisi = true;
            }
            if (salahPosisi)
            {
                mahasiswa temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void sortingMhs()
{
    bersih();
    string pilihan;
    if (jumlah_mhs == 0)    // akan keluar jika belum ada mahasiswa
    {
        cout << "belum ada data, silakan tambahkan dulu!" << endl;
        skip();
        return;
    }
    cout << "Pilih jenis pengurutan data\n\n";
    cout << "1. Urutkan Nama (A - Z)\n";
    cout << "2. Urutkan Nama (Z - A)\n";
    cout << "3. Urutkan NIM (0 - 9)\n";
    cout << "4. Urutkan NIM (9 - 0)\n";
    cout << "5. Kembali ke menu utama\n";
    cout << "\npilihan : ";
    getline(cin, pilihan);
    if(pilihan == "1")
    {
        urutin(mhs, jumlah_mhs, "nama-asc");
    }
    else if(pilihan == "2")
    {
        urutin(mhs, jumlah_mhs, "nama-dsc");
    }
    else if(pilihan == "3")
    {
        urutin(mhs, jumlah_mhs, "nim-asc");
    }
    else if(pilihan == "4")
    {
        urutin(mhs, jumlah_mhs, "nim-dsc");
    }
    else if(pilihan == "5")
    {
        return;
    }
    else
    {
        bersih();
        invalid();
        skip();
        return;
    }
    bersih();
    cout << "\nData berhasil diurutkan!\n";
    cout << "Cek perbedaannya pada menu tampilkan data\ndi menu utama\n";
    skip();
}

// ==============  MAIN MENU

void menu()
{
    string pilihan;
    bersih();
    cout << "selamat datang!\n\n";
    do
    {
        bersih();
        warning();

        cout << "pilih menu dibawah ini!\n\n";
        cout << "1. Tambah mahasiswa baru\n";
        cout << "2. Ubah data mahasiswa\n   (dalam pengerjaan)\n";
        cout << "3. Cari mahasiswa\n   (dalam pengerjaan)\n";
        cout << "4. Hapus data mahasiswa\n";
        cout << "5. Tampilkan data mahasiswa\n";
        cout << "6. Urutkan data mahasiswa\n";
        cout << "7. Simpan data mahasiswa\n";
        cout << "8. Akhiri program\n";
        cout << "\npilihan : ";
        getline(cin, pilihan);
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
        else if (pilihan == "6")
        {
            sortingMhs();
        }
        else if (pilihan == "7")
        {
            bersih();
            simpan_data();
            cout << "Data berhasil disimpan!\n\n";
            skip();
        }
        else if (pilihan == "8") return;
        else
        {
            if (pilihan != "8")
            {
                invalid();
                //cout << "\nTEKEN ENTER KANGGO LANJUT BRO !!" << endl;
                //cin.get();
                skip();
            }
        }
    } while (pilihan != "8");
}

int main()
{
    //tambahAutoPilihan();
    muat_data();
    menu();
    simpan_data();
    cout << "\nprogram berjalan dengan sukses!\n";
    skip();
    return 0;
}