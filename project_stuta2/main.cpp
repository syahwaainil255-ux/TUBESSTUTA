#include "mll.h"
#include <sstream>
#include <cstdlib>

// ================= FUNGSI BANTU VALIDASI INPUT =================

string trim(const string &str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

string inputStringValid(string prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        input = trim(input);
        if (!input.empty()) {
            return input;
        }
        cout << "Input tidak sesuai! Data tidak boleh kosong. Silakan coba lagi." << endl;
    }
}

string inputKodeValid(string prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        input = trim(input);
        if (input.empty()) {
            cout << "Input tidak sesuai! Kode tidak boleh kosong." << endl;
            continue;
        }
        if (input.find(' ') != string::npos || input.find('\t') != string::npos) {
            cout << "Input tidak sesuai! Kode tidak boleh mengandung spasi (contoh: P01 atau L01)." << endl;
            continue;
        }
        return input;
    }
}

int inputIntValid(string prompt, int minVal, int maxVal) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        line = trim(line);
        if (line.empty()) {
            cout << "Input tidak sesuai! Masukkan angka antara " << minVal << " sampai " << maxVal << "." << endl;
            continue;
        }
        stringstream ss(line);
        int nilai;
        char sisa;
        if ((ss >> nilai) && !(ss >> sisa)) {
            if (nilai >= minVal && nilai <= maxVal) {
                return nilai;
            }
            cout << "Input tidak sesuai! Angka harus berada pada rentang " << minVal << " - " << maxVal << "." << endl;
        } else {
            cout << "Input tidak sesuai! Harap masukkan bilangan bulat yang valid." << endl;
        }
    }
}

int inputPilihanDaftar(string prompt, const int daftar[], int jumlahOpsi) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        line = trim(line);
        if (line.empty()) {
            cout << "Input tidak sesuai! Pilih opsi yang tersedia pada halaman ini." << endl;
            continue;
        }
        stringstream ss(line);
        int nilai;
        char sisa;
        if ((ss >> nilai) && !(ss >> sisa)) {
            for (int i = 0; i < jumlahOpsi; i++) {
                if (nilai == daftar[i]) {
                    return nilai;
                }
            }
            cout << "Input tidak sesuai! Opsi [" << nilai << "] tidak tersedia pada halaman ini." << endl;
        } else {
            cout << "Input tidak sesuai! Harap masukkan angka pilihan menu." << endl;
        }
    }
}

// ================= FUNGSI BANTU TAMPILAN =================

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void tekanEnter() {
    cout << "\nTekan Enter untuk melanjutkan...";
    string dummy;
    getline(cin, dummy);
}

string intToString(int angka) {
    stringstream ss;
    ss << angka;
    return ss.str();
}

string potongTeks(string teks, int maxLen) {
    if ((int)teks.length() <= maxLen) {
        return teks;
    }
    if (maxLen <= 3) {
        return teks.substr(0, maxLen);
    }
    return teks.substr(0, maxLen - 3) + "...";
}

string rataKiri(string teks, int lebar) {
    teks = potongTeks(teks, lebar);
    while ((int)teks.length() < lebar) {
        teks += " ";
    }
    return teks;
}

string rataTengah(string teks, int lebar) {
    teks = potongTeks(teks, lebar);
    int sisa = lebar - (int)teks.length();
    int kiri = sisa / 2;
    int kanan = sisa - kiri;
    string hasil = "";
    for (int i = 0; i < kiri; i++) hasil += " ";
    hasil += teks;
    for (int i = 0; i < kanan; i++) hasil += " ";
    return hasil;
}

int hitungLaguDiPlaylist(adrPlaylist P) {
    int jumlah = 0;
    adrRelasi R = P->relasi;
    while (R != NULL) {
        jumlah++;
        R = R->next;
    }
    return jumlah;
}

int hitungPlaylistDariLagu(ListPlaylist LP, string kodeLagu) {
    int jumlah = 0;
    adrPlaylist P = LP.first;
    while (P != NULL) {
        if (findRelasi(P, kodeLagu) != NULL) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

void tampilkanReferensiLagu(ListLagu LL) {
    cout << "Daftar Lagu Tersedia: ";
    adrLagu C = LL.first;
    if (C == NULL) {
        cout << "(Kosong)" << endl;
        return;
    }
    bool pertama = true;
    while (C != NULL) {
        if (!pertama) cout << ", ";
        cout << "[" << C->info.kodeLagu << "] " << C->info.judul;
        pertama = false;
        C = C->next;
    }
    cout << endl;
}

void tampilkanReferensiPlaylist(ListPlaylist LP) {
    cout << "Daftar Playlist Tersedia: ";
    adrPlaylist P = LP.first;
    if (P == NULL) {
        cout << "(Kosong)" << endl;
        return;
    }
    bool pertama = true;
    while (P != NULL) {
        if (!pertama) cout << ", ";
        cout << "[" << P->info.kodePlaylist << "] " << P->info.namaPlaylist;
        pertama = false;
        P = P->next;
    }
    cout << endl;
}

// ================= TAMPILAN HALAMAN 1 =================

void tampilkanTabelNormal(ListPlaylist LP, ListLagu LL) {
    cout << "+--------------------------------------+--------------------------------------+" << endl;
    cout << "|" << rataTengah("DAFTAR PLAYLIST", 38) << "|" << rataTengah("DAFTAR LAGU", 38) << "|" << endl;
    cout << "+---------------------------+----------+---------------------------+----------+" << endl;
    cout << "| " << rataKiri("Nama Playlist", 25) << " | " << rataKiri("Jml Lagu", 8)
         << " | " << rataKiri("Nama Lagu", 25) << " | " << rataKiri("Jml Plst", 8) << " |" << endl;
    cout << "+---------------------------+----------+---------------------------+----------+" << endl;

    adrPlaylist P = LP.first;
    adrLagu C = LL.first;

    if (P == NULL && C == NULL) {
        cout << "| " << rataKiri("(Belum ada playlist)", 25) << " | " << rataKiri("-", 8)
             << " | " << rataKiri("(Belum ada lagu)", 25) << " | " << rataKiri("-", 8) << " |" << endl;
    } else {
        bool barisPertama = true;
        while (P != NULL || C != NULL) {
            string colNamaP = "";
            string colJmlL = "";
            string colNamaL = "";
            string colJmlP = "";

            if (P != NULL) {
                colNamaP = "[" + P->info.kodePlaylist + "] " + P->info.namaPlaylist;
                colJmlL = intToString(hitungLaguDiPlaylist(P)) + " lagu";
                P = P->next;
            } else if (barisPertama && LP.first == NULL) {
                colNamaP = "(Belum ada playlist)";
                colJmlL = "-";
            }

            if (C != NULL) {
                colNamaL = "[" + C->info.kodeLagu + "] " + C->info.judul;
                colJmlP = intToString(hitungPlaylistDariLagu(LP, C->info.kodeLagu)) + " plst";
                C = C->next;
            } else if (barisPertama && LL.first == NULL) {
                colNamaL = "(Belum ada lagu)";
                colJmlP = "-";
            }

            cout << "| " << rataKiri(colNamaP, 25) << " | " << rataKiri(colJmlL, 8)
                 << " | " << rataKiri(colNamaL, 25) << " | " << rataKiri(colJmlP, 8) << " |" << endl;
            barisPertama = false;
        }
    }
}

void tampilkanTabelMode13(ListPlaylist LP) {
    cout << "+-----------------------------------------------------------------------------+" << endl;
    cout << "|" << rataTengah("DAFTAR PLAYLIST BESERTA LAGUNYA [POIN 13]", 77) << "|" << endl;
    cout << "+----------------------------------+------------------------------------------+" << endl;
    cout << "| " << rataKiri("Nama Playlist", 32) << " | " << rataKiri("Daftar Lagu di Dalam Playlist", 40) << " |" << endl;
    cout << "+----------------------------------+------------------------------------------+" << endl;

    if (LP.first == NULL) {
        cout << "| " << rataKiri("(List Playlist masih kosong)", 32) << " | " << rataKiri("-", 40) << " |" << endl;
        return;
    }

    adrPlaylist P = LP.first;
    while (P != NULL) {
        string labelP = "[" + P->info.kodePlaylist + "] " + P->info.namaPlaylist;
        adrRelasi R = P->relasi;
        if (R == NULL) {
            cout << "| " << rataKiri(labelP, 32) << " | " << rataKiri("(Belum ada lagu)", 40) << " |" << endl;
        } else {
            bool barisPertama = true;
            while (R != NULL) {
                string labelL = "- [" + R->lagu->info.kodeLagu + "] " + R->lagu->info.judul + " - " + R->lagu->info.artis;
                cout << "| " << rataKiri(barisPertama ? labelP : "", 32)
                     << " | " << rataKiri(labelL, 40) << " |" << endl;
                barisPertama = false;
                R = R->next;
            }
        }
        if (P->next != NULL) {
            cout << "+----------------------------------+------------------------------------------+" << endl;
        }
        P = P->next;
    }
}

void tampilkanTabelMode14(ListPlaylist LP, ListLagu LL) {
    cout << "+-----------------------------------------------------------------------------+" << endl;
    cout << "|" << rataTengah("DAFTAR LAGU BESERTA PLAYLISTNYA [POIN 14]", 77) << "|" << endl;
    cout << "+----------------------------------+------------------------------------------+" << endl;
    cout << "| " << rataKiri("Nama Lagu", 32) << " | " << rataKiri("Daftar Playlist yang Terhubung", 40) << " |" << endl;
    cout << "+----------------------------------+------------------------------------------+" << endl;

    if (LL.first == NULL) {
        cout << "| " << rataKiri("(List Lagu masih kosong)", 32) << " | " << rataKiri("-", 40) << " |" << endl;
        return;
    }

    adrLagu C = LL.first;
    while (C != NULL) {
        string labelL = "[" + C->info.kodeLagu + "] " + C->info.judul;
        adrPlaylist P = LP.first;
        bool adaRelasi = false;
        bool barisPertama = true;

        while (P != NULL) {
            if (findRelasi(P, C->info.kodeLagu) != NULL) {
                string labelP = "- [" + P->info.kodePlaylist + "] " + P->info.namaPlaylist;
                cout << "| " << rataKiri(barisPertama ? labelL : "", 32)
                     << " | " << rataKiri(labelP, 40) << " |" << endl;
                adaRelasi = true;
                barisPertama = false;
            }
            P = P->next;
        }

        if (!adaRelasi) {
            cout << "| " << rataKiri(labelL, 32) << " | " << rataKiri("(Belum masuk ke playlist mana pun)", 40) << " |" << endl;
        }

        if (C->next != NULL) {
            cout << "+----------------------------------+------------------------------------------+" << endl;
        }
        C = C->next;
    }
}

void tampilkanHalaman1(ListPlaylist LP, ListLagu LL, int modeTabel) {
    cout << "===============================================================================" << endl;
    cout << rataTengah("PLAYLIST MANAGER - MULTI LINKED LIST TIPE A", 79) << endl;
    cout << rataTengah("[ HALAMAN 1 : HALAMAN AWAL ]", 79) << endl;
    cout << "===============================================================================" << endl;

    if (modeTabel == 13) {
        tampilkanTabelMode13(LP);
    } else if (modeTabel == 14) {
        tampilkanTabelMode14(LP, LL);
    } else {
        tampilkanTabelNormal(LP, LL);
    }

    cout << "+------------+------------+------------+------------+------------+------------+" << endl;
    cout << "| [1] Tambah | [2] Hapus  | [3] Cari   | [4] Tambah | [5] Hapus  | [6] Cari   |" << endl;
    cout << "|  Playlist  |  Playlist  |  Playlist  |    Lagu    |    Lagu    |    Lagu    |" << endl;
    cout << "+------------+------------+------------+------------+------------+------------+" << endl;
    cout << "|" << rataTengah("[7] Pilih Playlist (Ke Halaman 2)", 38)
         << "|" << rataTengah("[8] Cari Lagu dlm Playlist (Hal 3)", 38) << "|" << endl;
    cout << "+--------------------------------------+--------------------------------------+" << endl;

    cout << "\n===============================================================================" << endl;
    cout << rataTengah("MENU KHUSUS (FITUR TAMBAHAN)", 79) << endl;
    cout << "===============================================================================" << endl;
    if (modeTabel == 13) {
        cout << " [13] Kembali ke Tampilan Awal (Daftar Playlist & Lagu)               [Poin m]" << endl;
    } else {
        cout << " [13] Tampilkan Semua Playlist Beserta Lagunya                        [Poin m]" << endl;
    }
    if (modeTabel == 14) {
        cout << " [14] Kembali ke Tampilan Awal (Daftar Playlist & Lagu)               [Poin n]" << endl;
    } else {
        cout << " [14] Tampilkan Semua Lagu Beserta Playlistnya                        [Poin n]" << endl;
    }
    cout << " [17] Hitung Jumlah Playlist untuk Satu Lagu                          [Poin q]" << endl;
    cout << " [18] Hitung Lagu yang Belum Masuk Playlist                           [Poin r]" << endl;
    cout << " [0]  Keluar Program                                                          " << endl;
    cout << "===============================================================================" << endl;
}

// ================= TAMPILAN HALAMAN 2 =================

void tampilkanHalaman2(adrPlaylist P) {
    string judulHeader = "HALAMAN PLAYLIST YANG DIPILIH : " + P->info.namaPlaylist + " (" + P->info.kodePlaylist + ")";
    string infoDetail = "Pembuat: " + P->info.pembuat + " | Tahun: " + intToString(P->info.tahunDibuat)
                      + " | Jumlah Lagu: " + intToString(hitungLaguDiPlaylist(P));

    cout << "===============================================================================" << endl;
    cout << rataTengah("PLAYLIST MANAGER - MULTI LINKED LIST TIPE A", 79) << endl;
    cout << rataTengah("[ HALAMAN 2 : PILIH PLAYLIST ]", 79) << endl;
    cout << "===============================================================================" << endl;
    cout << "+-----------------------------------------------------------------------------+" << endl;
    cout << "|" << rataTengah(judulHeader, 77) << "|" << endl;
    cout << "|" << rataTengah(infoDetail, 77) << "|" << endl;
    cout << "+-----------------------------------------------------------------------------+" << endl;

    adrRelasi R = P->relasi;
    if (R == NULL) {
        cout << "| " << rataKiri("- (Belum ada lagu di dalam playlist ini)", 75) << " |" << endl;
    } else {
        int no = 1;
        while (R != NULL) {
            string barisLagu = "- [" + R->lagu->info.kodeLagu + "] " + R->lagu->info.judul
                             + " - " + R->lagu->info.artis + " (" + R->lagu->info.genre
                             + ", " + intToString(R->lagu->info.durasiDetik) + " dtk)";
            cout << "| " << rataKiri(barisLagu, 75) << " |" << endl;
            no++;
            R = R->next;
        }
    }

    cout << "+--------------------------------------+--------------------------------------+" << endl;
    cout << "|" << rataTengah("Tambah Lagu [1]  [Poin c]", 38)
         << "|" << rataTengah("Hapus Lagu [2]  [Poin f]", 38) << "|" << endl;
    cout << "+--------------------------------------+--------------------------------------+" << endl;
    cout << "|" << rataTengah("Edit Lagu [3]  [Poin s]", 77) << "|" << endl;
    cout << "+-----------------------------------------------------------------------------+" << endl;
    cout << "| " << rataKiri("[4] Ganti Playlist Lain  |  [5] Ke Halaman 3  |  [0] Kembali ke Halaman 1", 75) << " |" << endl;
    cout << "+-----------------------------------------------------------------------------+" << endl;
}

// ================= TAMPILAN HALAMAN 3 =================

void tampilkanHalaman3(ListPlaylist LP, ListLagu LL, string kodeLaguDicari) {
    cout << "===============================================================================" << endl;
    cout << rataTengah("PLAYLIST MANAGER - MULTI LINKED LIST TIPE A", 79) << endl;
    cout << rataTengah("[ HALAMAN 3 : CARI LAGU DALAM PLAYLIST ]", 79) << endl;
    cout << "===============================================================================" << endl;
    cout << "+-----------------------------------------------------------------------------+" << endl;
    cout << "|" << rataTengah("HALAMAN LAGU DALAM PLAYLIST", 77) << "|" << endl;
    cout << "+--------------------------------------+--------------------------------------+" << endl;
    cout << "|" << rataTengah("Lagu yang dicari", 38) << "|" << rataTengah("Playlist", 38) << "|" << endl;
    cout << "+--------------------------------------+--------------------------------------+" << endl;

    adrLagu C = NULL;
    if (!kodeLaguDicari.empty()) {
        C = findLagu(LL, kodeLaguDicari);
    }

    if (C == NULL) {
        cout << "| " << rataKiri("(Belum ada lagu yang dicari)", 36)
             << " | " << rataKiri("(Pilih [1] untuk mencari lagu)", 36) << " |" << endl;
    } else {
        string infoKiri[3];
        infoKiri[0] = "[" + C->info.kodeLagu + "] " + C->info.judul;
        infoKiri[1] = "Artis : " + C->info.artis;
        infoKiri[2] = "Genre : " + C->info.genre + " (" + intToString(C->info.durasiDetik) + " dtk)";

        adrPlaylist P = LP.first;
        int idxKiri = 0;
        int ketemu = 0;

        while (P != NULL) {
            if (findRelasi(P, C->info.kodeLagu) != NULL) {
                string kiri = (idxKiri < 3) ? infoKiri[idxKiri] : "";
                string kanan = "- [" + P->info.kodePlaylist + "] " + P->info.namaPlaylist;
                cout << "| " << rataKiri(kiri, 36) << " | " << rataKiri(kanan, 36) << " |" << endl;
                idxKiri++;
                ketemu++;
            }
            P = P->next;
        }

        if (ketemu == 0) {
            cout << "| " << rataKiri(infoKiri[0], 36)
                 << " | " << rataKiri("(Belum masuk ke playlist mana pun)", 36) << " |" << endl;
            idxKiri = 1;
        }

        while (idxKiri < 3) {
            cout << "| " << rataKiri(infoKiri[idxKiri], 36)
                 << " | " << rataKiri("", 36) << " |" << endl;
            idxKiri++;
        }
    }

    cout << "+--------------------------------------+--------------------------------------+" << endl;
    cout << "| " << rataKiri("[1] Cari Playlist dari Lagu Tertentu                               [Poin o]", 75) << " |" << endl;
    cout << "| " << rataKiri("[2] Cari Relasi Lagu di Playlist Tertentu                          [Poin i]", 75) << " |" << endl;
    cout << "| " << rataKiri("[3] Pindah ke Halaman 2 (Pilih Playlist)", 75) << " |" << endl;
    cout << "| " << rataKiri("[0] Kembali ke Halaman 1 (Halaman Awal)", 75) << " |" << endl;
    cout << "+-----------------------------------------------------------------------------+" << endl;
}

// ================= PROGRAM UTAMA =================

int main() {
    ListPlaylist LP;
    ListLagu LL;
    createListPlaylist(LP);
    createListLagu(LL);

    int halamanAktif = 1;      // 1 = Halaman Awal, 2 = Pilih Playlist, 3 = Cari Lagu dlm Playlist
    int modeTabel = 0;         // 0 = Normal, 13 = Playlist + Lagu, 14 = Lagu + Playlist
    string kodePlaylistAktif = "";
    string kodeLaguDicari = "";
    bool jalan = true;

    while (jalan) {
        clearScreen();

        if (halamanAktif == 1) {
            tampilkanHalaman1(LP, LL, modeTabel);
            const int opsiHal1[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 13, 14, 17, 18};
            int pilihan = inputPilihanDaftar("Pilih opsi menu (0-8, 13, 14, 17, 18): ", opsiHal1, 13);

            switch (pilihan) {
                case 1: { // [Poin a] Tambah Playlist
                    InfoPlaylist dataP;
                    cout << "\n--- TAMBAH PLAYLIST BARU ---" << endl;
                    dataP.kodePlaylist = inputKodeValid("Kode Playlist (contoh: P01): ");
                    if (findPlaylist(LP, dataP.kodePlaylist) != NULL) {
                        cout << "Gagal: Kode playlist \"" << dataP.kodePlaylist << "\" sudah terdaftar!" << endl;
                        tekanEnter();
                        break;
                    }
                    dataP.namaPlaylist = inputStringValid("Nama Playlist: ");
                    dataP.pembuat = inputStringValid("Pembuat: ");
                    dataP.tahunDibuat = inputIntValid("Tahun Dibuat (1900-2100): ", 1900, 2100);
                    insertLastPlaylist(LP, dataP);
                    tekanEnter();
                    break;
                }
                case 2: { // [Poin d] Hapus Playlist
                    cout << "\n--- HAPUS PLAYLIST ---" << endl;
                    if (LP.first == NULL) {
                        cout << "List Playlist masih kosong. Tidak ada playlist yang sesuai." << endl;
                        tekanEnter();
                        break;
                    }
                    string kP = inputKodeValid("Masukkan Kode Playlist yang akan dihapus: ");
                    deletePlaylist(LP, kP);
                    if (kodePlaylistAktif == kP) {
                        kodePlaylistAktif = "";
                    }
                    tekanEnter();
                    break;
                }
                case 3: { // [Poin g] Cari Playlist
                    cout << "\n--- CARI PLAYLIST ---" << endl;
                    if (LP.first == NULL) {
                        cout << "List Playlist masih kosong. Tidak ada playlist yang sesuai." << endl;
                        tekanEnter();
                        break;
                    }
                    string kP = inputKodeValid("Masukkan Kode Playlist: ");
                    adrPlaylist P = findPlaylist(LP, kP);
                    if (P != NULL) {
                        cout << "Playlist ditemukan!" << endl;
                        cout << "Kode    : " << P->info.kodePlaylist << endl;
                        cout << "Nama    : " << P->info.namaPlaylist << endl;
                        cout << "Pembuat : " << P->info.pembuat << endl;
                        cout << "Tahun   : " << P->info.tahunDibuat << endl;
                    } else {
                        cout << "Tidak ada playlist yang sesuai dengan kode \"" << kP << "\"." << endl;
                    }
                    tekanEnter();
                    break;
                }
                case 4: { // [Poin b] Tambah Lagu
                    InfoLagu dataL;
                    cout << "\n--- TAMBAH LAGU BARU ---" << endl;
                    dataL.kodeLagu = inputKodeValid("Kode Lagu (contoh: L01): ");
                    if (findLagu(LL, dataL.kodeLagu) != NULL) {
                        cout << "Gagal: Kode lagu \"" << dataL.kodeLagu << "\" sudah terdaftar!" << endl;
                        tekanEnter();
                        break;
                    }
                    dataL.judul = inputStringValid("Judul Lagu: ");
                    dataL.artis = inputStringValid("Artis: ");
                    dataL.genre = inputStringValid("Genre: ");
                    dataL.durasiDetik = inputIntValid("Durasi dalam detik (1-36000): ", 1, 36000);
                    insertLastLagu(LL, dataL);
                    tekanEnter();
                    break;
                }
                case 5: { // [Poin e] Hapus Lagu
                    cout << "\n--- HAPUS LAGU ---" << endl;
                    if (LL.first == NULL) {
                        cout << "List Lagu masih kosong. Tidak ada lagu yang sesuai." << endl;
                        tekanEnter();
                        break;
                    }
                    string kL = inputKodeValid("Masukkan Kode Lagu yang akan dihapus: ");
                    deleteLagu(LP, LL, kL);
                    if (kodeLaguDicari == kL) {
                        kodeLaguDicari = "";
                    }
                    tekanEnter();
                    break;
                }
                case 6: { // [Poin h] Cari Lagu
                    cout << "\n--- CARI LAGU ---" << endl;
                    if (LL.first == NULL) {
                        cout << "List Lagu masih kosong. Tidak ada lagu yang sesuai." << endl;
                        tekanEnter();
                        break;
                    }
                    string kL = inputKodeValid("Masukkan Kode Lagu: ");
                    adrLagu C = findLagu(LL, kL);
                    if (C != NULL) {
                        cout << "Lagu ditemukan!" << endl;
                        cout << "Kode   : " << C->info.kodeLagu << endl;
                        cout << "Judul  : " << C->info.judul << endl;
                        cout << "Artis  : " << C->info.artis << endl;
                        cout << "Genre  : " << C->info.genre << endl;
                        cout << "Durasi : " << C->info.durasiDetik << " detik" << endl;
                    } else {
                        cout << "Tidak ada lagu yang sesuai dengan kode \"" << kL << "\"." << endl;
                    }
                    tekanEnter();
                    break;
                }
                case 7: { // Pindah ke Halaman 2 (Pilih Playlist) [Poin l]
                    cout << "\n--- PILIH PLAYLIST (HALAMAN 2) ---" << endl;
                    if (LP.first == NULL) {
                        cout << "List Playlist masih kosong. Tambahkan playlist terlebih dahulu." << endl;
                        tekanEnter();
                        break;
                    }
                    string kP = inputKodeValid("Masukkan Kode Playlist yang ingin dibuka: ");
                    adrPlaylist P = findPlaylist(LP, kP);
                    if (P == NULL) {
                        cout << "Tidak ada playlist yang sesuai dengan kode \"" << kP << "\"." << endl;
                        tekanEnter();
                        break;
                    }
                    kodePlaylistAktif = kP;
                    halamanAktif = 2;
                    break;
                }
                case 8: { // Pindah ke Halaman 3 (Cari Lagu dalam Playlist)
                    halamanAktif = 3;
                    break;
                }
                case 13: { // [Poin m] Toggle Tabel Semua Playlist Beserta Lagunya
                    if (modeTabel == 13) {
                        modeTabel = 0;
                    } else {
                        modeTabel = 13;
                    }
                    break;
                }
                case 14: { // [Poin n] Toggle Tabel Semua Lagu Beserta Playlistnya
                    if (modeTabel == 14) {
                        modeTabel = 0;
                    } else {
                        modeTabel = 14;
                    }
                    break;
                }
                case 17: { // [Poin q] Hitung Jumlah Playlist untuk Satu Lagu
                    cout << "\n--- HITUNG JUMLAH PLAYLIST UNTUK SATU LAGU ---" << endl;
                    if (LL.first == NULL) {
                        cout << "List Lagu masih kosong. Tidak ada lagu yang sesuai." << endl;
                        tekanEnter();
                        break;
                    }
                    string kL = inputKodeValid("Masukkan Kode Lagu: ");
                    countPlaylistByLagu(LP, LL, kL);
                    tekanEnter();
                    break;
                }
                case 18: { // [Poin r] Hitung Lagu yang Belum Masuk Playlist
                    if (LL.first == NULL) {
                        cout << "\nList Lagu masih kosong (0 lagu tanpa relasi)." << endl;
                    } else {
                        int jumlah = countChildTanpaRelasi(LP, LL);
                        cout << "\nJumlah lagu yang belum masuk ke playlist mana pun: " << jumlah << " lagu." << endl;
                    }
                    tekanEnter();
                    break;
                }
                case 0: {
                    cout << "\nKeluar dari program. Terima kasih!" << endl;
                    jalan = false;
                    break;
                }
            }
        } else if (halamanAktif == 2) {
            adrPlaylist P = findPlaylist(LP, kodePlaylistAktif);
            if (P == NULL) {
                halamanAktif = 1;
                continue;
            }

            tampilkanHalaman2(P);
            const int opsiHal2[] = {0, 1, 2, 3, 4, 5};
            int pilihan = inputPilihanDaftar("Pilih opsi Halaman 2 (0-5): ", opsiHal2, 6);

            switch (pilihan) {
                case 1: { // [Poin c] Hubungkan Playlist & Lagu (Tambah Lagu ke Playlist)
                    cout << "\n--- TAMBAH LAGU KE PLAYLIST \"" << P->info.namaPlaylist << "\" ---" << endl;
                    if (LL.first == NULL) {
                        cout << "List Lagu masih kosong. Tambahkan lagu terlebih dahulu di Halaman 1." << endl;
                        tekanEnter();
                        break;
                    }
                    tampilkanReferensiLagu(LL);
                    string kL = inputKodeValid("Masukkan Kode Lagu yang akan ditambahkan: ");
                    insertLastRelasi(LP, LL, P->info.kodePlaylist, kL);
                    tekanEnter();
                    break;
                }
                case 2: { // [Poin f] Hapus Relasi Lagu dari Playlist
                    cout << "\n--- HAPUS LAGU DARI PLAYLIST \"" << P->info.namaPlaylist << "\" ---" << endl;
                    if (P->relasi == NULL) {
                        cout << "Playlist \"" << P->info.kodePlaylist << "\" belum memiliki lagu apa pun." << endl;
                        tekanEnter();
                        break;
                    }
                    string kL = inputKodeValid("Masukkan Kode Lagu yang akan dilepas: ");
                    deleteRelasi(LP, P->info.kodePlaylist, kL);
                    tekanEnter();
                    break;
                }
                case 3: { // [Poin s] Edit Relasi (Ganti Lagu di Playlist)
                    cout << "\n--- EDIT LAGU DI PLAYLIST \"" << P->info.namaPlaylist << "\" ---" << endl;
                    if (P->relasi == NULL) {
                        cout << "Playlist \"" << P->info.kodePlaylist << "\" belum memiliki lagu untuk diganti." << endl;
                        tekanEnter();
                        break;
                    }
                    tampilkanReferensiLagu(LL);
                    string kLLama = inputKodeValid("Masukkan Kode Lagu Lama (yang ingin diganti): ");
                    if (findRelasi(P, kLLama) == NULL) {
                        cout << "Tidak ada lagu yang sesuai (\"" << kLLama
                             << "\") di dalam playlist \"" << P->info.kodePlaylist << "\"." << endl;
                        tekanEnter();
                        break;
                    }
                    string kLBaru = inputKodeValid("Masukkan Kode Lagu Baru (sebagai pengganti): ");
                    editRelasi(LP, LL, P->info.kodePlaylist, kLLama, kLBaru);
                    tekanEnter();
                    break;
                }
                case 4: { // Ganti Playlist Lain
                    cout << "\n--- GANTI PLAYLIST ---" << endl;
                    tampilkanReferensiPlaylist(LP);
                    string kP = inputKodeValid("Masukkan Kode Playlist tujuan: ");
                    if (findPlaylist(LP, kP) == NULL) {
                        cout << "Tidak ada playlist yang sesuai dengan kode \"" << kP << "\"." << endl;
                        tekanEnter();
                    } else {
                        kodePlaylistAktif = kP;
                    }
                    break;
                }
                case 5: { // Pindah ke Halaman 3
                    halamanAktif = 3;
                    break;
                }
                case 0: { // Kembali ke Halaman 1
                    halamanAktif = 1;
                    break;
                }
            }
        } else if (halamanAktif == 3) {
            tampilkanHalaman3(LP, LL, kodeLaguDicari);
            const int opsiHal3[] = {0, 1, 2, 3};
            int pilihan = inputPilihanDaftar("Pilih opsi Halaman 3 (0-3): ", opsiHal3, 4);

            switch (pilihan) {
                case 1: { // [Poin o] Tampilkan Playlist dari Lagu Tertentu
                    cout << "\n--- CARI PLAYLIST YANG MEMUAT LAGU TERTENTU ---" << endl;
                    if (LL.first == NULL) {
                        cout << "List Lagu masih kosong. Tidak ada lagu yang sesuai." << endl;
                        tekanEnter();
                        break;
                    }
                    tampilkanReferensiLagu(LL);
                    string kL = inputKodeValid("Masukkan Kode Lagu yang dicari: ");
                    adrLagu C = findLagu(LL, kL);
                    if (C == NULL) {
                        cout << "Tidak ada lagu yang sesuai dengan kode \"" << kL << "\"." << endl;
                        tekanEnter();
                        break;
                    }
                    kodeLaguDicari = kL;
                    break;
                }
                case 2: { // [Poin i] Cari Relasi Lagu di Playlist Tertentu
                    cout << "\n--- CARI RELASI PLAYLIST & LAGU ---" << endl;
                    if (LP.first == NULL) {
                        cout << "List Playlist masih kosong. Tidak ada playlist yang sesuai." << endl;
                        tekanEnter();
                        break;
                    }
                    if (LL.first == NULL) {
                        cout << "List Lagu masih kosong. Tidak ada lagu yang sesuai." << endl;
                        tekanEnter();
                        break;
                    }
                    tampilkanReferensiPlaylist(LP);
                    string kP = inputKodeValid("Masukkan Kode Playlist: ");
                    adrPlaylist P = findPlaylist(LP, kP);
                    if (P == NULL) {
                        cout << "Tidak ada playlist yang sesuai dengan kode \"" << kP << "\"." << endl;
                        tekanEnter();
                        break;
                    }
                    tampilkanReferensiLagu(LL);
                    string kL = inputKodeValid("Masukkan Kode Lagu: ");
                    adrLagu C = findLagu(LL, kL);
                    if (C == NULL) {
                        cout << "Tidak ada lagu yang sesuai dengan kode \"" << kL << "\"." << endl;
                        tekanEnter();
                        break;
                    }
                    kodeLaguDicari = kL;
                    adrRelasi R = findRelasi(P, kL);
                    if (R != NULL) {
                        cout << "Relasi ditemukan! Lagu \"" << C->info.judul << "\" (" << kL
                             << ") ada di Playlist \"" << P->info.namaPlaylist << "\" (" << kP << ")." << endl;
                    } else {
                        cout << "Relasi tidak ditemukan. Lagu \"" << kL
                             << "\" tidak terdapat di Playlist \"" << kP << "\"." << endl;
                    }
                    tekanEnter();
                    break;
                }
                case 3: { // Pindah ke Halaman 2 (Pilih Playlist)
                    cout << "\n--- PINDAH KE HALAMAN 2 (PILIH PLAYLIST) ---" << endl;
                    if (LP.first == NULL) {
                        cout << "List Playlist masih kosong. Tambahkan playlist terlebih dahulu di Halaman 1." << endl;
                        tekanEnter();
                        break;
                    }
                    tampilkanReferensiPlaylist(LP);
                    string kP = inputKodeValid("Masukkan Kode Playlist yang ingin dibuka: ");
                    if (findPlaylist(LP, kP) == NULL) {
                        cout << "Tidak ada playlist yang sesuai dengan kode \"" << kP << "\"." << endl;
                        tekanEnter();
                        break;
                    }
                    kodePlaylistAktif = kP;
                    halamanAktif = 2;
                    break;
                }
                case 0: { // Kembali ke Halaman 1
                    halamanAktif = 1;
                    break;
                }
            }
        }
    }

    return 0;
}
