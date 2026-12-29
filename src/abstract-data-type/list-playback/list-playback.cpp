#include "list-playback.hpp"

ListPlayback buatListPlayback() {
    ListPlayback listPlayback;
    listPlayback.first = nullptr;
    listPlayback.last = nullptr;
    return listPlayback;
}

bool kosongPlayback(const ListPlayback& listPlayback) {
    return listPlayback.first == nullptr;
}

void tambahPlayback(ListPlayback& listPlayback, Musik* const musik) {
    if (musik == nullptr) {
        return;
    }

    NodePlayback* nodePlaybackBaru = new NodePlayback;
    nodePlaybackBaru->musik = musik;
    nodePlaybackBaru->prev = listPlayback.last;
    nodePlaybackBaru->next = nullptr;

    if (kosongPlayback(listPlayback)) {
        listPlayback.first = nodePlaybackBaru;
    } else {
        listPlayback.last->next = nodePlaybackBaru;
    }

    listPlayback.last = nodePlaybackBaru;
}

void hapusSemuaPlayback(ListPlayback& listPlayback) {
    while (listPlayback.first != nullptr) {
        NodePlayback* nodeHapus = listPlayback.first;
        listPlayback.first = nodeHapus->next;
        delete nodeHapus;
    }

    listPlayback.last = nullptr;
}

NodePlayback* selanjutnyaPlayback(const NodePlayback* nodeSekarang) {
    if (nodeSekarang == nullptr) {
        return nullptr;
    }

    return nodeSekarang->next;
}

NodePlayback* sebelumnyaPlayback(const NodePlayback* nodeSekarang) {
    if (nodeSekarang == nullptr) {
        return nullptr;
    }

    return nodeSekarang->prev;
}

ListPlayback buatPlaybackPlaylist(const ListPlaylist& listPlaylist, const std::string& judulPlaylist) {
    NodePlaylist* current = listPlaylist.first;
    while (current != nullptr && current->playlist.judul != judulPlaylist) {
        current = current->next;
    }

    if (current == nullptr) {
        return buatListPlayback();
    }

    ListPlayback hasil = buatListPlayback();

    const NodeRelasiMusik* currentRelasi = current->firstMusik;
    while (currentRelasi != nullptr) {
        tambahPlayback(hasil, currentRelasi->musik);
        currentRelasi = currentRelasi->next;
    }

    return hasil;
}

ListPlayback buatPlaybackArtis(const ListArtis& listArtis, const std::string& idArtis) {
    NodeArtis* current = listArtis.first;
    while (current != nullptr && current->artis.id != idArtis) {
        current = current->next;
    }

    if (current == nullptr) {
        return buatListPlayback();
    }

    ListPlayback hasil = buatListPlayback();

    const NodeRelasiMusik* currentRelasi = current->firstMusik;
    while (currentRelasi != nullptr) {
        tambahPlayback(hasil, currentRelasi->musik);
        currentRelasi = currentRelasi->next;
    }

    return hasil;
}

ListPlayback buatPlaybackAlbum(const ListAlbum& listAlbum, const std::string& idAlbum) {
    NodeAlbum* current = listAlbum.first;
    while (current != nullptr && current->album.id != idAlbum) {
        current = current->next;
    }

    if (current == nullptr) {
        return buatListPlayback();
    }

    ListPlayback hasil = buatListPlayback();

    const NodeRelasiMusik* currentRelasi = current->firstMusik;
    while (currentRelasi != nullptr) {
        tambahPlayback(hasil, currentRelasi->musik);
        currentRelasi = currentRelasi->next;
    }

    return hasil;
}

ListPlayback buatPlaybackGenre(const ListGenre& listGenre, const std::string& namaGenre) {
    NodeGenre* current = listGenre.first;
    while (current != nullptr && current->genre.nama != namaGenre) {
        current = current->next;
    }

    if (current == nullptr) {
        return buatListPlayback();
    }

    ListPlayback hasil = buatListPlayback();

    const NodeRelasiMusik* currentRelasi = current->firstMusik;
    while (currentRelasi != nullptr) {
        tambahPlayback(hasil, currentRelasi->musik);
        currentRelasi = currentRelasi->next;
    }

    return hasil;
}