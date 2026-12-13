#include <iostream>
#include <string>

#include "view-playlist.hpp"

void viewMenuKelolaPlaylist(ListPlaylist& listPlaylist, const ListMusik& listMusik) {
    std::string pilihan;

    while (true) {
        std::cout << "\n===== KELOLA PLAYLIST ======" << std::endl;
        std::cout << "\n1. Tambah playlist" << std::endl;
        std::cout << "2. Tampilkan semua playlist" << std::endl;
        std::cout << "3. Cari playlist" << std::endl;
        std::cout << "4. Update playlist" << std::endl;
        std::cout << "5. Hapus playlist" << std::endl;
        std::cout << "6. Tambah relasi playlist musik" << std::endl;
        std::cout << "7. Hapus relasi playlist musik" << std::endl;
        std::cout << "0. Kembali" << std::endl;
        std::cout << "\n? Pilih menu\n> ";

        std::getline(std::cin, pilihan);

        std::cout << std::endl;

        if (pilihan == "0" || std::cin.eof()) {
            break;
        }

        if (pilihan == "1") {
            viewTambahPlaylist(listPlaylist);
        } else if (pilihan == "2") {
            viewTampilkanSemuaPlaylist(listPlaylist);
        } else if (pilihan == "3") {
            viewCariPlaylist(listPlaylist);
        } else if (pilihan == "4") {
            viewUpdatePlaylist(listPlaylist);
        } else if (pilihan == "5") {
            viewHapusPlaylist(listPlaylist);
        } else if (pilihan == "6") {
            viewTambahRelasiPlaylistMusik(listPlaylist, listMusik);
        } else if (pilihan == "7") {
            viewHapusRelasiPlaylistMusik(listPlaylist, listMusik);
        } else {
            std::cerr << "\nERROR: Pilihan tidak valid." << std::endl;
        }

        std::cout << std::endl;
    }
}

void viewTambahPlaylist(ListPlaylist& listPlaylist) {
    std::cout << "\n===== TAMBAH PLAYLIST ======" << std::endl;

    Playlist playlistBaru;

    std::cout << "\n? Judul playlist\n> ";
    std::getline(std::cin, playlistBaru.judul);

    if (playlistBaru.judul.empty()) {
        std::cerr << "\n\nERROR: Judul playlist tidak boleh kosong." << std::endl;
        return;
    }

    std::cout << "\n? Deskripsi playlist\n> ";
    std::getline(std::cin, playlistBaru.deskripsi);

    playlistBaru.frekuensiAkses = 0;

    try {
        tambahPlaylist(listPlaylist, playlistBaru);
        std::cout << "\n\nINFO: Playlist berhasil ditambahkan." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}

void viewTampilkanSemuaPlaylist(const ListPlaylist& listPlaylist) {
    std::cout << "\n= TAMPILKAN SEMUA PLAYLIST =" << std::endl;

    tampilkanSemuaPlaylist(listPlaylist);
}

void viewCariPlaylist(const ListPlaylist& listPlaylist) {
    std::cout << "\n====== CARI PLAYLIST =======" << std::endl;

    std::string judulPlaylistCari;

    std::cout << "\n? Judul playlist yang ingin dicari\n> ";
    std::getline(std::cin, judulPlaylistCari);

    std::cout << std::endl;

    Playlist* playlistDitemukan = cariPlaylist(listPlaylist, judulPlaylistCari);

    if (playlistDitemukan == nullptr) {
        std::cerr << "\nERROR: Playlist tidak ditemukan." << std::endl;
    } else {
        std::cout << "\nINFO: Playlist berhasil ditemukan." << std::endl;
        tampilkanPlaylist(*playlistDitemukan);
    }
}

void viewUpdatePlaylist(ListPlaylist& listPlaylist) {
    std::cout << "\n===== UPDATE PLAYLIST ======" << std::endl;

    std::string judulPlaylistUpdate;

    std::cout << "\n? Judul playlist yang ingin diupdate\n> ";
    std::getline(std::cin, judulPlaylistUpdate);

    std::cout << std::endl;

    Playlist* playlistDitemukan = cariPlaylist(listPlaylist, judulPlaylistUpdate);

    if (playlistDitemukan == nullptr) {
        std::cerr << "\nERROR: Playlist tidak ditemukan." << std::endl;
        return;
    }

    std::cout << "\nINFO: Playlist ditemukan." << std::endl;
    tampilkanPlaylist(*playlistDitemukan);

    Playlist playlistBaru = *playlistDitemukan;

    std::cout << "\n? Judul playlist baru\n> ";
    std::getline(std::cin, playlistBaru.judul);

    if (playlistBaru.judul.empty()) {
        std::cerr << "\n\nERROR: Judul playlist tidak boleh kosong." << std::endl;
        return;
    }

    Playlist* playlistLain = cariPlaylist(listPlaylist, playlistBaru.judul);

    if (playlistLain != nullptr && playlistLain != playlistDitemukan) {
        std::cerr << "\n\nERROR: Playlist dengan judul tersebut sudah ada." << std::endl;
        return;
    }

    std::cout << "\n? Deskripsi playlist baru\n> ";
    std::getline(std::cin, playlistBaru.deskripsi);

    *playlistDitemukan = playlistBaru;

    std::cout << "\n\nINFO: Playlist berhasil diupdate." << std::endl;
}

void viewHapusPlaylist(ListPlaylist& listPlaylist) {
    std::cout << "\n====== HAPUS PLAYLIST ======" << std::endl;

    std::string judulPlaylistHapus;

    std::cout << "\n? Judul playlist yang ingin dihapus\n> ";
    std::getline(std::cin, judulPlaylistHapus);

    std::cout << std::endl;

    try {
        hapusPlaylist(listPlaylist, judulPlaylistHapus);
        std::cout << "\nINFO: Playlist berhasil dihapus." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\nERROR: " << pesanError << std::endl;
    }
}

void viewTambahRelasiPlaylistMusik(ListPlaylist& listPlaylist, const ListMusik& listMusik) {
    std::cout << "\n== TAMBAH RELASI PLAYLIST ==" << std::endl;

    std::string judulPlaylistTambah;
    std::string idMusikTambah;

    std::cout << "\n? Judul playlist\n> ";
    std::getline(std::cin, judulPlaylistTambah);

    std::cout << "\n? ID musik\n> ";
    std::getline(std::cin, idMusikTambah);

    Musik* musikDitemukan = cariMusik(listMusik, idMusikTambah);

    if (musikDitemukan == nullptr) {
        std::cerr << "\n\nERROR: Musik tidak ditemukan." << std::endl;
        return;
    }

    try {
        tambahPlaylistMusik(listPlaylist, judulPlaylistTambah, musikDitemukan);
        std::cout << "\n\nINFO: Relasi playlist musik berhasil ditambahkan." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}

void viewHapusRelasiPlaylistMusik(ListPlaylist& listPlaylist, const ListMusik& listMusik) {
    std::cout << "\n== HAPUS RELASI PLAYLIST ===" << std::endl;

    std::string judulPlaylistHapus;
    std::string idMusikHapus;

    std::cout << "\n? Judul playlist\n> ";
    std::getline(std::cin, judulPlaylistHapus);

    std::cout << "\n? ID musik\n> ";
    std::getline(std::cin, idMusikHapus);

    Musik* musikDitemukan = cariMusik(listMusik, idMusikHapus);

    if (musikDitemukan == nullptr) {
        std::cerr << "\n\nERROR: Musik tidak ditemukan." << std::endl;
        return;
    }

    try {
        hapusPlaylistMusik(listPlaylist, judulPlaylistHapus, musikDitemukan);
        std::cout << "\n\nINFO: Relasi playlist musik berhasil dihapus." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}
