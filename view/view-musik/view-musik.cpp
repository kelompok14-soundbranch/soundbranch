#include <iostream>
#include <limits>
#include <string>

#include "view-musik.hpp"

void viewMenuKelolaMusik(ListMusik &listMusik, ListArtis &listArtis, ListAlbum &listAlbum, ListGenre &listGenre, ListPlaylist &listPlaylist)
{
    std::string pilihan;

    while (true)
    {
        std::cout << "\n======= KELOLA MUSIK =======" << std::endl;
        std::cout << "\n1. Tambah musik" << std::endl;
        std::cout << "2. Tampilkan semua musik" << std::endl;
        std::cout << "3. Cari musik" << std::endl;
        std::cout << "4. Update musik" << std::endl;
        std::cout << "5. Hapus musik" << std::endl;
        std::cout << "0. Kembali" << std::endl;
        std::cout << "\n? Pilih menu\n> ";

        std::getline(std::cin, pilihan);

        std::cout << std::endl;

        if (pilihan == "0" || std::cin.eof())
        {
            break;
        }

        if (pilihan == "1")
        {
            viewTambahMusik(listMusik);
        }
        else if (pilihan == "2")
        {
            viewTampilkanSemuaMusik(listMusik, listArtis, listAlbum, listGenre, listPlaylist);
        }
        else if (pilihan == "3")
        {
            viewCariMusik(listMusik);
        }
        else if (pilihan == "4")
        {
            viewUpdateMusik(listMusik);
        }
        else if (pilihan == "5")
        {
            viewHapusMusik(listMusik, listArtis, listAlbum, listGenre, listPlaylist);
        }
        else
        {
            std::cerr << "\nERROR: Pilihan tidak valid." << std::endl;
        }

        std::cout << std::endl;
    }
}

void viewTambahMusik(ListMusik &listMusik)
{
    std::cout << "\n======= TAMBAH MUSIK =======" << std::endl;

    Musik musikBaru;

    std::cout << "\n? ID musik\n> ";
    std::getline(std::cin, musikBaru.id);

    if (musikBaru.id.empty())
    {
        std::cerr << "\n\nERROR: ID musik tidak boleh kosong." << std::endl;
        return;
    }

    std::cout << "\n? Judul musik\n> ";
    std::getline(std::cin, musikBaru.judul);

    if (musikBaru.judul.empty())
    {
        std::cerr << "\n\nERROR: Judul musik tidak boleh kosong." << std::endl;
        return;
    }

    std::cout << "\n? Durasi musik (detik)\n> ";

    if (!(std::cin >> musikBaru.durasi))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "\n\nERROR: Durasi harus berupa angka." << std::endl;
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "\n? Tahun rilis\n> ";

    if (!(std::cin >> musikBaru.tahunRilis))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "\n\nERROR: Tahun rilis harus berupa angka." << std::endl;
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    try
    {
        tambahMusik(listMusik, musikBaru);
        std::cout << "\n\nINFO: Musik berhasil ditambahkan." << std::endl;
    }
    catch (const std::string &pesanError)
    {
        std::cerr << "\n\nERROR: " << pesanError << std::endl;
    }
}

void viewTampilkanSemuaMusik(ListMusik &listMusik, ListArtis &listArtis, ListAlbum &listAlbum, ListGenre &listGenre, ListPlaylist &listPlaylist)
{
    std::cout << "\n== TAMPILKAN SEMUA MUSIK ===" << std::endl;

    tampilkanSemuaMusik(listMusik, listArtis, listAlbum, listGenre, listPlaylist);
}

void viewCariMusik(const ListMusik &listMusik)
{
    std::cout << "\n======== CARI MUSIK ========" << std::endl;

    std::string idMusikCari;

    std::cout << "\n? ID musik yang ingin dicari\n> ";
    std::getline(std::cin, idMusikCari);

    std::cout << std::endl;

    Musik *musikDitemukan = cariMusik(listMusik, idMusikCari);

    if (musikDitemukan == nullptr)
    {
        std::cerr << "\nERROR: Musik tidak ditemukan." << std::endl;
    }
    else
    {
        std::cout << "\nINFO: Musik berhasil ditemukan." << std::endl;
        tampilkanMusik(*musikDitemukan);
    }
}

void viewUpdateMusik(ListMusik &listMusik)
{
    std::cout << "\n======= UPDATE MUSIK =======" << std::endl;

    std::string idMusikUpdate;

    std::cout << "\n? ID musik yang ingin diupdate\n> ";
    std::getline(std::cin, idMusikUpdate);

    std::cout << std::endl;

    Musik *musikDitemukan = cariMusik(listMusik, idMusikUpdate);

    if (musikDitemukan == nullptr)
    {
        std::cerr << "\nERROR: Musik tidak ditemukan." << std::endl;
        return;
    }

    std::cout << "\nINFO: Musik ditemukan." << std::endl;
    tampilkanMusik(*musikDitemukan);

    Musik musikBaru = *musikDitemukan;

    std::cout << "\n? Judul musik baru\n> ";
    std::getline(std::cin, musikBaru.judul);

    if (musikBaru.judul.empty())
    {
        std::cerr << "\n\nERROR: Judul musik tidak boleh kosong." << std::endl;
        return;
    }

    std::cout << "\n? Durasi musik baru (detik)\n> ";

    if (!(std::cin >> musikBaru.durasi))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "\n\nERROR: Durasi harus berupa angka." << std::endl;
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "\n? Tahun rilis baru\n> ";

    if (!(std::cin >> musikBaru.tahunRilis))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cerr << "\n\nERROR: Tahun rilis harus berupa angka." << std::endl;
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    *musikDitemukan = musikBaru;

    std::cout << "\n\nINFO: Musik berhasil diupdate." << std::endl;
}

void viewHapusMusik(ListMusik &listMusik, ListArtis &listArtis, ListAlbum &listAlbum, ListGenre &listGenre, ListPlaylist &listPlaylist)
{
    std::cout << "\n======= HAPUS MUSIK ========" << std::endl;

    std::string idMusikHapus;

    std::cout << "\n? ID musik yang ingin dihapus\n> ";
    std::getline(std::cin, idMusikHapus);

    std::cout << std::endl;

    Musik *musikDihapus = cariMusik(listMusik, idMusikHapus);

    if (musikDihapus == nullptr)
    {
        std::cerr << "\nERROR: Musik tidak ditemukan." << std::endl;
        return;
    }

    try
    {
        hapusMusik(listMusik, listArtis, listAlbum, listGenre, listPlaylist, idMusikHapus);
        std::cout << "\nINFO: Musik berhasil dihapus." << std::endl;
    }
    catch (const std::string &pesanError)
    {
        std::cerr << "\nERROR: " << pesanError << std::endl;
    }
}