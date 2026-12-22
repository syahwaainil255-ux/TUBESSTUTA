#include "mll.h"

// ================= LIST PARENT (ANGGOTA 1) =================
void createListPlaylist(ListPlaylist &LP) {
    LP.first = NULL;
}

adrPlaylist alokasiPlaylist(InfoPlaylist data) {
    adrPlaylist P = new ElmPlaylist;
    P->info = data;
    P->relasi = NULL;
    P->next = NULL;
    return P;
}

// [POIN g] Mencari playlist berdasarkan kodePlaylist
adrPlaylist findPlaylist(ListPlaylist LP, string kodePlaylist) {
    adrPlaylist P = LP.first;
    while (P != NULL) {
        if (P->info.kodePlaylist == kodePlaylist) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// [POIN a] Menambahkan playlist baru ke akhir ListPlaylist
void insertLastPlaylist(ListPlaylist &LP, InfoPlaylist data) {
    if (findPlaylist(LP, data.kodePlaylist) != NULL) {
        cout << "Gagal: Kode playlist " << data.kodePlaylist << " sudah digunakan!" << endl;
        return;
    }
    adrPlaylist P = alokasiPlaylist(data);
    if (LP.first == NULL) {
        LP.first = P;
    } else {
        adrPlaylist Q = LP.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    cout << "Berhasil menambahkan playlist: " << data.namaPlaylist
         << " (" << data.kodePlaylist << ")" << endl;
}

// [POIN d] Menghapus playlist beserta seluruh relasinya tanpa menghapus lagu
void deletePlaylist(ListPlaylist &LP, string kodePlaylist) {
    if (LP.first == NULL) {
        cout << "List Playlist kosong. Tidak ada playlist yang sesuai." << endl;
        return;
    }
    adrPlaylist P = LP.first;
    adrPlaylist prev = NULL;
    while (P != NULL && P->info.kodePlaylist != kodePlaylist) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) {
        cout << "Tidak ada playlist yang sesuai dengan kode \"" << kodePlaylist << "\"." << endl;
        return;
    }

    // Hapus seluruh elemen relasi milik playlist tersebut
    adrRelasi R = P->relasi;
    while (R != NULL) {
        adrRelasi tempR = R;
        R = R->next;
        delete tempR;
    }
    P->relasi = NULL;

    if (prev == NULL) {
        LP.first = P->next;
    } else {
        prev->next = P->next;
    }
    delete P;
    cout << "Playlist \"" << kodePlaylist << "\" berhasil dihapus." << endl;
}

// [POIN j] Menampilkan seluruh data playlist
void showAllPlaylist(ListPlaylist LP) {
    if (LP.first == NULL) {
        cout << "List Playlist masih kosong." << endl;
        return;
    }
    cout << "\n=== DAFTAR PLAYLIST ===" << endl;
    adrPlaylist P = LP.first;
    while (P != NULL) {
        cout << "Kode    : " << P->info.kodePlaylist << endl;
        cout << "Nama    : " << P->info.namaPlaylist << endl;
        cout << "Pembuat : " << P->info.pembuat << endl;
        cout << "Tahun   : " << P->info.tahunDibuat << endl;
        cout << "------------------------" << endl;
        P = P->next;
    }
}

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

// ================= RELASI MLL (ANGGOTA 1) =================
adrRelasi alokasiRelasi(adrLagu C) {
    adrRelasi R = new ElmRelasi;
    R->lagu = C;
    R->next = NULL;
    return R;
}

// [POIN i] Mencari relasi lagu tertentu pada list relasi milik playlist P
adrRelasi findRelasi(adrPlaylist P, string kodeLagu) {
    if (P == NULL) return NULL;
    adrRelasi R = P->relasi;
    while (R != NULL) {
        if (R->lagu != NULL && R->lagu->info.kodeLagu == kodeLagu) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

// [POIN c] Menghubungkan playlist dan lagu berdasarkan kode
void insertLastRelasi(ListPlaylist &LP, ListLagu LL, string kodePlaylist, string kodeLagu) {
    adrPlaylist P = findPlaylist(LP, kodePlaylist);
    adrLagu C = findLagu(LL, kodeLagu);

    if (P == NULL && C == NULL) {
        cout << "Gagal: Tidak ada playlist (\"" << kodePlaylist
             << "\") dan tidak ada lagu (\"" << kodeLagu << "\") yang sesuai." << endl;
        return;
    }
    if (P == NULL) {
        cout << "Gagal: Tidak ada playlist yang sesuai dengan kode \"" << kodePlaylist << "\"." << endl;
        return;
    }
    if (C == NULL) {
        cout << "Gagal: Tidak ada lagu yang sesuai dengan kode \"" << kodeLagu << "\"." << endl;
        return;
    }
    if (findRelasi(P, kodeLagu) != NULL) {
        cout << "Gagal: Lagu \"" << kodeLagu << "\" sudah ada di playlist \"" << kodePlaylist << "\"." << endl;
        return;
    }

    adrRelasi R = alokasiRelasi(C);
    if (P->relasi == NULL) {
        P->relasi = R;
    } else {
        adrRelasi Q = P->relasi;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
    cout << "Relasi " << kodePlaylist << " -> " << kodeLagu << " berhasil ditambahkan." << endl;
}

// [POIN f] Menghapus relasi antara playlist dan lagu tertentu saja
void deleteRelasi(ListPlaylist &LP, string kodePlaylist, string kodeLagu) {
    adrPlaylist P = findPlaylist(LP, kodePlaylist);
    if (P == NULL) {
        cout << "Gagal: Tidak ada playlist yang sesuai dengan kode \"" << kodePlaylist << "\"." << endl;
        return;
    }
    adrRelasi R = P->relasi;
    adrRelasi prevR = NULL;
    while (R != NULL && R->lagu->info.kodeLagu != kodeLagu) {
        prevR = R;
        R = R->next;
    }
    if (R == NULL) {
        cout << "Gagal: Tidak ada lagu yang sesuai (\"" << kodeLagu
             << "\") di dalam playlist \"" << kodePlaylist << "\"." << endl;
        return;
    }
    if (prevR == NULL) {
        P->relasi = R->next;
    } else {
        prevR->next = R->next;
    }
    delete R;
    cout << "Relasi " << kodePlaylist << " -> " << kodeLagu << " berhasil dihapus." << endl;
}

// [POIN l] Show data child dari parent tertentu
void showLaguByPlaylist(ListPlaylist LP, string kodePlaylist) {
    adrPlaylist P = findPlaylist(LP, kodePlaylist);
    if (P == NULL) {
        cout << "Tidak ada playlist yang sesuai dengan kode \"" << kodePlaylist << "\"." << endl;
        return;
    }
    cout << "\n=== LAGU DI PLAYLIST: " << P->info.namaPlaylist
         << " (" << kodePlaylist << ") ===" << endl;
    adrRelasi R = P->relasi;
    if (R == NULL) {
        cout << " (Belum ada lagu di playlist ini)" << endl;
        return;
    }
    while (R != NULL) {
        cout << " [" << R->lagu->info.kodeLagu << "] "
             << R->lagu->info.judul << " - " << R->lagu->info.artis
             << " (" << R->lagu->info.durasiDetik << " dtk)" << endl;
        R = R->next;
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

// ================= PROGRESS 3 (POIN n, r, s) =================

// [POIN n] Show data child beserta parent-nya
void showAllLaguWithPlaylist(ListPlaylist LP, ListLagu LL) {
    if (LL.first == NULL) {
        cout << "List Lagu masih kosong." << endl;
        return;
    }
    cout << "\n=== DAFTAR LAGU BESERTA PLAYLIST YANG MEMUATNYA ===" << endl;
    adrLagu C = LL.first;
    while (C != NULL) {
        cout << "[" << C->info.kodeLagu << "] " << C->info.judul
             << " - " << C->info.artis << " (" << C->info.genre << ", "
             << C->info.durasiDetik << " dtk)" << endl;

        adrPlaylist P = LP.first;
        bool ada = false;
        cout << "  Dimuat di playlist: ";
        while (P != NULL) {
            if (findRelasi(P, C->info.kodeLagu) != NULL) {
                if (ada) cout << ", ";
                cout << P->info.namaPlaylist << " (" << P->info.kodePlaylist << ")";
                ada = true;
            }
            P = P->next;
        }
        if (!ada) {
            cout << "(Belum masuk ke playlist mana pun)";
        }
        cout << "\n--------------------------------------------------" << endl;
        C = C->next;
    }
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
