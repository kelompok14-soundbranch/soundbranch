#include <iostream>
#include "album.hpp"

void tampilkanAlbum(const Album& album) {
    std::cout << "\nID album          : " << album.id << std::endl;
    std::cout << "Nama album        : " << album.nama << std::endl;
    std::cout << "Deskripsi album   : " << album.deskripsi << std::endl;
    std::cout << "Tahun rilis album : " << album.tahunRilis << std::endl;
    std::cout << "Artis album       : " << album.artis->nama << std::endl;
}
