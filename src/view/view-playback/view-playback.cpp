#include <iostream>
#include <string>

#include "view-playback.hpp"

void viewMenuPutarMusik(const ListMusik& listMusik, const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory) {
    std::string pilihan;

    while (true) {
        std::cout << "\n======= PUTAR MUSIK ========" << std::endl;
        std::cout << "\n1. Putar berdasarkan playlist" << std::endl;
        std::cout << "2. Putar berdasarkan artis" << std::endl;
        std::cout << "3. Putar berdasarkan album" << std::endl;
        std::cout << "4. Putar berdasarkan genre" << std::endl;
        std::cout << "5. Lihat riwayat pemutaran" << std::endl;
        std::cout << "0. Kembali" << std::endl;
        std::cout << "\n? Pilih menu\n> ";

        std::getline(std::cin, pilihan);

        std::cout << std::endl;

        if (pilihan == "0" || std::cin.eof()) {
            break;
        }

        if (pilihan == "1") {
            viewPutarPlaylist(listArtis, listAlbum, listGenre, listPlaylist, stackHistory);
        } else if (pilihan == "2") {
            viewPutarArtis(listArtis, listAlbum, listGenre, listPlaylist, stackHistory);
        } else if (pilihan == "3") {
            viewPutarAlbum(listArtis, listAlbum, listGenre, listPlaylist, stackHistory);
        } else if (pilihan == "4") {
            viewPutarGenre(listArtis, listAlbum, listGenre, listPlaylist, stackHistory);
        } else if (pilihan == "5") {
            viewLihatRiwayat(listMusik, stackHistory);
        } else {
            std::cerr << "\nERROR: Pilihan tidak valid." << std::endl;
        }

        std::cout << std::endl;
    }
}

void viewPutarPlaylist(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory) {
    std::cout << "\n====== PUTAR PLAYLIST ======" << std::endl;

    std::string judulPlaylistPutar;

    std::cout << "\n? Judul playlist yang ingin diputar\n> ";
    std::getline(std::cin, judulPlaylistPutar);

    std::cout << std::endl;

    if (cariPlaylist(listPlaylist, judulPlaylistPutar) == nullptr) {
        std::cerr << "\nERROR: Playlist tidak ditemukan." << std::endl;
        return;
    }

    ListPlayback listPlayback = buatPlaybackPlaylist(listPlaylist, judulPlaylistPutar);

    if (kosongPlayback(listPlayback)) {
        std::cout << "\nINFO: Playlist belum memiliki musik." << std::endl;
        return;
    }

    viewPutarPlayback(listPlayback, listArtis, listAlbum, listGenre, listPlaylist, stackHistory);
    hapusSemuaPlayback(listPlayback);
}

void viewPutarArtis(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory) {
    std::cout << "\n======= PUTAR ARTIS ========" << std::endl;

    std::string idArtisPutar;

    std::cout << "\n? ID artis yang ingin diputar\n> ";
    std::getline(std::cin, idArtisPutar);

    std::cout << std::endl;

    if (cariArtis(listArtis, idArtisPutar) == nullptr) {
        std::cerr << "\nERROR: Artis tidak ditemukan." << std::endl;
        return;
    }

    ListPlayback listPlayback = buatPlaybackArtis(listArtis, idArtisPutar);

    if (kosongPlayback(listPlayback)) {
        std::cout << "\nINFO: Artis belum memiliki musik." << std::endl;
        return;
    }

    viewPutarPlayback(listPlayback, listArtis, listAlbum, listGenre, listPlaylist, stackHistory);
    hapusSemuaPlayback(listPlayback);
}

void viewPutarAlbum(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory) {
    std::cout << "\n======= PUTAR ALBUM ========" << std::endl;

    std::string idAlbumPutar;

    std::cout << "\n? ID album yang ingin diputar\n> ";
    std::getline(std::cin, idAlbumPutar);

    std::cout << std::endl;

    if (cariAlbum(listAlbum, idAlbumPutar) == nullptr) {
        std::cerr << "\nERROR: Album tidak ditemukan." << std::endl;
        return;
    }

    ListPlayback listPlayback = buatPlaybackAlbum(listAlbum, idAlbumPutar);

    if (kosongPlayback(listPlayback)) {
        std::cout << "\nINFO: Album belum memiliki musik." << std::endl;
        return;
    }

    viewPutarPlayback(listPlayback, listArtis, listAlbum, listGenre, listPlaylist, stackHistory);
    hapusSemuaPlayback(listPlayback);
}

void viewPutarGenre(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory) {
    std::cout << "\n======= PUTAR GENRE ========" << std::endl;

    std::string namaGenrePutar;

    std::cout << "\n? Nama genre yang ingin diputar\n> ";
    std::getline(std::cin, namaGenrePutar);

    std::cout << std::endl;

    if (cariGenre(listGenre, namaGenrePutar) == nullptr) {
        std::cerr << "\nERROR: Genre tidak ditemukan." << std::endl;
        return;
    }

    ListPlayback listPlayback = buatPlaybackGenre(listGenre, namaGenrePutar);

    if (kosongPlayback(listPlayback)) {
        std::cout << "\nINFO: Genre belum memiliki musik." << std::endl;
        return;
    }

    viewPutarPlayback(listPlayback, listArtis, listAlbum, listGenre, listPlaylist, stackHistory);
    hapusSemuaPlayback(listPlayback);
}

void viewPutarPlayback(const ListPlayback& listPlayback, const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory) {
    NodePlayback* sedangDiputar = listPlayback.first;
    std::string pilihan;

    viewTampilkanMusikDiputar(sedangDiputar->musik, listArtis, listAlbum, listGenre, listPlaylist);
    pushHistory(stackHistory, sedangDiputar->musik->id);

    while (true) {
        std::cout << "\n1. Putar musik selanjutnya" << std::endl;
        std::cout << "2. Putar musik sebelumnya" << std::endl;
        std::cout << "0. Berhenti" << std::endl;
        std::cout << "\n? Pilih menu\n> ";

        std::getline(std::cin, pilihan);

        std::cout << std::endl;

        if (pilihan == "0" || std::cin.eof()) {
            break;
        }

        if (pilihan == "1") {
            NodePlayback* selanjutnya = selanjutnyaPlayback(sedangDiputar);

            if (selanjutnya == nullptr) {
                std::cout << "\nINFO: Ini adalah musik terakhir, tidak ada musik selanjutnya." << std::endl;
            } else {
                sedangDiputar = selanjutnya;
                viewTampilkanMusikDiputar(sedangDiputar->musik, listArtis, listAlbum, listGenre, listPlaylist);
                pushHistory(stackHistory, sedangDiputar->musik->id);
            }
        } else if (pilihan == "2") {
            NodePlayback* sebelumnya = sebelumnyaPlayback(sedangDiputar);

            if (sebelumnya == nullptr) {
                std::cout << "\nINFO: Ini adalah musik pertama, tidak ada musik sebelumnya." << std::endl;
            } else {
                sedangDiputar = sebelumnya;
                viewTampilkanMusikDiputar(sedangDiputar->musik, listArtis, listAlbum, listGenre, listPlaylist);
                pushHistory(stackHistory, sedangDiputar->musik->id);
            }
        } else {
            std::cerr << "\nERROR: Pilihan tidak valid." << std::endl;
        }
    }
}

void viewTampilkanMusikDiputar(Musik* musik, const ListArtis&, const ListAlbum&, const ListGenre&, const ListPlaylist&) {
    std::cout << "\n====== SEDANG DIPUTAR ======" << std::endl;

    tampilkanMusik(*musik);
}

void viewLihatRiwayat(const ListMusik& listMusik, StackHistory& stackHistory) {
    std::cout << "\n==== RIWAYAT PEMUTARAN =====" << std::endl;

    if (kosongHistory(stackHistory)) {
        std::cout << "\nINFO: Riwayat pemutaran masih kosong." << std::endl;
        return;
    }

    std::cout << "\nINFO: Riwayat yang sudah dilihat akan dihapus dari riwayat." << std::endl;

    unsigned int nomor = 1;
    std::string pilihan;

    while (true) {
        std::string idMusik = popHistory(stackHistory);
        Musik* musik = cariMusik(listMusik, idMusik);

        std::cout << "\n----------------------------" << std::endl;
        std::cout << "Riwayat " << nomor << std::endl;

        if (musik == nullptr) {
            std::cout << "\nID musik          : " << idMusik << std::endl;
            std::cout << "INFO: Musik ini sudah dihapus dari koleksi." << std::endl;
        } else {
            tampilkanMusik(*musik);
        }

        std::cout << "----------------------------" << std::endl;

        nomor++;

        if (kosongHistory(stackHistory)) {
            std::cout << "\nINFO: Tidak ada riwayat sebelumnya lagi." << std::endl;
            break;
        }

        bool lanjut = false;

        while (true) {
            std::cout << "\n1. Lihat riwayat sebelumnya" << std::endl;
            std::cout << "0. Kembali" << std::endl;
            std::cout << "\n? Pilih menu\n> ";

            std::getline(std::cin, pilihan);

            std::cout << std::endl;

            if (pilihan == "0" || std::cin.eof()) {
                break;
            }

            if (pilihan == "1") {
                lanjut = true;
                break;
            }

            std::cerr << "\nERROR: Pilihan tidak valid." << std::endl;
        }

        if (!lanjut) {
            break;
        }
    }
}