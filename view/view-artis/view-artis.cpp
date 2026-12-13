#include <iostream>
#include <string>

#include "view-artis.hpp"

void viewMenuKelolaArtis(ListArtis& listArtis, const ListMusik& listMusik) {
    std::string pilihan;

    while (true) {
        std::cout << "\n======= KELOLA ARTIS =======" << std::endl;
        std::cout << "\n1. Tambah artis" << std::endl;
        std::cout << "2. Tampilkan semua artis" << std::endl;
        std::cout << "3. Cari artis" << std::endl;
        std::cout << "4. Update artis" << std::endl;
        std::cout << "5. Hapus artis" << std::endl;
        std::cout << "6. Tambah relasi artis musik" << std::endl;
        std::cout << "7. Hapus relasi artis musik" << std::endl;
        std::cout << "0. Kembali" << std::endl;
        std::cout << "\n? Pilih menu\n> ";

        std::getline(std::cin, pilihan);

        std::cout << std::endl;

        if (pilihan == "0" || std::cin.eof()) {
            break;
        }

        if (pilihan == "1") {
            viewTambahArtis(listArtis);
        } else if (pilihan == "2") {
            viewTampilkanSemuaArtis(listArtis);
        } else if (pilihan == "3") {
            viewCariArtis(listArtis);
        } else if (pilihan == "4") {
            viewUpdateArtis(listArtis);
        } else if (pilihan == "5") {
            viewHapusArtis(listArtis);
        } else if (pilihan == "6") {
            viewTambahRelasiArtisMusik(listArtis, listMusik);
        } else if (pilihan == "7") {
            viewHapusRelasiArtisMusik(listArtis, listMusik);
        } else {
            std::cerr << "\nERROR: Pilihan tidak valid." << std::endl;
        }

        std::cout << std::endl;
    }
}

void viewTambahArtis(ListArtis& listArtis) {
    std::cout << "\n======= TAMBAH ARTIS =======" << std::endl;

    Artis artisBaru;

    std::cout << "\n? ID artis\n> ";
    std::getline(std::cin, artisBaru.id);

    if (artisBaru.id.empty()) {
        std::cerr << "\n\nERROR: ID artis tidak boleh kosong." << std::endl;
        return;
    }

    std::cout << "\n? Nama artis\n> ";
    std::getline(std::cin, artisBaru.nama);

    if (artisBaru.nama.empty()) {
        std::cerr << "\n\nERROR: Nama artis tidak boleh kosong." << std::endl;
        return;
    }

    try {
        tambahArtis(listArtis, artisBaru);
        std::cout << "\n\nINFO: Artis berhasil ditambahkan." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}

void viewTampilkanSemuaArtis(const ListArtis& listArtis) {
    std::cout << "\n== TAMPILKAN SEMUA ARTIS ===" << std::endl;

    tampilkanSemuaArtis(listArtis);
}

void viewCariArtis(const ListArtis& listArtis) {
    std::cout << "\n======== CARI ARTIS ========" << std::endl;

    std::string idArtisCari;

    std::cout << "\n? ID artis yang ingin dicari\n> ";
    std::getline(std::cin, idArtisCari);

    std::cout << std::endl;

    Artis* artisDitemukan = cariArtis(listArtis, idArtisCari);

    if (artisDitemukan == nullptr) {
        std::cerr << "\nERROR: Artis tidak ditemukan." << std::endl;
    } else {
        std::cout << "\nINFO: Artis berhasil ditemukan." << std::endl;
        tampilkanArtis(*artisDitemukan);
    }
}

void viewUpdateArtis(ListArtis& listArtis) {
    std::cout << "\n======= UPDATE ARTIS =======" << std::endl;

    std::string idArtisUpdate;

    std::cout << "\n? ID artis yang ingin diupdate\n> ";
    std::getline(std::cin, idArtisUpdate);

    std::cout << std::endl;

    Artis* artisDitemukan = cariArtis(listArtis, idArtisUpdate);

    if (artisDitemukan == nullptr) {
        std::cerr << "\nERROR: Artis tidak ditemukan." << std::endl;
        return;
    }

    std::cout << "\nINFO: Artis ditemukan." << std::endl;
    tampilkanArtis(*artisDitemukan);

    Artis artisBaru = *artisDitemukan;

    std::cout << "\n? Nama artis baru\n> ";
    std::getline(std::cin, artisBaru.nama);

    if (artisBaru.nama.empty()) {
        std::cerr << "\n\nERROR: Nama artis tidak boleh kosong." << std::endl;
        return;
    }

    *artisDitemukan = artisBaru;

    std::cout << "\n\nINFO: Artis berhasil diupdate." << std::endl;
}

void viewHapusArtis(ListArtis& listArtis) {
    std::cout << "\n======= HAPUS ARTIS ========" << std::endl;

    std::string idArtisHapus;

    std::cout << "\n? ID artis yang ingin dihapus\n> ";
    std::getline(std::cin, idArtisHapus);

    std::cout << std::endl;

    try {
        hapusArtis(listArtis, idArtisHapus);
        std::cout << "\nINFO: Artis berhasil dihapus." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\nERROR: " << pesanError << std::endl;
    }
}

void viewTambahRelasiArtisMusik(ListArtis& listArtis, const ListMusik& listMusik) {
    std::cout << "\n=== TAMBAH RELASI ARTIS ====" << std::endl;

    std::string idArtisTambah;
    std::string idMusikTambah;

    std::cout << "\n? ID artis\n> ";
    std::getline(std::cin, idArtisTambah);

    std::cout << "\n? ID musik\n> ";
    std::getline(std::cin, idMusikTambah);

    Musik* musikDitemukan = cariMusik(listMusik, idMusikTambah);

    if (musikDitemukan == nullptr) {
        std::cerr << "\n\nERROR: Musik tidak ditemukan." << std::endl;
        return;
    }

    try {
        tambahArtisMusik(listArtis, idArtisTambah, musikDitemukan);
        std::cout << "\n\nINFO: Relasi artis musik berhasil ditambahkan." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}

void viewHapusRelasiArtisMusik(ListArtis& listArtis, const ListMusik& listMusik) {
    std::cout << "\n==== HAPUS RELASI ARTIS ====" << std::endl;

    std::string idArtisHapus;
    std::string idMusikHapus;

    std::cout << "\n? ID artis\n> ";
    std::getline(std::cin, idArtisHapus);

    std::cout << "\n? ID musik\n> ";
    std::getline(std::cin, idMusikHapus);

    Musik* musikDitemukan = cariMusik(listMusik, idMusikHapus);

    if (musikDitemukan == nullptr) {
        std::cerr << "\n\nERROR: Musik tidak ditemukan." << std::endl;
        return;
    }

    try {
        hapusArtisMusik(listArtis, idArtisHapus, musikDitemukan);
        std::cout << "\n\nINFO: Relasi artis musik berhasil dihapus." << std::endl;
    } catch (const std::string& pesanError) {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}
