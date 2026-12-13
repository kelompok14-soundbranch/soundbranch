#include <iostream>
#include "playlist.hpp"

void tampilkanPlaylist(const Playlist& playlist) {
    std::cout << "\nJudul playlist           : " << playlist.judul << std::endl;
    std::cout << "Deskripsi playlist       : " << playlist.deskripsi << std::endl;
    std::cout << "Frekuensi akses playlist : " << playlist.frekuensiAkses << std::endl;
}
