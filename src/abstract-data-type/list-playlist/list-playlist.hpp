#ifndef LIST_PLAYLIST_HPP
#define LIST_PLAYLIST_HPP

#include <string>
#include "../../entitas/playlist/playlist.hpp"
#include "../__common__/node-relasi-musik.hpp"

struct NodePlaylist {
    Playlist playlist;
    NodeRelasiMusik* firstMusik;
    NodePlaylist* next;
};

struct ListPlaylist {
    NodePlaylist* first;
};

// mengembalikan ListPlaylist kosong
ListPlaylist buatListPlaylist();

// mengembalikan total seluruh playlist yang terdapat dalam listPlaylist
unsigned int hitungTotalPlaylist(const ListPlaylist& listPlaylist);

// mengembalikan true jika listPlaylist kosong, atau false jika listPlaylist memiliki minimal satu playlist
bool kosongPlaylist(const ListPlaylist& listPlaylist);

// mengembalikan pointer ke playlist dengan judul sesuai judulPlaylistCari dalam listPlaylist, atau nullptr jika playlist tidak ditemukan
Playlist* cariPlaylist(const ListPlaylist& listPlaylist, const std::string& judulPlaylistCari);

// I.S.: listPlaylist mungkin kosong atau sudah berisi sejumlah playlist. playlistBaru adalah playlist yang valid
// F.S.: jika playlist dengan judul yang sama sudah terdaftar, listPlaylist tidak berubah dan fungsi melempar pesan error. Jika belum terdaftar, data playlistBaru ditambahkan pada bagian akhir listPlaylist
void tambahPlaylist(ListPlaylist& listPlaylist, const Playlist& playlistBaru);

// I.S.: listPlaylist mungkin kosong atau sudah berisi sejumlah playlist. judulPlaylistHapus mungkin valid atau tidak valid
// F.S.: jika playlist tidak ditemukan atau masih memiliki relasi musik, listPlaylist tidak berubah dan fungsi melempar pesan error. Jika playlist ditemukan dan tidak memiliki relasi musik, playlist dihapus dari listPlaylist
void hapusPlaylist(ListPlaylist& listPlaylist, const std::string& judulPlaylistHapus);

// I.S.: listPlaylist mungkin kosong atau sudah berisi sejumlah playlist
// F.S.: jika listPlaylist kosong, ditampilkan pesan bahwa belum ada playlist yang terdaftar. Jika tidak kosong, seluruh playlist beserta daftar musik yang terhubung pada setiap playlist ditampilkan. listPlaylist tidak mengalami perubahan
void tampilkanSemuaPlaylist(const ListPlaylist& listPlaylist);



// mengembalikan total seluruh relasi musik yang terdapat pada playlist dengan judul sesuai judulPlaylist, atau 0 jika playlist tidak ditemukan atau tidak memiliki musik
unsigned int hitungTotalPlaylistMusik(const ListPlaylist& listPlaylist, const std::string& judulPlaylist);

// mengembalikan true jika playlist dengan judul sesuai judulPlaylist tidak ditemukan atau playlist tidak memiliki relasi musik, atau false jika playlist memiliki minimal satu relasi musik
bool kosongPlaylistMusik(const ListPlaylist& listPlaylist, const std::string& judulPlaylist);

// mengembalikan list playlist yang memiliki relasi dengan data musik yang ditunjuk oleh pointer musik, atau list playlist kosong jika pointer musik nullptr atau tidak ditemukan relasi yang sesuai
ListPlaylist cariSemuaPlaylistMusik(const ListPlaylist& listPlaylist, Musik* const musik);

// I.S.: listPlaylist mungkin kosong atau sudah memiliki playlist dan relasi musik. judulPlaylist mungkin valid atau tidak valid. Pointer musik mungkin nullptr atau menunjuk pada data musik yang valid
// F.S.: jika pointer musik nullptr, playlist tidak ditemukan, atau musik sudah terdaftar pada playlist tersebut, listPlaylist tidak berubah dan fungsi melempar pesan error. Jika tidak, relasi baru ditambahkan pada bagian akhir daftar relasi musik dari playlist dengan judul sesuai judulPlaylist
void tambahPlaylistMusik(ListPlaylist& listPlaylist, const std::string& judulPlaylist, Musik* const musik);

// I.S.: listPlaylist mungkin kosong atau sudah memiliki playlist dan relasi musik. judulPlaylist mungkin valid atau tidak valid. Pointer musik mungkin nullptr atau menunjuk pada data musik yang valid
// F.S.: jika pointer musik nullptr, playlist tidak ditemukan, atau musik tidak terdaftar pada playlist tersebut, listPlaylist tidak berubah dan fungsi melempar pesan error. Jika relasi ditemukan, node relasi musik dihapus dan hubungan antar-node relasi tetap terjaga
void hapusPlaylistMusik(ListPlaylist& listPlaylist, const std::string& judulPlaylist, Musik* const musik);

// I.S.: listPlaylist mungkin kosong atau sudah memiliki playlist dan relasi musik. Pointer musik menunjuk ke musik yang valid
// F.S.: seluruh relasi musik yang ditunjuk pointer musik pada listPlaylist dihapus, sehingga musik tersebut tidak lagi memiliki playlist mana pun dalam listPlaylist
void hapusSemuaPlaylistMusik(ListPlaylist& listPlaylist, Musik* const musik);

// I.S.: listPlaylist mungkin kosong atau sudah memiliki playlist dan relasi musik. judulPlaylist mungkin valid atau tidak valid
// F.S.: jika playlist tidak ditemukan, ditampilkan pesan bahwa playlist tidak ditemukan. Jika playlist belum memiliki musik, ditampilkan pesan bahwa playlist belum memiliki musik. Jika playlist memiliki relasi musik, seluruh data musik yang terhubung dengan playlist tersebut ditampilkan. listPlaylist tidak mengalami perubahan
void tampilkanSemuaPlaylistMusik(const ListPlaylist& listPlaylist, const std::string& judulPlaylist);

#endif