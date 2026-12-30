#include <iostream>
#include <string>

#include "view/view-musik/view-musik.hpp"
#include "view/view-artis/view-artis.hpp"
#include "view/view-album/view-album.hpp"
#include "view/view-genre/view-genre.hpp"
#include "view/view-playlist/view-playlist.hpp"
#include "view/view-playback/view-playback.hpp"

void seedDatabase(ListMusik &listMusik, ListArtis &listArtis, ListAlbum &listAlbum, ListGenre &listGenre, ListPlaylist &listPlaylist)
{
    const int jumlahMusik = 6;
    const int jumlahArtis = 3;
    const int jumlahAlbum = 3;
    const int jumlahGenre = 3;
    const int jumlahPlaylist = 2;

    for (int i = 1; i <= jumlahMusik; i++)
    {
        Musik musik;
        musik.id = std::to_string(i);
        musik.judul = "musik-" + std::to_string(i);
        musik.durasi = 100 + i * 20;
        musik.tahunRilis = 2018 + i;
        tambahMusik(listMusik, musik);
    }

    for (int i = 1; i <= jumlahArtis; i++)
    {
        Artis artis;
        artis.id = std::to_string(i);
        artis.nama = "artis-" + std::to_string(i);
        tambahArtis(listArtis, artis);
    }

    for (int i = 1; i <= jumlahAlbum; i++)
    {
        Album album;
        album.id = std::to_string(i);
        album.nama = "album-" + std::to_string(i);
        album.deskripsi = "deskripsi-album-" + std::to_string(i);
        album.tahunRilis = 2018 + i;
        album.artis = cariArtis(listArtis, std::to_string(i));
        tambahAlbum(listAlbum, album);
    }

    for (int i = 1; i <= jumlahGenre; i++)
    {
        Genre genre;
        genre.nama = "genre-" + std::to_string(i);
        tambahGenre(listGenre, genre);
    }

    for (int i = 1; i <= jumlahPlaylist; i++)
    {
        Playlist playlist;
        playlist.judul = "playlist-" + std::to_string(i);
        playlist.deskripsi = "deskripsi-playlist-" + std::to_string(i);
        playlist.frekuensiAkses = 0;
        tambahPlaylist(listPlaylist, playlist);
    }

    for (int i = 1; i <= jumlahMusik; i++)
    {
        Musik *musik = cariMusik(listMusik, std::to_string(i));
        std::string idArtis = std::to_string((i + 1) / 2);
        std::string idAlbum = std::to_string((i + 1) / 2);

        tambahArtisMusik(listArtis, idArtis, musik);
        tambahAlbumMusik(listAlbum, idAlbum, musik);

        if (i % 2 == 1)
        {
            tambahGenreMusik(listGenre, "genre-1", musik);
        }
        else
        {
            tambahGenreMusik(listGenre, "genre-2", musik);
        }

        if (i % 3 == 0)
        {
            tambahGenreMusik(listGenre, "genre-3", musik);
        }

        if (i <= 4)
        {
            tambahPlaylistMusik(listPlaylist, "playlist-1", musik);
        }

        if (i >= 3)
        {
            tambahPlaylistMusik(listPlaylist, "playlist-2", musik);
        }
    }
}

int main()
{
    ListMusik listMusik = buatListMusik();
    ListArtis listArtis = buatListArtis();
    ListAlbum listAlbum = buatListAlbum();
    ListGenre listGenre = buatListGenre();
    ListPlaylist listPlaylist = buatListPlaylist();
    StackHistory stackHistory = buatStackHistory();

    seedDatabase(listMusik, listArtis, listAlbum, listGenre, listPlaylist);

    std::string pilihan;

    while (true)
    {
        std::cout << "============================" << std::endl;
        std::cout << "        SOUNDBRANCH         " << std::endl;
        std::cout << "============================" << std::endl;
        std::cout << "\n\n======== MENU UTAMA ========" << std::endl;
        std::cout << "\n1. Kelola musik" << std::endl;
        std::cout << "2. Kelola artis" << std::endl;
        std::cout << "3. Kelola album" << std::endl;
        std::cout << "4. Kelola genre" << std::endl;
        std::cout << "5. Kelola playlist" << std::endl;
        std::cout << "6. Putar musik" << std::endl;
        std::cout << "0. Keluar" << std::endl;
        std::cout << "\n? Pilih menu\n> ";

        std::getline(std::cin, pilihan);

        std::cout << std::endl;

        if (pilihan == "0" || std::cin.eof())
        {
            std::cout << "======= SAMPAI JUMPA =======" << std::endl;
            break;
        }

        if (pilihan == "1")
        {
            viewMenuKelolaMusik(listMusik, listArtis, listAlbum, listGenre, listPlaylist);
        }
        else if (pilihan == "2")
        {
            viewMenuKelolaArtis(listArtis, listAlbum, listMusik);
        }
        else if (pilihan == "3")
        {
            viewMenuKelolaAlbum(listAlbum, listArtis, listMusik);
        }
        else if (pilihan == "4")
        {
            viewMenuKelolaGenre(listGenre, listMusik);
        }
        else if (pilihan == "5")
        {
            viewMenuKelolaPlaylist(listPlaylist, listMusik);
        }
        else if (pilihan == "6")
        {
            viewMenuPutarMusik(listMusik, listArtis, listAlbum, listGenre, listPlaylist, stackHistory);
        }
        else
        {
            std::cerr << "\nERROR: Pilihan tidak valid." << std::endl;
        }

        if (pilihan == "0" || std::cin.eof())
        {
            std::cout << "======= SAMPAI JUMPA =======" << std::endl;
            break;
        }

        std::cout << std::endl;
    }

    hapusSemuaHistory(stackHistory);

    return 0;
}