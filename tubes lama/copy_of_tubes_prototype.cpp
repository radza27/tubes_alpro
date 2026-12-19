#include<iostream>
using namespace std;

void tampilkan_data(string nama, string nim, string kelas, string prodi, string jurusan){
    cout << nama << endl;
    cout << nim << endl;
    cout << kelas << endl;
    cout << prodi << endl;
    cout << jurusan << endl;
}
void tambahmhs()
void warning(){
    cout << "\n\n!! Perhatian, Ini merupakan prototype\n   Versi final mungkin akan berbeda";
    cout << "\n\n!! Masukan kata kunci \"alhamdulillah\"\n   di setiap input untuk keluar dari program\n\n";
}

int main()
{
    string pilihan;
    struct mahasiswa
    {
        string nama, nim, kelas, prodi, jurusan;
    };
    mahasiswa mahasiswa1;
    mahasiswa mahasiswa2;
    mahasiswa mahasiswa3;

    do
    {
    system("cls");
    warning();
    
    cout << "pilih menu dibawah ini!\n";
    cout << "1. tambah mahasiswa baru\n";
    cout << "2. ubah data mahasiswa\n";
    cout << "3. cari mahasiswa\n";
    cout << "4. hapus data mahasiswa\n";
    cout << "pilihan: ";
    cin >> pilihan;
    if (pilihan == "1")
    {
        system("cls");
        cout << "ini adalah menu untuk menambahkan data mahasiswa\n";
        warning();
        cout << "masukan nama mahasiswa: ";
        cin >> mahasiswa1.nama;
        cout << "masukan nim mahasiswa: ";
        cin >> mahasiswa1.nim;
        cout << "masukan kelas mahasiswa: ";
        cin >> mahasiswa1.kelas;
        cout << "masukan prodi mahasiswa: ";
        cin >> mahasiswa1.prodi;
        cout << "masukan jurusan mahasiswa: ";
        cin >> mahasiswa1.jurusan;
    }
    else if (pilihan == "2")
    {
        system("cls");
        cout << "ini adalah menu untuk mengubah data mahasiswa\n";
        warning();
        cout << "masukan data mahasiswa ke berapa yg ingin diubah: ";
        cin >> pilihan;
        cout << "masukan nama mahasiswa: ";
        cin >> mahasiswa1.nama;
        cout << "masukan nim mahasiswa: ";
        cin >> mahasiswa1.nim;
        cout << "masukan kelas mahasiswa: ";
        cin >> mahasiswa1.kelas;
        cout << "masukan prodi mahasiswa: ";
        cin >> mahasiswa1.prodi;
        cout << "masukan jurusan mahasiswa: ";
        cin >> mahasiswa1.jurusan;
    }
    else if (pilihan == "3")
    {
        system("cls");
        cout << "ini adalah menu untuk mencari data mahasiswa\n";
        cout << "ingin mencari mahasiswa berdasarkan apa?\n";
        cout << "1. berdasarkan nama\n";
        cout << "2. berdasarkan nim\n";
        warning();
        cout << "masukan pilihan: ";
        cin >> pilihan;
        if (pilihan == "1")
        {
            cout << "pencarian mahasiswa berdasarkan nama\n";
            cout << "masukan nama mahasiswa: ";
            cin >> mahasiswa1.nama;
        }
        else if (pilihan == "2")
        {
            cout << "pencarian mahasiswa berdasarkan nim\n";
            cout << "masukan nim mahasiswa: ";
            cin >> mahasiswa1.nim;
        }
        else
        {
            cout << "pilihan tidak valid!\n";
            cout << "press Enter to continue\n";
            cin.get();
        }
        
    }
    else if (pilihan == "4")
    {
        system("cls");
        cout << "ini adalah menu untuk menghapus data mahasiswa\n";
        warning();
        cout << "masukan data mahasiswa ke berapa yg ingin dihapus: ";
        cin >> pilihan;
    }
    else
    {
        cin.ignore();
        if (pilihan != "alhamdulillah")
        {
            cout << "pilihan tidak valid!\n";
            cout << "press Enter to continue\n";
            cin.get();
        }
    }
    } while (pilihan != "alhamdulillah");
    cin.get();

    return 0;
}
