#ifndef LIST_ARTIS_HPP
#define LIST_ARTIS_HPP

#include <string>

#include "../../entitas/artis/artis.hpp"
#include "../__common__/node-relasi-musik.hpp"
#include "../list-album/list-album.hpp"

struct NodeArtis {
    Artis artis;
    NodeRelasiMusik* firstMusik;

    NodeArtis* next;
};

struct ListArtis {
    NodeArtis* first;
};

// mengembalikan ListArtis kosong
ListArtis buatListArtis();

// mengembalikan total seluruh artis yang terdapat dalam listArtis
unsigned int hitungTotalArtis(const ListArtis& listArtis);

// mengembalikan true jika listArtis kosong, atau false jika listArtis memiliki minimal satu artis
bool kosongArtis(const ListArtis& listArtis);

// mengembalikan pointer ke artis dengan ID sesuai idArtisCari dalam listArtis, atau nullptr jika artis tidak ditemukan
Artis* cariArtis(const ListArtis& listArtis, const std::string& idArtisCari);

// I.S.: listArtis mungkin kosong atau sudah berisi sejumlah artis. artisBaru adalah artis yang valid
// F.S.: jika artis dengan ID yang sama sudah terdaftar, listArtis tidak berubah dan fungsi melempar pesan error. Jika belum terdaftar, data artisBaru ditambahkan pada bagian akhir listArtis
void tambahArtis(ListArtis& listArtis, const Artis& artisBaru);

// I.S.: listArtis dan listAlbum mungkin kosong atau sudah berisi sejumlah data. idArtisHapus mungkin valid atau tidak valid
// F.S.: jika artis tidak ditemukan, masih memiliki relasi musik, atau masih menjadi artis pada minimal satu album di listAlbum, listArtis tidak berubah dan fungsi melempar pesan error. Jika tidak, artis dihapus dari listArtis
void hapusArtis(ListArtis& listArtis, const ListAlbum& listAlbum, const std::string& idArtisHapus);

// I.S.: listArtis mungkin kosong atau sudah berisi sejumlah artis
// F.S.: jika listArtis kosong, ditampilkan pesan bahwa belum ada artis yang terdaftar. Jika tidak kosong, seluruh artis beserta daftar musik yang terhubung pada setiap artis ditampilkan. listArtis tidak mengalami perubahan
void tampilkanSemuaArtis(const ListArtis& listArtis);



// mengembalikan total seluruh relasi musik yang terdapat pada artis dengan ID sesuai idArtis, atau 0 jika artis tidak ditemukan atau tidak memiliki musik
unsigned int hitungTotalArtisMusik(const ListArtis& listArtis, const std::string& idArtis);

// mengembalikan true jika artis dengan ID sesuai idArtis tidak ditemukan atau artis tidak memiliki relasi musik, atau false jika artis memiliki minimal satu relasi musik
bool kosongArtisMusik(const ListArtis& listArtis, const std::string& idArtis);

// mengembalikan list artis yang memiliki relasi dengan data musik yang ditunjuk oleh pointer musik, atau list artis kosong jika pointer musik nullptr atau tidak ditemukan relasi yang sesuai
ListArtis cariSemuaArtisMusik(const ListArtis& listArtis, Musik* const musik);

// I.S.: listArtis mungkin kosong atau sudah memiliki artis dan relasi musik. idArtis mungkin valid atau tidak valid. Pointer musik mungkin nullptr atau menunjuk pada data musik yang valid
// F.S.: jika pointer musik nullptr, artis tidak ditemukan, atau musik sudah terdaftar pada artis tersebut, listArtis tidak berubah dan fungsi melempar pesan error. Jika tidak, relasi baru ditambahkan pada bagian akhir daftar relasi musik dari artis dengan ID sesuai idArtis
void tambahArtisMusik(ListArtis& listArtis, const std::string& idArtis, Musik* const musik);

// I.S.: listArtis mungkin kosong atau sudah memiliki artis dan relasi musik. idArtis mungkin valid atau tidak valid. Pointer musik mungkin nullptr atau menunjuk pada data musik yang valid
// F.S.: jika pointer musik nullptr, artis tidak ditemukan, atau musik tidak terdaftar pada artis tersebut, listArtis tidak berubah dan fungsi melempar pesan error. Jika relasi ditemukan, node relasi musik dihapus dan hubungan antar-node relasi tetap terjaga
void hapusArtisMusik(ListArtis& listArtis, const std::string& idArtis, Musik* const musik);

// I.S.: listArtis mungkin kosong atau sudah memiliki artis dan relasi musik. Pointer musik menunjuk ke musik yang valid
// F.S.: seluruh relasi musik yang ditunjuk pointer musik pada listArtis dihapus, sehingga musik tersebut tidak lagi memiliki artis mana pun dalam listArtis
void hapusSemuaArtisMusik(ListArtis& listArtis, Musik* const musik);

// I.S.: listArtis mungkin kosong atau sudah memiliki artis dan relasi musik. idArtis mungkin valid atau tidak valid
// F.S.: jika artis tidak ditemukan, ditampilkan pesan bahwa artis tidak ditemukan. Jika artis belum memiliki musik, ditampilkan pesan bahwa artis belum memiliki musik. Jika artis memiliki relasi musik, seluruh data musik yang terhubung dengan artis tersebut ditampilkan. listArtis tidak mengalami perubahan
void tampilkanSemuaArtisMusik(const ListArtis& listArtis, const std::string& idArtis);

#endif