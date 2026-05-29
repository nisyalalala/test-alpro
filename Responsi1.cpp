#include <iostream>
#include <fstream>0
#include <string>
using namespace std;

const int MAKS_TUGAS = 100;

class Tugas {
public:
    string namaTugas;
    string mataKuliah;
    string deadline;
    bool selesai;

    Tugas() {
        namaTugas = "";
        mataKuliah = "";
        deadline = "";
        selesai = false;
    }

    void inputTugas() {
        cin.ignore();
        cout << "Masukkan nama tugas  : ";
        getline(cin, namaTugas);

        cout << "Masukkan mata kuliah : ";
        getline(cin, mataKuliah);

        cout << "Masukkan deadline    : ";
        getline(cin, deadline);

        selesai = false;
    }

    void tampilkanTugas(int nomor) {
        cout << "\nTugas ke-" << nomor << endl;
        cout << "Nama Tugas  : " << namaTugas << endl;
        cout << "Mata Kuliah : " << mataKuliah << endl;
        cout << "Deadline    : " << deadline << endl;
        cout << "Status      : " << (selesai ? "Selesai" : "Aktif") << endl;
    }
};

class ManajemenTugas {
private:
    Tugas daftarTugas[MAKS_TUGAS];
    int jumlahTugas;

public:
    ManajemenTugas() {
        jumlahTugas = 0;
    }

    bool login() {
        string username, password;

        string usernameBenar = "Nisya";
        string passwordBenar = "2500018086";

        cout << "=====================================\n";
        cout << "     APLIKASI MANAJEMEN TUGAS\n";
        cout << "=====================================\n";

        cout << "Username : ";
        getline(cin, username);

        cout << "Password : ";
        getline(cin, password);

        if (username == usernameBenar && password == passwordBenar) {
            cout << "\nLogin berhasil. Selamat datang, " << username << "!\n";
            return true;
        } else {
            cout << "\nLogin gagal. Username atau password salah.\n";
            return false;
        }
    }

    void tambahTugas() {
        if (jumlahTugas >= MAKS_TUGAS) {
            cout << "\nData tugas sudah penuh.\n";
        } else {
            cout << "\n=== TAMBAH TUGAS BARU ===\n";
            daftarTugas[jumlahTugas].inputTugas();
            jumlahTugas++;

            cout << "\nTugas berhasil ditambahkan.\n";
        }
    }

    void lihatTugasAktif() {
        cout << "\n=== DAFTAR TUGAS AKTIF ===\n";

        bool ada = false;

        for (int i = 0; i < jumlahTugas; i++) {
            if (daftarTugas[i].selesai == false) {
                daftarTugas[i].tampilkanTugas(i + 1);
                ada = true;
            }
        }

        if (!ada) {
            cout << "Belum ada tugas aktif.\n";
        }
    }

    void lihatRiwayatSelesai() {
        cout << "\n=== RIWAYAT TUGAS SELESAI ===\n";

        bool ada = false;

        for (int i = 0; i < jumlahTugas; i++) {
            if (daftarTugas[i].selesai == true) {
                daftarTugas[i].tampilkanTugas(i + 1);
                ada = true;
            }
        }

        if (!ada) {
            cout << "Belum ada tugas yang selesai.\n";
        }
    }

    void hapusTugas() {
        int nomor;

        lihatTugasAktif();

        if (jumlahTugas == 0) {
            return;
        }

        cout << "\nMasukkan nomor tugas yang ingin dihapus: ";
        cin >> nomor;

        if (nomor < 1 || nomor > jumlahTugas) {
            cout << "Nomor tugas tidak valid.\n";
        } else {
            for (int i = nomor - 1; i < jumlahTugas - 1; i++) {
                daftarTugas[i] = daftarTugas[i + 1];
            }

            jumlahTugas--;

            cout << "Tugas berhasil dihapus.\n";
        }
    }

    void tandaiSelesai() {
        int nomor;

        lihatTugasAktif();

        if (jumlahTugas == 0) {
            return;
        }

        cout << "\nMasukkan nomor tugas yang sudah selesai: ";
        cin >> nomor;

        if (nomor < 1 || nomor > jumlahTugas) {
            cout << "Nomor tugas tidak valid.\n";
        } else if (daftarTugas[nomor - 1].selesai == true) {
            cout << "Tugas tersebut sudah ditandai selesai.\n";
        } else {
            daftarTugas[nomor - 1].selesai = true;
            cout << "Tugas berhasil ditandai sebagai selesai.\n";
        }
    }

    int cariTugasRekursif(string keyword, int index) {
        if (index >= jumlahTugas) {
            return -1;
        }

        if (daftarTugas[index].namaTugas == keyword ||
            daftarTugas[index].mataKuliah == keyword ||
            daftarTugas[index].deadline == keyword) {
            return index;
        }

        return cariTugasRekursif(keyword, index + 1);
    }

    void searchMenu() {
        int pilihan;
        string keyword;

        cout << "\n=== SEARCH MENU ===\n";
        cout << "1. Cari berdasarkan nama tugas\n";
        cout << "2. Cari berdasarkan mata kuliah\n";
        cout << "3. Cari berdasarkan deadline\n";
        cout << "Pilih menu search: ";
        cin >> pilihan;

        cin.ignore();

        if (pilihan == 1) {
            cout << "Masukkan nama tugas yang dicari: ";
            getline(cin, keyword);
        } else if (pilihan == 2) {
            cout << "Masukkan mata kuliah yang dicari: ";
            getline(cin, keyword);
        } else if (pilihan == 3) {
            cout << "Masukkan deadline yang dicari: ";
            getline(cin, keyword);
        } else {
            cout << "Pilihan search tidak valid.\n";
            return;
        }

        int hasil = cariTugasRekursif(keyword, 0);

        if (hasil == -1) {
            cout << "\nData tugas tidak ditemukan.\n";
        } else {
            cout << "\nData tugas ditemukan:\n";
            daftarTugas[hasil].tampilkanTugas(hasil + 1);
        }
    }

    void simpanKeFile() {
        ofstream file("arsip_tugas.txt");

        if (!file.is_open()) {
            cout << "File gagal dibuat.\n";
            return;
        }

        file << "ARSIP TUGAS MAHASISWA\n";
        file << "=============================\n\n";

        file << "DAFTAR TUGAS AKTIF\n";
        file << "-----------------------------\n";

        bool adaAktif = false;

        for (int i = 0; i < jumlahTugas; i++) {
            if (daftarTugas[i].selesai == false) {
                file << "Tugas ke-" << i + 1 << endl;
                file << "Nama Tugas  : " << daftarTugas[i].namaTugas << endl;
                file << "Mata Kuliah : " << daftarTugas[i].mataKuliah << endl;
                file << "Deadline    : " << daftarTugas[i].deadline << endl;
                file << "Status      : Aktif\n\n";
                adaAktif = true;
            }
        }

        if (!adaAktif) {
            file << "Tidak ada tugas aktif.\n";
        }

        file << "\nDAFTAR TUGAS SELESAI\n";
        file << "-----------------------------\n";

        bool adaSelesai = false;

        for (int i = 0; i < jumlahTugas; i++) {
            if (daftarTugas[i].selesai == true) {
                file << "Tugas ke-" << i + 1 << endl;
                file << "Nama Tugas  : " << daftarTugas[i].namaTugas << endl;
                file << "Mata Kuliah : " << daftarTugas[i].mataKuliah << endl;
                file << "Deadline    : " << daftarTugas[i].deadline << endl;
                file << "Status      : Selesai\n\n";
                adaSelesai = true;
            }
        }

        if (!adaSelesai) {
            file << "Belum ada tugas selesai.\n";
        }

        file.close();

        cout << "\nData berhasil disimpan ke file arsip_tugas.txt\n";
    }

    void menuUtama() {
        int pilihan;

        do {
            cout << "\n=====================================\n";
            cout << "              MENU UTAMA\n";
            cout << "=====================================\n";
            cout << "1. Tambah tugas baru\n";
            cout << "2. Lihat daftar tugas aktif\n";
            cout << "3. Hapus tugas\n";
            cout << "4. Tandai tugas sebagai selesai\n";
            cout << "5. Lihat riwayat tugas selesai\n";
            cout << "6. Search tugas\n";
            cout << "7. Simpan seluruh tugas ke file\n";
            cout << "8. Keluar\n";
            cout << "Pilih menu: ";
            cin >> pilihan;

            switch (pilihan) {
                case 1:
                    tambahTugas();
                    break;

                case 2:
                    lihatTugasAktif();
                    break;

                case 3:
                    hapusTugas();
                    break;

                case 4:
                    tandaiSelesai();
                    break;

                case 5:
                    lihatRiwayatSelesai();
                    break;

                case 6:
                    searchMenu();
                    break;

                case 7:
                    simpanKeFile();
                    break;

                case 8:
                    cout << "\nTerima kasih. Program selesai.\n";
                    break;

                default:
                    cout << "\nPilihan tidak valid. Silakan pilih menu 1-8.\n";
                    break;
            }

        } while (pilihan != 8);
    }
};

int main() {
    ManajemenTugas aplikasi;

    cin.clear();

    if (aplikasi.login()) {
        aplikasi.menuUtama();
    }

    return 0;
}
