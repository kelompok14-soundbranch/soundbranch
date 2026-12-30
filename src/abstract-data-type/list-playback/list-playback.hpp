#ifndef LIST_PLAYBACK_HPP
#define LIST_PLAYBACK_HPP

#include <string>

#include "../../entitas/musik/musik.hpp"
#include "../list-artis/list-artis.hpp"
#include "../list-album/list-album.hpp"
#include "../list-genre/list-genre.hpp"
#include "../list-playlist/list-playlist.hpp"

struct NodePlayback {
    Musik* musik;
    NodePlayback* prev;
    NodePlayback* next;
};

struct ListPlayback {
    NodePlayback* first;
    NodePlayback* last;
};

// mengembalikan ListPlayback kosong
ListPlayback buatListPlayback();

// mengembalikan true jika listPlayback kosong, atau false jika listPlayback memiliki minimal satu musik
bool kosongPlayback(const ListPlayback& listPlayback);

// I.S.: listPlayback mungkin kosong atau sudah berisi sejumlah musik. Pointer musik mungkin nullptr atau menunjuk ke musik yang valid
// F.S.: jika pointer musik adalah nullptr, listPlayback tidak berubah. Jika tidak, musik ditambahkan pada bagian akhir listPlayback dan hubungan prev dan next antar-node tetap terjaga
void tambahPlayback(ListPlayback& listPlayback, Musik* const musik);

// I.S.: listPlayback mungkin kosong atau sudah berisi sejumlah musik
// F.S.: seluruh node pada listPlayback dihapus dan listPlayback menjadi kosong. Data musik yang ditunjuk node tidak ikut dihapus
void hapusSemuaPlayback(ListPlayback& listPlayback);

// mengembalikan node setelah nodeSekarang, atau nullptr jika nodeSekarang adalah nullptr atau merupakan node terakhir
NodePlayback* selanjutnyaPlayback(const NodePlayback* nodeSekarang);

// mengembalikan node sebelum nodeSekarang, atau nullptr jika nodeSekarang adalah nullptr atau merupakan node pertama
NodePlayback* sebelumnyaPlayback(const NodePlayback* nodeSekarang);

// mengembalikan ListPlayback yang berisi seluruh musik milik playlist dengan judul sesuai judulPlaylist, sesuai urutan relasinya. Mengembalikan ListPlayback kosong jika playlist tidak ditemukan atau belum memiliki musik
ListPlayback buatPlaybackPlaylist(const ListPlaylist& listPlaylist, const std::string& judulPlaylist);

// mengembalikan ListPlayback yang berisi seluruh musik milik artis dengan ID sesuai idArtis, sesuai urutan relasinya. Mengembalikan ListPlayback kosong jika artis tidak ditemukan atau belum memiliki musik
ListPlayback buatPlaybackArtis(const ListArtis& listArtis, const std::string& idArtis);

// mengembalikan ListPlayback yang berisi seluruh musik milik album dengan ID sesuai idAlbum, sesuai urutan relasinya. Mengembalikan ListPlayback kosong jika album tidak ditemukan atau belum memiliki musik
ListPlayback buatPlaybackAlbum(const ListAlbum& listAlbum, const std::string& idAlbum);

// mengembalikan ListPlayback yang berisi seluruh musik milik genre dengan nama sesuai namaGenre, sesuai urutan relasinya. Mengembalikan ListPlayback kosong jika genre tidak ditemukan atau belum memiliki musik
ListPlayback buatPlaybackGenre(const ListGenre& listGenre, const std::string& namaGenre);

#endif