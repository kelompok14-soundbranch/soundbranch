#include <iostream>
#include <string>

#include "view-playback.hpp"

void viewMenuPutarMusik(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist) {
    std::string pilihan;

    while (true) {
        std::cout << "========== PUTAR MUSIK ==========" << std::endl;
        std::cout << "1. Putar berdasarkan playlist" << std::endl;
        std::cout << "2. Putar berdasarkan artis" << std::endl;
        std::cout << "3. Putar berdasarkan album" << std::endl;
        std::cout << "4. Putar berdasarkan genre" << std::endl;
        std::cout << "0. Kembali" << std::endl;
        std::cout << "Pilih menu > ";

        std::getline(std::cin, pilihan);

        std::cout << std::endl;

        if (pilihan == "0" || std::cin.eof()) {
            break;
        }

        if (pilihan == "1") {
            viewPutarPlaylist(listArtis, listAlbum, listGenre, listPlaylist);
        } else if (pilihan == "2") {
            viewPutarArtis(listArtis, listAlbum, listGenre, listPlaylist);
        } else if (pilihan == "3") {
            viewPutarAlbum(listArtis, listAlbum, listGenre, listPlaylist);
        } else if (pilihan == "4") {
            viewPutarGenre(listArtis, listAlbum, listGenre, listPlaylist);
        } else {
            std::cerr << "Pilihan tidak valid" << std::endl;
        }

        std::cout << std::endl;
    }
}

void viewPutarPlaylist(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist) {
    std::cout << "========== PUTAR BERDASARKAN PLAYLIST ==========" << std::endl;

    std::string judulPlaylistPutar;

    std::cout << "Judul playlist yang ingin diputar > ";
    std::getline(std::cin, judulPlaylistPutar);

    std::cout << std::endl;

    if (cariPlaylist(listPlaylist, judulPlaylistPutar) == nullptr) {
        std::cerr << "Playlist tidak ditemukan" << std::endl;
        return;
    }

    ListPlayback listPlayback = buatPlaybackPlaylist(listPlaylist, judulPlaylistPutar);

    if (kosongPlayback(listPlayback)) {
        std::cerr << "Playlist belum memiliki musik" << std::endl;
        return;
    }

    viewPutarPlayback(listPlayback, listArtis, listAlbum, listGenre, listPlaylist);
    hapusSemuaPlayback(listPlayback);
}

void viewPutarArtis(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist) {
    std::cout << "========== PUTAR BERDASARKAN ARTIS ==========" << std::endl;

    std::string idArtisPutar;

    std::cout << "ID artis yang ingin diputar > ";
    std::getline(std::cin, idArtisPutar);

    std::cout << std::endl;

    if (cariArtis(listArtis, idArtisPutar) == nullptr) {
        std::cerr << "Artis tidak ditemukan" << std::endl;
        return;
    }

    ListPlayback listPlayback = buatPlaybackArtis(listArtis, idArtisPutar);

    if (kosongPlayback(listPlayback)) {
        std::cerr << "Artis belum memiliki musik" << std::endl;
        return;
    }

    viewPutarPlayback(listPlayback, listArtis, listAlbum, listGenre, listPlaylist);
    hapusSemuaPlayback(listPlayback);
}

void viewPutarAlbum(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist) {
    std::cout << "========== PUTAR BERDASARKAN ALBUM ==========" << std::endl;

    std::string idAlbumPutar;

    std::cout << "ID album yang ingin diputar > ";
    std::getline(std::cin, idAlbumPutar);

    std::cout << std::endl;

    if (cariAlbum(listAlbum, idAlbumPutar) == nullptr) {
        std::cerr << "Album tidak ditemukan" << std::endl;
        return;
    }

    ListPlayback listPlayback = buatPlaybackAlbum(listAlbum, idAlbumPutar);

    if (kosongPlayback(listPlayback)) {
        std::cerr << "Album belum memiliki musik" << std::endl;
        return;
    }

    viewPutarPlayback(listPlayback, listArtis, listAlbum, listGenre, listPlaylist);
    hapusSemuaPlayback(listPlayback);
}

void viewPutarGenre(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist) {
    std::cout << "========== PUTAR BERDASARKAN GENRE ==========" << std::endl;

    std::string namaGenrePutar;

    std::cout << "Nama genre yang ingin diputar > ";
    std::getline(std::cin, namaGenrePutar);

    std::cout << std::endl;

    if (cariGenre(listGenre, namaGenrePutar) == nullptr) {
        std::cerr << "Genre tidak ditemukan" << std::endl;
        return;
    }

    ListPlayback listPlayback = buatPlaybackGenre(listGenre, namaGenrePutar);

    if (kosongPlayback(listPlayback)) {
        std::cerr << "Genre belum memiliki musik" << std::endl;
        return;
    }

    viewPutarPlayback(listPlayback, listArtis, listAlbum, listGenre, listPlaylist);
    hapusSemuaPlayback(listPlayback);
}

void viewPutarPlayback(const ListPlayback& listPlayback, const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist) {
    NodePlayback* sedangDiputar = listPlayback.first;
    std::string pilihan;

    viewTampilkanMusikDiputar(sedangDiputar->musik, listArtis, listAlbum, listGenre, listPlaylist);

    while (true) {
        std::cout << std::endl;
        std::cout << "1. Putar musik selanjutnya" << std::endl;
        std::cout << "2. Putar musik sebelumnya" << std::endl;
        std::cout << "0. Berhenti" << std::endl;
        std::cout << "Pilih menu > ";

        std::getline(std::cin, pilihan);

        std::cout << std::endl;

        if (pilihan == "0" || std::cin.eof()) {
            break;
        }

        if (pilihan == "1") {
            NodePlayback* selanjutnya = selanjutnyaPlayback(sedangDiputar);

            if (selanjutnya == nullptr) {
                std::cerr << "Tidak ada musik selanjutnya, ini adalah musik terakhir" << std::endl;
            } else {
                sedangDiputar = selanjutnya;
                viewTampilkanMusikDiputar(sedangDiputar->musik, listArtis, listAlbum, listGenre, listPlaylist);
            }
        } else if (pilihan == "2") {
            NodePlayback* sebelumnya = sebelumnyaPlayback(sedangDiputar);

            if (sebelumnya == nullptr) {
                std::cerr << "Tidak ada musik sebelumnya, ini adalah musik pertama" << std::endl;
            } else {
                sedangDiputar = sebelumnya;
                viewTampilkanMusikDiputar(sedangDiputar->musik, listArtis, listAlbum, listGenre, listPlaylist);
            }
        } else {
            std::cerr << "Pilihan tidak valid" << std::endl;
        }
    }
}

void viewTampilkanMusikDiputar(Musik* musik, const ListArtis&, const ListAlbum&, const ListGenre&, const ListPlaylist&) {
    std::cout << "Memutar musik:" << std::endl;
    tampilkanMusik(*musik);
}