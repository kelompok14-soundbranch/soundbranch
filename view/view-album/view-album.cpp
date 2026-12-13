#include <iostream>
#include <limits>
#include <string>

#include "view-album.hpp"

void viewMenuKelolaAlbum(ListAlbum& listAlbum, const ListArtis& listArtis, const ListMusik& listMusik) {
    std::string pilihan;

    while (true) {
        std::cout << "\n======= KELOLA ALBUM =======" << std::endl;
        std::cout << "\n1. Tambah album" << std::endl;
        std::cout << "2. Tampilkan semua album" << std::endl;
        std::cout << "3. Cari album" << std::endl;
        std::cout << "4. Update album" << std::endl;
        std::cout << "5. Hapus album" << std::endl;
        std::cout << "6. Tambah relasi album musik" << std::endl;
        std::cout << "7. Hapus relasi album musik" << std::endl;
        std::cout << "0. Kembali" << std::endl;
        std::cout << "\n? Pilih menu\n> ";

        std::getline(std::cin, pilihan);

        std::cout << std::endl;

        if (pilihan == "0" || std::cin.eof()) {
            break;
        }

        if (pilihan == "1") {
            viewTambahAlbum(listAlbum, listArtis);
        } else if (pilihan == "2") {
            viewTampilkanSemuaAlbum(listAlbum);
        } else if (pilihan == "3") {
            viewCariAlbum(listAlbum);
        } else if (pilihan == "4") {
            viewUpdateAlbum(listAlbum, listArtis);
        } else if (pilihan == "5") {
            viewHapusAlbum(listAlbum);
        } else if (pilihan == "6") {
            viewTambahRelasiAlbumMusik(listAlbum, listMusik);
        } else if (pilihan == "7") {
            viewHapusRelasiAlbumMusik(listAlbum, listMusik);
        } else {
            std::cerr << "\nERROR: Pilihan tidak valid." << std::endl;
        }

        std::cout << std::endl;
    }
}

void viewTambahAlbum(ListAlbum& listAlbum, const ListArtis& listArtis) {
    std::cout << "\n======= TAMBAH ALBUM =======" << std::endl;

    Album albumBaru;
    std::string idArtis;

    std::cout << "\n? ID album\n> ";
    std::getline(std::cin, albumBaru.id);

    if (albumBaru.id.empty()) {
        std::cerr << "\n\nERROR: ID album tidak boleh kosong." << std::endl;
        return;
    }

    std::cout << "\n? Nama album\n> ";
    std::getline(std::cin, albumBaru.nama);

    if (albumBaru.nama.empty()) {
        std::cerr << "\n\nERROR: Nama album tidak boleh kosong." << std::endl;
        return;
    }

    std::cout << "\n? Deskripsi album\n> ";
    std::getline(std::cin, albumBaru.deskripsi);

    std::cout << "\n? Tahun rilis\n> ";

    if (!(std::cin >> albumBaru.tahunRilis)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "\n\nERROR: Tahun rilis harus berupa angka." << std::endl;
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "\n? ID artis\n> ";
    std::getline(std::cin, idArtis);

    albumBaru.artis = cariArtis(listArtis, idArtis);

    if (albumBaru.artis == nullptr) {
        std::cerr << "\n\nERROR: Artis tidak ditemukan." << std::endl;
        return;
    }

    try {
        tambahAlbum(listAlbum, albumBaru);
        std::cout << "\n\nINFO: Album berhasil ditambahkan." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}

void viewTampilkanSemuaAlbum(const ListAlbum& listAlbum) {
    std::cout << "\n== TAMPILKAN SEMUA ALBUM ===" << std::endl;

    tampilkanSemuaAlbum(listAlbum);
}

void viewCariAlbum(const ListAlbum& listAlbum) {
    std::cout << "\n======== CARI ALBUM ========" << std::endl;

    std::string idAlbumCari;

    std::cout << "\n? ID album yang ingin dicari\n> ";
    std::getline(std::cin, idAlbumCari);

    std::cout << std::endl;

    Album* albumDitemukan = cariAlbum(listAlbum, idAlbumCari);

    if (albumDitemukan == nullptr) {
        std::cerr << "\nERROR: Album tidak ditemukan." << std::endl;
    } else {
        std::cout << "\nINFO: Album berhasil ditemukan." << std::endl;
        tampilkanAlbum(*albumDitemukan);
    }
}

void viewUpdateAlbum(ListAlbum& listAlbum, const ListArtis& listArtis) {
    std::cout << "\n======= UPDATE ALBUM =======" << std::endl;

    std::string idAlbumUpdate;
    std::string idArtisBaru;

    std::cout << "\n? ID album yang ingin diupdate\n> ";
    std::getline(std::cin, idAlbumUpdate);

    std::cout << std::endl;

    Album* albumDitemukan = cariAlbum(listAlbum, idAlbumUpdate);

    if (albumDitemukan == nullptr) {
        std::cerr << "\nERROR: Album tidak ditemukan." << std::endl;
        return;
    }

    std::cout << "\nINFO: Album ditemukan." << std::endl;
    tampilkanAlbum(*albumDitemukan);

    Album albumBaru = *albumDitemukan;

    std::cout << "\n? Nama album baru\n> ";
    std::getline(std::cin, albumBaru.nama);

    if (albumBaru.nama.empty()) {
        std::cerr << "\n\nERROR: Nama album tidak boleh kosong." << std::endl;
        return;
    }

    std::cout << "\n? Deskripsi album baru\n> ";
    std::getline(std::cin, albumBaru.deskripsi);

    std::cout << "\n? Tahun rilis baru\n> ";

    if (!(std::cin >> albumBaru.tahunRilis)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "\n\nERROR: Tahun rilis harus berupa angka." << std::endl;
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "\n? ID artis baru\n> ";
    std::getline(std::cin, idArtisBaru);

    Artis* artisBaru = cariArtis(listArtis, idArtisBaru);

    if (artisBaru == nullptr) {
        std::cerr << "\n\nERROR: Artis tidak ditemukan." << std::endl;
        return;
    }

    albumBaru.artis = artisBaru;

    *albumDitemukan = albumBaru;

    std::cout << "\n\nINFO: Album berhasil diupdate." << std::endl;
}

void viewHapusAlbum(ListAlbum& listAlbum) {
    std::cout << "\n======= HAPUS ALBUM ========" << std::endl;

    std::string idAlbumHapus;

    std::cout << "\n? ID album yang ingin dihapus\n> ";
    std::getline(std::cin, idAlbumHapus);

    std::cout << std::endl;

    try {
        hapusAlbum(listAlbum, idAlbumHapus);
        std::cout << "\nINFO: Album berhasil dihapus." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\nERROR: " << pesanError << std::endl;
    }
}

void viewTambahRelasiAlbumMusik(ListAlbum& listAlbum, const ListMusik& listMusik) {
    std::cout << "\n=== TAMBAH RELASI ALBUM ====" << std::endl;

    std::string idAlbumTambah;
    std::string idMusikTambah;

    std::cout << "\n? ID album\n> ";
    std::getline(std::cin, idAlbumTambah);

    std::cout << "\n? ID musik\n> ";
    std::getline(std::cin, idMusikTambah);

    Musik* musikDitemukan = cariMusik(listMusik, idMusikTambah);

    if (musikDitemukan == nullptr) {
        std::cerr << "\n\nERROR: Musik tidak ditemukan." << std::endl;
        return;
    }

    try {
        tambahAlbumMusik(listAlbum, idAlbumTambah, musikDitemukan);
        std::cout << "\n\nINFO: Relasi album musik berhasil ditambahkan." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}

void viewHapusRelasiAlbumMusik(ListAlbum& listAlbum, const ListMusik& listMusik) {
    std::cout << "\n==== HAPUS RELASI ALBUM ====" << std::endl;

    std::string idAlbumHapus;
    std::string idMusikHapus;

    std::cout << "\n? ID album\n> ";
    std::getline(std::cin, idAlbumHapus);

    std::cout << "\n? ID musik\n> ";
    std::getline(std::cin, idMusikHapus);

    Musik* musikDitemukan = cariMusik(listMusik, idMusikHapus);

    if (musikDitemukan == nullptr) {
        std::cerr << "\n\nERROR: Musik tidak ditemukan." << std::endl;
        return;
    }

    try {
        hapusAlbumMusik(listAlbum, idAlbumHapus, musikDitemukan);
        std::cout << "\n\nINFO: Relasi album musik berhasil dihapus." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}
