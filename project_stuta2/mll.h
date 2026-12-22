#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

// 1. STRUKTUR DATA
struct InfoPlaylist {
    string kodePlaylist;
    string namaPlaylist;
    string pembuat;
    int tahunDibuat;
};

struct InfoLagu {
    string kodeLagu;
    string judul;
    string artis;
    string genre;
    int durasiDetik;
};

typedef struct ElmPlaylist* adrPlaylist;
typedef struct ElmRelasi* adrRelasi;
typedef struct ElmLagu* adrLagu;

struct ElmPlaylist {
    InfoPlaylist info;
    adrRelasi relasi; // Pointer ke list relasi
    adrPlaylist next; // Pointer ke parent berikutnya
};

struct ElmRelasi {
    adrRelasi next;   // Pointer ke relasi berikutnya
    adrLagu lagu;     // Pointer ke elemen child (lagu)
};

struct ElmLagu {
    InfoLagu info;
    adrLagu next;     // Pointer ke child berikutnya
};

struct ListPlaylist {
    adrPlaylist first;
};

struct ListLagu {
    adrLagu first;
};

// 3. PRIMITIF LIST CHILD (Anggota 2: Poin b, e, h, k)
void createListLagu(ListLagu &LL);
adrLagu alokasiLagu(InfoLagu data);
adrLagu findLagu(ListLagu LL, string kodeLagu);
void insertLastLagu(ListLagu &LL, InfoLagu data);
void deleteLagu(ListPlaylist &LP, ListLagu &LL, string kodeLagu);
void showAllLagu(ListLagu LL);


// 4. QUERY & HITUNG RELASI (Anggota 2: Poin m, o, p, q)
void showAllPlaylistWithLagu(ListPlaylist LP);
void showPlaylistByLagu(ListPlaylist LP, ListLagu LL, string kodeLagu);
void countLaguPerPlaylist(ListPlaylist LP);
int countPlaylistByLagu(ListPlaylist LP, ListLagu LL, string kodeLagu);

// 5. BARU (Progress 3 - Anggota 2: Poin r, s)
int countChildTanpaRelasi(ListPlaylist LP, ListLagu LL);     // Poin r (5 poin)
void editRelasi(ListPlaylist &LP, ListLagu LL, string kodePlaylist, string kodeLaguLama, string kodeLaguBaru); // Poin s (5 poin)

#endif // MLL_H_INCLUDED
