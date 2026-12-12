#ifndef PLAYLIST_HPP
#define PLAYLIST_HPP

#include <string>

struct Playlist {
    std::string judul;
    std::string deskripsi;
    int frekuensiAkses;
};

// I.S.: terdefinisi playlist valid
// F.S.: ditampilkan seluruh data playlist. playlist tidak mengalami perubahan
void tampilkanPlaylist(const Playlist& playlist);

#endif