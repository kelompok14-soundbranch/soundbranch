#include <iostream>
#include "list-musik.hpp"

template <typename List, typename AmbilNilai>
static void tampilkanFieldRelasi(const List &list, Musik *musik, const char *label, AmbilNilai ambilNilai)
{
    std::cout << label;

    bool ada = false;
    for (auto *node = list.first; node != nullptr; node = node->next)
    {
        for (NodeRelasiMusik *relasi = node->firstMusik; relasi != nullptr; relasi = relasi->next)
        {
            if (relasi->musik == musik)
            {
                if (ada)
                {
                    std::cout << ", ";
                }

                std::cout << ambilNilai(*node);
                ada = true;
                break;
            }
        }
    }

    if (!ada)
    {
        std::cout << "Belum terdaftar";
    }

    std::cout << std::endl;
}

static unsigned int hitungNodeMusik(const NodeMusik *node)
{
    if (node == nullptr)
    {
        return 0;
    }

    return 1 + hitungNodeMusik(node->left) + hitungNodeMusik(node->right);
}

static void tampilkanNodeMusik(NodeMusik *node, const ListArtis &listArtis, const ListAlbum &listAlbum, const ListGenre &listGenre, const ListPlaylist &listPlaylist, unsigned int &nomor)
{
    if (node == nullptr)
    {
        return;
    }

    tampilkanNodeMusik(node->left, listArtis, listAlbum, listGenre, listPlaylist, nomor);

    std::cout << "----------------------------" << std::endl;
    std::cout << "Musik " << nomor << std::endl;
    tampilkanMusik(node->musik);
    tampilkanFieldRelasi(listArtis, &node->musik, "Artis musik       : ", [](const NodeArtis &node)
                         { return node.artis.nama; });
    tampilkanFieldRelasi(listAlbum, &node->musik, "Album musik       : ", [](const NodeAlbum &node)
                         { return node.album.nama; });
    tampilkanFieldRelasi(listGenre, &node->musik, "Genre musik       : ", [](const NodeGenre &node)
                         { return node.genre.nama; });
    tampilkanFieldRelasi(listPlaylist, &node->musik, "Playlist musik    : ", [](const NodePlaylist &node)
                         { return node.playlist.judul; });
    std::cout << std::endl;

    nomor++;

    tampilkanNodeMusik(node->right, listArtis, listAlbum, listGenre, listPlaylist, nomor);
}

ListMusik buatListMusik()
{
    ListMusik listMusik;
    listMusik.root = nullptr;
    return listMusik;
}

unsigned int hitungTotalMusik(const ListMusik &listMusik)
{
    return hitungNodeMusik(listMusik.root);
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

    unsigned int nomor = 1;
    tampilkanNodeMusik(listMusik.root, listArtis, listAlbum, listGenre, listPlaylist, nomor);
}
