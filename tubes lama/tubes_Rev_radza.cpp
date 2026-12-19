#include<iostream> 
#include<conio.h> 
using namespace std;

int data_update;
const int batas = 1000;
struct mahasiswa
    {
        string nama, nim, prodi, kelas;
    };
    mahasiswa mahasiswa1;
    mahasiswa mahasiswa2;
    mahasiswa mahasiswa3;
    mahasiswa mhs[batas];

void tampilkan_data(){
    system("cls");
    clrscr();
    if (data_update == 0){
    cout << "belum ada data, silakan tambahkam dulu!" << endl;
    }
    else{
    cout << "menampilkan semua data ...\n\n";
    }
    for (int i = 0; i < data_update; i++){
    cout << "data ke-" << i+1 << endl;
    cout << "nama: " << mhs[i].nama << endl;
    cout << "nim: " << mhs[i].nim << endl;
    cout << "prodi: " << mhs[i].prodi << endl;
    cout << "kelas: " << mhs[i].kelas << endl;
    cout << "==============================" << endl;
    }
    cin.ignore();
    cout << "\npress Enter to continue";
    cin.get();
}
void warning(){
    cout << "!! Perhatian, Ini merupakan prototype\n   Versi final mungkin akan berbeda";
    cout << "\n\n!! Masukan kata kunci \"alhamdulillah\"\n   untuk keluar dari program\n\n";
    cout << "\n\n!! Versi ini masih beta \n" << endl;
}
void tambahMhs(){
    
    string pilihan;
    for (int i = data_update; i < sizeof(mhs)/sizeof(mahasiswa); i++){
    system("cls");
    clrscr();
    cout << "data mahasiswa yang ke-" << i+1 << endl;
    cout <<"masukan nama mahasiswa: ";
    cin >> mhs[i].nama;
    cout <<"masukan nim: ";
    cin >> mhs[i].nim;
    cout <<"masukan prodi: ";
    cin >> mhs[i].prodi;
    cout <<"masukan kelas: ";
    cin >> mhs[i].kelas;
    cout << "mau menambahkan lagi? (y/n)" << endl;
    cin >> pilihan;
    data_update ++;
    if(pilihan == "n" || pilihan == "N"){
    break;
    }
    }
    cin.ignore();
    cout << "jumlah mahasiswa saat ini: " << data_update << endl;
    cin.get();
}
void tambahMhs2(string nama, string nim, string prodi, string kelas){
int i = data_update;
mhs[i].nama = nama;
mhs[i].nim = nim;
mhs[i].prodi = prodi;
mhs[i].kelas = kelas;
data_update ++;
}

void ubahMhs(){
    system("cls");
    cout <<"pilih mahasiswa yang ingin di ubah";
    cout <<"masukan nama mahasiswa:";
    cin >> mahasiswa1.nama;
    cout <<"masukan nim:";
    cin >> mahasiswa1.nim;
    cout <<"masukan kelas:";
    cin >> mahasiswa1.kelas;
    cout <<"masukan prodi:";
    cin >>mahasiswa1.prodi;
}
void cariNIM(const string nim){
    bool ketemu = false;
    for (int i = 0; i < sizeof(mhs)/sizeof(mahasiswa); i++){
        if (mhs[i].nim == nim){
        ketemu = true;
        cout << "data ditemukan!" << endl;
        cout << mhs[i].nama << endl;
        cout << mhs[i].nim << endl;
        cout << mhs[i].kelas << endl;
        cout << mhs[i].prodi << endl;
        }
    }
    if(ketemu == false){
    cout << "data tidak ditemukan!" << endl;
    }
    cin.ignore();
    cout << "press Enter to continue" << endl;
    cin.get();
}

void cariMhs(){
    struct carimhs
    {
        string nama, nim, pilihan;
    };
    carimhs cari;

    system("cls");
    clrscr();
    
    cout <<"ini adalah menu untuk mencari mahasiswa:\n";
    cout <<"cari berdasarkan:\n";
    cout <<"1.Nim\n";
    cout <<"2.Nama\n";

    cout <<"pilih menu berapa:";
    cin >> cari.pilihan;
    if( cari.pilihan == "1"){
        cout << "masukan nim mahasiswa:";
        cin >> cari.nim;
        cariNIM(cari.nim);
    } 
    else if (cari.pilihan == "2")
    {
        cout << "masukan nama mahasiswa:";
        cin >> cari.nama;
    }
    else
    {
        cout << "pilhan tidak ditemukan";
    }
}

void hapusMhs(){
    struct hapusmhs
    {
        string pilihan;
    };

    hapusmhs hapus;
    
    cout << "ini adalah menu untuk menghapus data mahasiswa\n";
    cout << "masukan data mahasiswa ke berapa yg ingin dihapus: ";
    cin >> hapus.pilihan;
}

void dataDummy(){
tambahMhs2("Andi Pratama", "230101001", "Teknik Informatika", "TIF-A");
tambahMhs2("Budi Santoso", "230101002", "Teknik Informatika", "TIF-A");
tambahMhs2("Cahyo Saputra", "230101003", "Teknik Informatika", "TIF-A");
tambahMhs2("Deni Firmansyah", "230101004", "Teknik Informatika", "TIF-A");
tambahMhs2("Eko Wibowo", "230101005", "Teknik Informatika", "TIF-A");
tambahMhs2("Fajar Ramadhan", "230101006", "Teknik Informatika", "TIF-A");
tambahMhs2("Gilang Pramana", "230101007", "Teknik Informatika", "TIF-A");
tambahMhs2("Hadi Supriyadi", "230101008", "Teknik Informatika", "TIF-A");
tambahMhs2("Imam Wahyudi", "230101009", "Teknik Informatika", "TIF-A");
tambahMhs2("Joko Purwanto", "230101010", "Teknik Informatika", "TIF-A");
tambahMhs2("Kurniawan Setiawan", "230102001", "Teknik Informatika", "TIF-B");
tambahMhs2("Lutfi Hidayat", "230102002", "Teknik Informatika", "TIF-B");
tambahMhs2("Maman Suryana", "230102003", "Teknik Informatika", "TIF-B");
tambahMhs2("Nasrul Hakim", "230102004", "Teknik Informatika", "TIF-B");
tambahMhs2("Oki Prasetyo", "230102005", "Teknik Informatika", "TIF-B");
tambahMhs2("Pandu Hermawan", "230102006", "Teknik Informatika", "TIF-B");
tambahMhs2("Qori Ramdhan", "230102007", "Teknik Informatika", "TIF-B");
tambahMhs2("Rangga Maulana", "230102008", "Teknik Informatika", "TIF-B");
tambahMhs2("Saiful Anwar", "230102009", "Teknik Informatika", "TIF-B");
tambahMhs2("Taufik Hidayat", "230102010", "Teknik Informatika", "TIF-B");
tambahMhs2("Udin Wahyudi", "230103001", "Teknik Informatika", "TIF-C");
tambahMhs2("Vino Saputra", "230103002", "Teknik Informatika", "TIF-C");
tambahMhs2("Wahyu Firmansyah", "230103003", "Teknik Informatika", "TIF-C");
tambahMhs2("Xaverius Putra", "230103004", "Teknik Informatika", "TIF-C");
tambahMhs2("Yoga Pradana", "230103005", "Teknik Informatika", "TIF-C");
tambahMhs2("Zaki Ramadhan", "230103006", "Teknik Informatika", "TIF-C");
tambahMhs2("Aditya Permana", "230103007", "Teknik Informatika", "TIF-C");
tambahMhs2("Bagas Pramudya", "230103008", "Teknik Informatika", "TIF-C");
tambahMhs2("Cipto Lesmana", "230103009", "Teknik Informatika", "TIF-C");
tambahMhs2("Dimas Kurniawan", "230103010", "Teknik Informatika", "TIF-C");

}

void menu(){
    string pilihan;
    cout << "selamat datang!" << endl;
    cout << "apakah ingin menggunakan data dummy? (y/n)" << endl;
    cin >> pilihan;
    if(pilihan == "y" || pilihan == "Y"){
    dataDummy();
    cout << "data dummy telah ditambahkan!" << endl;
    }
    cin.ignore();
    cout << "press Enter to continue" << endl;
    cin.get();
    do
    {
    clrscr();
    system("cls");
    warning();
    
    cout << mhs[0].nama << endl;
    cout << sizeof(mhs[0]) << endl;
    cout << sizeof(mhs) << endl;
    cout << data_update << endl;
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
    else if (pilihan == "5"){
        tampilkan_data();
    }
    else 
    {
        cin.ignore();
        if (pilihan != "alhamdulillah"){
            cout << "pilihan tidak valid!\n";
            cout << "press Enter to continue\n";
            cin.get();
        }
    }
    } while (pilihan != "alhamdulillah");
}

int main()
{
    menu();
    clrscr();
    system("cls");
    cout << "program berjalan dengan sukses!\n";
    cout << "press Enter to continue\n";
    cin.get();

    return 0;
}