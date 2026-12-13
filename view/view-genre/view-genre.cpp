#include <iostream>
#include <string>

#include "view-genre.hpp"

void viewMenuKelolaGenre(ListGenre& listGenre, const ListMusik& listMusik) {
    std::string pilihan;

    while (true) {
        std::cout << "\n======= KELOLA GENRE =======" << std::endl;
        std::cout << "\n1. Tambah genre" << std::endl;
        std::cout << "2. Tampilkan semua genre" << std::endl;
        std::cout << "3. Cari genre" << std::endl;
        std::cout << "4. Update genre" << std::endl;
        std::cout << "5. Hapus genre" << std::endl;
        std::cout << "6. Tambah relasi genre musik" << std::endl;
        std::cout << "7. Hapus relasi genre musik" << std::endl;
        std::cout << "0. Kembali" << std::endl;
        std::cout << "\n? Pilih menu\n> ";

        std::getline(std::cin, pilihan);

        std::cout << std::endl;

        if (pilihan == "0" || std::cin.eof()) {
            break;
        }

        if (pilihan == "1") {
            viewTambahGenre(listGenre);
        } else if (pilihan == "2") {
            viewTampilkanSemuaGenre(listGenre);
        } else if (pilihan == "3") {
            viewCariGenre(listGenre);
        } else if (pilihan == "4") {
            viewUpdateGenre(listGenre);
        } else if (pilihan == "5") {
            viewHapusGenre(listGenre);
        } else if (pilihan == "6") {
            viewTambahRelasiGenreMusik(listGenre, listMusik);
        } else if (pilihan == "7") {
            viewHapusRelasiGenreMusik(listGenre, listMusik);
        } else {
            std::cerr << "\nERROR: Pilihan tidak valid." << std::endl;
        }

        std::cout << std::endl;
    }
}

void viewTambahGenre(ListGenre& listGenre) {
    std::cout << "\n======= TAMBAH GENRE =======" << std::endl;

    Genre genreBaru;

    std::cout << "\n? Nama genre\n> ";
    std::getline(std::cin, genreBaru.nama);

    if (genreBaru.nama.empty()) {
        std::cerr << "\n\nERROR: Nama genre tidak boleh kosong." << std::endl;
        return;
    }

    try {
        tambahGenre(listGenre, genreBaru);
        std::cout << "\n\nINFO: Genre berhasil ditambahkan." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}

void viewTampilkanSemuaGenre(const ListGenre& listGenre) {
    std::cout << "\n== TAMPILKAN SEMUA GENRE ===" << std::endl;

    tampilkanSemuaGenre(listGenre);
}

void viewCariGenre(const ListGenre& listGenre) {
    std::cout << "\n======== CARI GENRE ========" << std::endl;

    std::string namaGenreCari;

    std::cout << "\n? Nama genre yang ingin dicari\n> ";
    std::getline(std::cin, namaGenreCari);

    std::cout << std::endl;

    Genre* genreDitemukan = cariGenre(listGenre, namaGenreCari);

    if (genreDitemukan == nullptr) {
        std::cerr << "\nERROR: Genre tidak ditemukan." << std::endl;
    } else {
        std::cout << "\nINFO: Genre berhasil ditemukan." << std::endl;
        tampilkanGenre(*genreDitemukan);
    }
}

void viewUpdateGenre(ListGenre& listGenre) {
    std::cout << "\n======= UPDATE GENRE =======" << std::endl;

    std::string namaGenreUpdate;

    std::cout << "\n? Nama genre yang ingin diupdate\n> ";
    std::getline(std::cin, namaGenreUpdate);

    std::cout << std::endl;

    Genre* genreDitemukan = cariGenre(listGenre, namaGenreUpdate);

    if (genreDitemukan == nullptr) {
        std::cerr << "\nERROR: Genre tidak ditemukan." << std::endl;
        return;
    }

    std::cout << "\nINFO: Genre ditemukan." << std::endl;
    tampilkanGenre(*genreDitemukan);

    Genre genreBaru;

    std::cout << "\n? Nama genre baru\n> ";
    std::getline(std::cin, genreBaru.nama);

    if (genreBaru.nama.empty()) {
        std::cerr << "\n\nERROR: Nama genre tidak boleh kosong." << std::endl;
        return;
    }

    Genre* genreLain = cariGenre(listGenre, genreBaru.nama);

    if (genreLain != nullptr && genreLain != genreDitemukan) {
        std::cerr << "\n\nERROR: Genre dengan nama tersebut sudah ada." << std::endl;
        return;
    }

    *genreDitemukan = genreBaru;

    std::cout << "\n\nINFO: Genre berhasil diupdate." << std::endl;
}

void viewHapusGenre(ListGenre& listGenre) {
    std::cout << "\n======= HAPUS GENRE ========" << std::endl;

    std::string namaGenreHapus;

    std::cout << "\n? Nama genre yang ingin dihapus\n> ";
    std::getline(std::cin, namaGenreHapus);

    std::cout << std::endl;

    try {
        hapusGenre(listGenre, namaGenreHapus);
        std::cout << "\nINFO: Genre berhasil dihapus." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\nERROR: " << pesanError << std::endl;
    }
}

void viewTambahRelasiGenreMusik(ListGenre& listGenre, const ListMusik& listMusik) {
    std::cout << "\n=== TAMBAH RELASI GENRE ====" << std::endl;

    std::string namaGenreTambah;
    std::string idMusikTambah;

    std::cout << "\n? Nama genre\n> ";
    std::getline(std::cin, namaGenreTambah);

    std::cout << "\n? ID musik\n> ";
    std::getline(std::cin, idMusikTambah);

    Musik* musikDitemukan = cariMusik(listMusik, idMusikTambah);

    if (musikDitemukan == nullptr) {
        std::cerr << "\n\nERROR: Musik tidak ditemukan." << std::endl;
        return;
    }

    try {
        tambahGenreMusik(listGenre, namaGenreTambah, musikDitemukan);
        std::cout << "\n\nINFO: Relasi genre musik berhasil ditambahkan." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}

void viewHapusRelasiGenreMusik(ListGenre& listGenre, const ListMusik& listMusik) {
    std::cout << "\n==== HAPUS RELASI GENRE ====" << std::endl;

    std::string namaGenreHapus;
    std::string idMusikHapus;

    std::cout << "\n? Nama genre\n> ";
    std::getline(std::cin, namaGenreHapus);

    std::cout << "\n? ID musik\n> ";
    std::getline(std::cin, idMusikHapus);

    Musik* musikDitemukan = cariMusik(listMusik, idMusikHapus);

    if (musikDitemukan == nullptr) {
        std::cerr << "\n\nERROR: Musik tidak ditemukan." << std::endl;
        return;
    }

    try {
        hapusGenreMusik(listGenre, namaGenreHapus, musikDitemukan);
        std::cout << "\n\nINFO: Relasi genre musik berhasil dihapus." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}
