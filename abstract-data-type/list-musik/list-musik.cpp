#include <iostream>
#include "list-musik.hpp"

// I.S.: node adalah akar dari sebuah subtree musik (boleh nullptr)
// F.S.: mengembalikan jumlah node pada subtree tersebut. Subtree tidak mengalami perubahan
static unsigned int hitungNodeMusik(const NodeMusik* node) {
    if (node == nullptr) {
        return 0;
    }

    return 1 + hitungNodeMusik(node->left) + hitungNodeMusik(node->right);
}

// I.S.: node adalah akar dari sebuah subtree musik (boleh nullptr). nomor berisi nomor urut musik yang akan ditampilkan berikutnya
// F.S.: seluruh musik pada subtree ditampilkan terurut berdasarkan ID (inorder). nomor bertambah sebanyak jumlah musik yang ditampilkan. Subtree tidak mengalami perubahan
static void tampilkanNodeMusik(NodeMusik* node, const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, unsigned int& nomor) {
    if (node == nullptr) {
        return;
    }

    tampilkanNodeMusik(node->left, listArtis, listAlbum, listGenre, listPlaylist, nomor);

    std::cout << "----------------------------------" << std::endl;
    std::cout << "Musik " << nomor << std::endl;
    tampilkanMusik(node->musik);
    std::cout << std::endl;
    tampilkanSemuaArtis(cariSemuaArtisMusik(listArtis, &node->musik));
    std::cout << std::endl;
    tampilkanSemuaAlbum(cariSemuaAlbumMusik(listAlbum, &node->musik));
    std::cout << std::endl;
    tampilkanSemuaGenre(cariSemuaGenreMusik(listGenre, &node->musik));
    std::cout << std::endl;
    tampilkanSemuaPlaylist(cariSemuaPlaylistMusik(listPlaylist, &node->musik));
    std::cout << "----------------------------------" << std::endl;

    nomor++;

    tampilkanNodeMusik(node->right, listArtis, listAlbum, listGenre, listPlaylist, nomor);
}

ListMusik buatListMusik() {
    ListMusik listMusik;
    listMusik.root = nullptr;
    return listMusik;
}

unsigned int hitungTotalMusik(const ListMusik& listMusik) {
    return hitungNodeMusik(listMusik.root);
}

bool kosongMusik(const ListMusik& listMusik) {
    return listMusik.root == nullptr;
}

Musik* cariMusik(const ListMusik& listMusik, const std::string& idMusikCari) {
    NodeMusik* current = listMusik.root;
    while (current != nullptr) {
        if (idMusikCari == current->musik.id) {
            return &current->musik;
        }

        if (idMusikCari < current->musik.id) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return nullptr;
}

void tambahMusik(ListMusik& listMusik, const Musik& musikBaru) {
    if (cariMusik(listMusik, musikBaru.id) != nullptr) {
        throw std::string("Sudah ada musik lain dengan ID yang sama");
    }

    NodeMusik* nodeMusikBaru = new NodeMusik;
    nodeMusikBaru->musik = musikBaru;
    nodeMusikBaru->left = nullptr;
    nodeMusikBaru->right = nullptr;

    NodeMusik* parent = nullptr;
    NodeMusik* current = listMusik.root;

    while (current != nullptr) {
        parent = current;

        if (musikBaru.id < current->musik.id) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    if (parent == nullptr) {
        listMusik.root = nodeMusikBaru;
    } else if (musikBaru.id < parent->musik.id) {
        parent->left = nodeMusikBaru;
    } else {
        parent->right = nodeMusikBaru;
    }
}

void hapusMusik(ListMusik& listMusik, ListArtis& listArtis, ListAlbum& listAlbum, ListGenre& listGenre, ListPlaylist& listPlaylist, const std::string& idMusikHapus) {
    NodeMusik* current = listMusik.root;
    NodeMusik* parent = nullptr;

    while (current != nullptr && current->musik.id != idMusikHapus) {
        parent = current;

        if (idMusikHapus < current->musik.id) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    if (current == nullptr) {
        throw std::string("Musik tidak ditemukan");
    }

    hapusSemuaArtisMusik(listArtis, &current->musik);
    hapusSemuaAlbumMusik(listAlbum, &current->musik);
    hapusSemuaGenreMusik(listGenre, &current->musik);
    hapusSemuaPlaylistMusik(listPlaylist, &current->musik);

    // node pengganti current pada posisinya di dalam tree
    NodeMusik* pengganti;

    if (current->left == nullptr) {
        // tanpa anak atau hanya punya anak kanan
        pengganti = current->right;
    } else if (current->right == nullptr) {
        // hanya punya anak kiri
        pengganti = current->left;
    } else {
        // punya dua anak: suksesor inorder (ID terkecil pada subtree kanan) dipindahkan sebagai node, bukan disalin isinya,
        // supaya alamat data musik pada relasi artis, album, genre, dan playlist tidak berubah
        NodeMusik* parentSuksesor = current;
        NodeMusik* suksesor = current->right;

        while (suksesor->left != nullptr) {
            parentSuksesor = suksesor;
            suksesor = suksesor->left;
        }

        if (parentSuksesor != current) {
            parentSuksesor->left = suksesor->right;
            suksesor->right = current->right;
        }

        suksesor->left = current->left;
        pengganti = suksesor;
    }

    if (parent == nullptr) {
        listMusik.root = pengganti;
    } else if (parent->left == current) {
        parent->left = pengganti;
    } else {
        parent->right = pengganti;
    }

    delete current;
}

void tampilkanSemuaMusik(const ListMusik& listMusik, const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist) {
    if (kosongMusik(listMusik)) {
        std::cout << "Belum ada musik yang terdaftar" << std::endl;
        return;
    }

    unsigned int nomor = 1;
    tampilkanNodeMusik(listMusik.root, listArtis, listAlbum, listGenre, listPlaylist, nomor);
}
