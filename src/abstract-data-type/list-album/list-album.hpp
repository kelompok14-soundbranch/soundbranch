#ifndef LIST_ALBUM_HPP
#define LIST_ALBUM_HPP

#include <string>

#include "../../entitas/album/album.hpp"
#include "../__common__/node-relasi-musik.hpp"

struct NodeAlbum {
    Album album;
    NodeRelasiMusik* firstMusik;

    NodeAlbum* next;
};

struct ListAlbum {
    NodeAlbum* first;
};

// mengembalikan ListAlbum kosong
ListAlbum buatListAlbum();

// mengembalikan total seluruh album yang terdapat dalam listAlbum
unsigned int hitungTotalAlbum(const ListAlbum& listAlbum);

// mengembalikan true jika listAlbum kosong, atau false jika listAlbum memiliki minimal satu album
bool kosongAlbum(const ListAlbum& listAlbum);

// mengembalikan pointer ke album dengan ID sesuai idAlbumCari dalam listAlbum, atau nullptr jika album tidak ditemukan
Album* cariAlbum(const ListAlbum& listAlbum, const std::string& idAlbumCari);

// I.S.: listAlbum mungkin kosong atau sudah berisi sejumlah album. albumBaru adalah album yang valid
// F.S.: jika album dengan ID yang sama sudah terdaftar, listAlbum tidak berubah dan fungsi melempar pesan error. Jika belum terdaftar, data albumBaru ditambahkan pada bagian akhir listAlbum
void tambahAlbum(ListAlbum& listAlbum, const Album& albumBaru);

// I.S.: listAlbum mungkin kosong atau sudah berisi sejumlah album. idAlbumHapus mungkin valid atau tidak valid
// F.S.: jika album tidak ditemukan atau masih memiliki relasi musik, listAlbum tidak berubah dan fungsi melempar pesan error. Jika album ditemukan dan tidak memiliki relasi musik, album dihapus dari listAlbum
void hapusAlbum(ListAlbum& listAlbum, const std::string& idAlbumHapus);

// I.S.: listAlbum mungkin kosong atau sudah berisi sejumlah album
// F.S.: jika listAlbum kosong, ditampilkan pesan bahwa belum ada album yang terdaftar. Jika tidak kosong, seluruh data album beserta artis dan daftar musik yang terhubung pada setiap album ditampilkan. listAlbum tidak mengalami perubahan
void tampilkanSemuaAlbum(const ListAlbum& listAlbum);



// mengembalikan total seluruh relasi musik yang terdapat pada album dengan ID sesuai idAlbum, atau 0 jika album tidak ditemukan atau tidak memiliki musik
unsigned int hitungTotalAlbumMusik(const ListAlbum& listAlbum, const std::string& idAlbum);

// mengembalikan true jika album dengan ID sesuai idAlbum tidak ditemukan atau album tidak memiliki relasi musik, atau false jika album memiliki minimal satu relasi musik
bool kosongAlbumMusik(const ListAlbum& listAlbum, const std::string& idAlbum);

// mengembalikan list album yang memiliki relasi dengan data musik yang ditunjuk oleh pointer musik, atau list album kosong jika pointer musik nullptr atau tidak ditemukan relasi yang sesuai
ListAlbum cariSemuaAlbumMusik(const ListAlbum& listAlbum, Musik* const musik);

// I.S.: listAlbum mungkin kosong atau sudah memiliki album dan relasi musik. idAlbum mungkin valid atau tidak valid. Pointer musik mungkin nullptr atau menunjuk pada data musik yang valid
// F.S.: jika pointer musik nullptr, album tidak ditemukan, atau musik sudah terdaftar pada album tersebut, listAlbum tidak berubah dan fungsi melempar pesan error. Jika tidak, relasi baru ditambahkan pada bagian akhir daftar relasi musik dari album dengan ID sesuai idAlbum
void tambahAlbumMusik(ListAlbum& listAlbum, const std::string& idAlbum, Musik* const musik);

// I.S.: listAlbum mungkin kosong atau sudah memiliki album dan relasi musik. idAlbum mungkin valid atau tidak valid. Pointer musik mungkin nullptr atau menunjuk pada data musik yang valid
// F.S.: jika pointer musik nullptr, album tidak ditemukan, atau musik tidak terdaftar pada album tersebut, listAlbum tidak berubah dan fungsi melempar pesan error. Jika relasi ditemukan, node relasi musik dihapus dan hubungan antar-node relasi tetap terjaga
void hapusAlbumMusik(ListAlbum& listAlbum, const std::string& idAlbum, Musik* const musik);

// I.S.: listAlbum mungkin kosong atau sudah memiliki album dan relasi musik. Pointer musik menunjuk ke musik yang valid
// F.S.: seluruh relasi musik yang ditunjuk pointer musik pada listAlbum dihapus, sehingga musik tersebut tidak lagi memiliki album mana pun dalam listAlbum
void hapusSemuaAlbumMusik(ListAlbum& listAlbum, Musik* const musik);

// I.S.: listAlbum mungkin kosong atau sudah memiliki album dan relasi musik. idAlbum mungkin valid atau tidak valid
// F.S.: jika album tidak ditemukan, ditampilkan pesan bahwa album tidak ditemukan. Jika album belum memiliki musik, ditampilkan pesan bahwa album belum memiliki musik. Jika album memiliki relasi musik, seluruh data musik yang terhubung dengan album tersebut ditampilkan. listAlbum tidak mengalami perubahan
void tampilkanSemuaAlbumMusik(const ListAlbum& listAlbum, const std::string& idAlbum);

#endif