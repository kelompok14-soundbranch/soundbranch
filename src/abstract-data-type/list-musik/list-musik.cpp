#include <iostream>
#include "list-musik.hpp"

ListMusik buatListMusik()
{
    ListMusik listMusik;
    listMusik.root = nullptr;
    return listMusik;
}

unsigned int hitungTotalMusik(const ListMusik &listMusik)
{
    if (kosongMusik(listMusik))
    {
        return 0;
    }

    ListMusik subtreeKiri;
    subtreeKiri.root = listMusik.root->left;

    ListMusik subtreeKanan;
    subtreeKanan.root = listMusik.root->right;

    return 1 + hitungTotalMusik(subtreeKiri) + hitungTotalMusik(subtreeKanan);
}

bool kosongMusik(const ListMusik &listMusik)
{
    return listMusik.root == nullptr;
}

Musik *cariMusik(const ListMusik &listMusik, const std::string &idMusikCari)
{
    NodeMusik *current = listMusik.root;
    while (current != nullptr)
    {
        if (idMusikCari == current->musik.id)
        {
            return &current->musik;
        }

        if (idMusikCari < current->musik.id)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }

    return nullptr;
}

void tambahMusik(ListMusik &listMusik, const Musik &musikBaru)
{
    if (cariMusik(listMusik, musikBaru.id) != nullptr)
    {
        throw std::string("Sudah ada musik lain dengan ID yang sama.");
    }

    NodeMusik *nodeMusikBaru = new NodeMusik;
    nodeMusikBaru->musik = musikBaru;
    nodeMusikBaru->left = nullptr;
    nodeMusikBaru->right = nullptr;

    NodeMusik *parent = nullptr;
    NodeMusik *current = listMusik.root;

    while (current != nullptr)
    {
        parent = current;

        if (musikBaru.id < current->musik.id)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }

    if (parent == nullptr)
    {
        listMusik.root = nodeMusikBaru;
    }
    else if (musikBaru.id < parent->musik.id)
    {
        parent->left = nodeMusikBaru;
    }
    else
    {
        parent->right = nodeMusikBaru;
    }
}

void hapusMusik(ListMusik &listMusik, ListArtis &listArtis, ListAlbum &listAlbum, ListGenre &listGenre, ListPlaylist &listPlaylist, const std::string &idMusikHapus)
{
    NodeMusik *current = listMusik.root;
    NodeMusik *parent = nullptr;

    while (current != nullptr && current->musik.id != idMusikHapus)
    {
        parent = current;

        if (idMusikHapus < current->musik.id)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }

    if (current == nullptr)
    {
        throw std::string("Musik tidak ditemukan.");
    }

    hapusSemuaArtisMusik(listArtis, &current->musik);
    hapusSemuaAlbumMusik(listAlbum, &current->musik);
    hapusSemuaGenreMusik(listGenre, &current->musik);
    hapusSemuaPlaylistMusik(listPlaylist, &current->musik);

    NodeMusik *pengganti;

    if (current->left == nullptr)
    {
        pengganti = current->right;
    }
    else if (current->right == nullptr)
    {
        pengganti = current->left;
    }
    else
    {
        NodeMusik *parentSuksesor = current;
        NodeMusik *suksesor = current->right;

        while (suksesor->left != nullptr)
        {
            parentSuksesor = suksesor;
            suksesor = suksesor->left;
        }

        if (parentSuksesor != current)
        {
            parentSuksesor->left = suksesor->right;
            suksesor->right = current->right;
        }

        suksesor->left = current->left;
        pengganti = suksesor;
    }

    if (parent == nullptr)
    {
        listMusik.root = pengganti;
    }
    else if (parent->left == current)
    {
        parent->left = pengganti;
    }
    else
    {
        parent->right = pengganti;
    }

    delete current;
}

void tampilkanSemuaMusik(const ListMusik &listMusik, const ListArtis &listArtis, const ListAlbum &listAlbum, const ListGenre &listGenre, const ListPlaylist &listPlaylist)
{
    std::cout << std::endl;

    if (kosongMusik(listMusik))
    {
        std::cout << "INFO: Belum ada musik yang terdaftar." << std::endl;
        return;
    }

    NodeMusik *current = listMusik.root;
    while (current->left != nullptr)
    {
        current = current->left;
    }

    unsigned int nomor = 1;
    while (current != nullptr)
    {
        std::cout << "----------------------------" << std::endl;
        std::cout << "Musik " << nomor << std::endl;
        tampilkanMusik(current->musik);

        bool ada = false;
        std::cout << "Artis musik       : ";
        NodeArtis *currentArtis = listArtis.first;
        while (currentArtis != nullptr)
        {
            NodeRelasiMusik *currentRelasi = currentArtis->firstMusik;
            while (currentRelasi != nullptr)
            {
                if (currentRelasi->musik == &current->musik)
                {
                    if (ada)
                    {
                        std::cout << ", ";
                    }

                    std::cout << currentArtis->artis.nama;
                    ada = true;
                    break;
                }

                currentRelasi = currentRelasi->next;
            }

            currentArtis = currentArtis->next;
        }

        if (!ada)
        {
            std::cout << "Belum terdaftar";
        }

        std::cout << std::endl;

        ada = false;
        std::cout << "Album musik       : ";
        NodeAlbum *currentAlbum = listAlbum.first;
        while (currentAlbum != nullptr)
        {
            NodeRelasiMusik *currentRelasi = currentAlbum->firstMusik;
            while (currentRelasi != nullptr)
            {
                if (currentRelasi->musik == &current->musik)
                {
                    if (ada)
                    {
                        std::cout << ", ";
                    }

                    std::cout << currentAlbum->album.nama;
                    ada = true;
                    break;
                }

                currentRelasi = currentRelasi->next;
            }

            currentAlbum = currentAlbum->next;
        }

        if (!ada)
        {
            std::cout << "Belum terdaftar";
        }

        std::cout << std::endl;

        ada = false;
        std::cout << "Genre musik       : ";
        NodeGenre *currentGenre = listGenre.first;
        while (currentGenre != nullptr)
        {
            NodeRelasiMusik *currentRelasi = currentGenre->firstMusik;
            while (currentRelasi != nullptr)
            {
                if (currentRelasi->musik == &current->musik)
                {
                    if (ada)
                    {
                        std::cout << ", ";
                    }

                    std::cout << currentGenre->genre.nama;
                    ada = true;
                    break;
                }

                currentRelasi = currentRelasi->next;
            }

            currentGenre = currentGenre->next;
        }

        if (!ada)
        {
            std::cout << "Belum terdaftar";
        }

        std::cout << std::endl;

        ada = false;
        std::cout << "Playlist musik    : ";
        NodePlaylist *currentPlaylist = listPlaylist.first;
        while (currentPlaylist != nullptr)
        {
            NodeRelasiMusik *currentRelasi = currentPlaylist->firstMusik;
            while (currentRelasi != nullptr)
            {
                if (currentRelasi->musik == &current->musik)
                {
                    if (ada)
                    {
                        std::cout << ", ";
                    }

                    std::cout << currentPlaylist->playlist.judul;
                    ada = true;
                    break;
                }

                currentRelasi = currentRelasi->next;
            }

            currentPlaylist = currentPlaylist->next;
        }

        if (!ada)
        {
            std::cout << "Belum terdaftar";
        }

        std::cout << std::endl;
        std::cout << std::endl;

        NodeMusik *suksesor = nullptr;
        NodeMusik *telusur = listMusik.root;
        while (telusur != nullptr)
        {
            if (current->musik.id < telusur->musik.id)
            {
                suksesor = telusur;
                telusur = telusur->left;
            }
            else
            {
                telusur = telusur->right;
            }
        }

        current = suksesor;
        nomor++;
    }
}