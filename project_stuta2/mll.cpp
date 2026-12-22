#include "mll.h"

// ================= LIST CHILD (ANGGOTA 2) =================
void createListLagu(ListLagu &LL) {
    LL.first = NULL;
}

adrLagu alokasiLagu(InfoLagu data) {
    adrLagu C = new ElmLagu;
    C->info = data;
    C->next = NULL;
    return C;
}

// [POIN h] Mencari lagu berdasarkan kodeLagu
adrLagu findLagu(ListLagu LL, string kodeLagu) {
    adrLagu C = LL.first;
    while (C != NULL) {
        if (C->info.kodeLagu == kodeLagu) {
            return C;
        }
        C = C->next;
    }
    return NULL;
}

// [POIN b] Menambahkan lagu baru ke akhir ListLagu
void insertLastLagu(ListLagu &LL, InfoLagu data) {
    if (findLagu(LL, data.kodeLagu) != NULL) {
        cout << "Gagal: Kode lagu " << data.kodeLagu << " sudah digunakan!" << endl;
        return;
    }
    adrLagu C = alokasiLagu(data);
    if (LL.first == NULL) {
        LL.first = C;
    } else {
        adrLagu Q = LL.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
    cout << "Berhasil menambahkan lagu: " << data.judul
         << " (" << data.kodeLagu << ")" << endl;
}

// [POIN e] Menghapus lagu beserta seluruh relasi yang menunjuk ke lagu tersebut
void deleteLagu(ListPlaylist &LP, ListLagu &LL, string kodeLagu) {
    if (LL.first == NULL) {
        cout << "List Lagu kosong. Tidak ada lagu yang sesuai." << endl;
        return;
    }
    adrLagu C = LL.first;
    adrLagu prev = NULL;
    while (C != NULL && C->info.kodeLagu != kodeLagu) {
        prev = C;
        C = C->next;
    }
    if (C == NULL) {
        cout << "Tidak ada lagu yang sesuai dengan kode \"" << kodeLagu << "\"." << endl;
        return;
    }

    // Hapus seluruh relasi di semua playlist yang mengarah ke lagu C
    adrPlaylist P = LP.first;
    while (P != NULL) {
        adrRelasi R = P->relasi;
        adrRelasi prevR = NULL;
        while (R != NULL) {
            if (R->lagu == C) {
                adrRelasi tempR = R;
                R = R->next;
                if (prevR == NULL) {
                    P->relasi = R;
                } else {
                    prevR->next = R;
                }
                delete tempR;
            } else {
                prevR = R;
                R = R->next;
            }
        }
        P = P->next;
    }

    if (prev == NULL) {
        LL.first = C->next;
    } else {
        prev->next = C->next;
    }
    delete C;
    cout << "Lagu \"" << kodeLagu << "\" berhasil dihapus." << endl;
}

// [POIN k] Menampilkan seluruh data lagu
void showAllLagu(ListLagu LL) {
    if (LL.first == NULL) {
        cout << "List Lagu masih kosong." << endl;
        return;
    }
    cout << "\n=== DAFTAR LAGU ===" << endl;
    adrLagu C = LL.first;
    while (C != NULL) {
        cout << "Kode   : " << C->info.kodeLagu << endl;
        cout << "Judul  : " << C->info.judul << endl;
        cout << "Artis  : " << C->info.artis << endl;
        cout << "Genre  : " << C->info.genre << endl;
        cout << "Durasi : " << C->info.durasiDetik << " detik" << endl;
        cout << "------------------------" << endl;
        C = C->next;
    }
}


// [POIN m] Show setiap data parent beserta child-nya
void showAllPlaylistWithLagu(ListPlaylist LP) {
    if (LP.first == NULL) {
        cout << "List Playlist masih kosong." << endl;
        return;
    }
    cout << "\n=== SEMUA PLAYLIST BESERTA LAGU ===" << endl;
    adrPlaylist P = LP.first;
    while (P != NULL) {
        cout << "[" << P->info.kodePlaylist << "] " << P->info.namaPlaylist
             << " (Kurator: " << P->info.pembuat << ", " << P->info.tahunDibuat << ")" << endl;
        adrRelasi R = P->relasi;
        if (R == NULL) {
            cout << "  -> (Tidak ada lagu)" << endl;
        }
        while (R != NULL) {
            cout << "  -> [" << R->lagu->info.kodeLagu << "] "
                 << R->lagu->info.judul << " - " << R->lagu->info.artis << endl;
            R = R->next;
        }
        P = P->next;
    }
}

// [POIN o] Show data parent dari child tertentu
void showPlaylistByLagu(ListPlaylist LP, ListLagu LL, string kodeLagu) {
    adrLagu C = findLagu(LL, kodeLagu);
    if (C == NULL) {
        cout << "Tidak ada lagu yang sesuai dengan kode \"" << kodeLagu << "\"." << endl;
        return;
    }
    cout << "\n=== PLAYLIST YANG MEMUAT LAGU: " << C->info.judul
         << " (" << kodeLagu << ") ===" << endl;
    adrPlaylist P = LP.first;
    int ketemu = 0;
    while (P != NULL) {
        if (findRelasi(P, kodeLagu) != NULL) {
            cout << " [" << P->info.kodePlaylist << "] " << P->info.namaPlaylist
                 << " (Kurator: " << P->info.pembuat << ")" << endl;
            ketemu++;
        }
        P = P->next;
    }
    if (ketemu == 0) {
        cout << " (Lagu belum masuk ke playlist mana pun)" << endl;
    }
}

// [POIN p] Count relation tiap parent
void countLaguPerPlaylist(ListPlaylist LP) {
    if (LP.first == NULL) {
        cout << "List Playlist masih kosong." << endl;
        return;
    }
    cout << "\n=== JUMLAH LAGU PER PLAYLIST ===" << endl;
    adrPlaylist P = LP.first;
    while (P != NULL) {
        int jumlah = 0;
        adrRelasi R = P->relasi;
        while (R != NULL) {
            jumlah++;
            R = R->next;
        }
        cout << " " << P->info.kodePlaylist << " (" << P->info.namaPlaylist
             << ") : " << jumlah << " lagu" << endl;
        P = P->next;
    }
}

// [POIN q] Count relation dari child tertentu
int countPlaylistByLagu(ListPlaylist LP, ListLagu LL, string kodeLagu) {
    adrLagu C = findLagu(LL, kodeLagu);
    if (C == NULL) {
        cout << "Tidak ada lagu yang sesuai dengan kode \"" << kodeLagu << "\"." << endl;
        return 0;
    }
    int jumlah = 0;
    adrPlaylist P = LP.first;
    while (P != NULL) {
        if (findRelasi(P, kodeLagu) != NULL) {
            jumlah++;
        }
        P = P->next;
    }
    cout << "Jumlah playlist yang memuat " << C->info.judul << " (" << kodeLagu
         << ") : " << jumlah << " playlist" << endl;
    return jumlah;
}


// [POIN r] Count child tanpa relasi
int countChildTanpaRelasi(ListPlaylist LP, ListLagu LL) {
    int count = 0;
    adrLagu C = LL.first;
    while (C != NULL) {
        bool adaRelasi = false;
        adrPlaylist P = LP.first;
        while (P != NULL) {
            if (findRelasi(P, C->info.kodeLagu) != NULL) {
                adaRelasi = true;
                break;
            }
            P = P->next;
        }
        if (!adaRelasi) {
            count++;
        }
        C = C->next;
    }
    return count;
}

// [POIN s] Edit relasi / mengganti child dari parent tertentu
void editRelasi(ListPlaylist &LP, ListLagu LL, string kodePlaylist, string kodeLaguLama, string kodeLaguBaru) {
    adrPlaylist P = findPlaylist(LP, kodePlaylist);
    if (P == NULL) {
        cout << "Gagal edit: Tidak ada playlist yang sesuai dengan kode \"" << kodePlaylist << "\"." << endl;
        return;
    }
    adrRelasi R = findRelasi(P, kodeLaguLama);
    if (R == NULL) {
        cout << "Gagal edit: Tidak ada lagu yang sesuai (\"" << kodeLaguLama
             << "\") di dalam playlist \"" << kodePlaylist << "\"." << endl;
        return;
    }
    adrLagu C_baru = findLagu(LL, kodeLaguBaru);
    if (C_baru == NULL) {
        cout << "Gagal edit: Tidak ada lagu pengganti yang sesuai dengan kode \"" << kodeLaguBaru << "\"." << endl;
        return;
    }
    if (kodeLaguLama == kodeLaguBaru) {
        cout << "Gagal edit: Kode lagu baru sama dengan kode lagu lama." << endl;
        return;
    }
    if (findRelasi(P, kodeLaguBaru) != NULL) {
        cout << "Gagal edit: Lagu \"" << kodeLaguBaru << "\" sudah ada di playlist \"" << kodePlaylist << "\"." << endl;
        return;
    }

    R->lagu = C_baru;
    cout << "Berhasil mengganti lagu pada playlist " << kodePlaylist
         << ": [" << kodeLaguLama << "] -> [" << kodeLaguBaru << "] (" << C_baru->info.judul << ")." << endl;
}
