#ifndef STACK_HISTORY_HPP
#define STACK_HISTORY_HPP

#include <string>

struct NodeHistory {
    std::string idMusik;
    NodeHistory* next;
};

struct StackHistory {
    NodeHistory* top;
};

// mengembalikan StackHistory kosong
StackHistory buatStackHistory();

// mengembalikan true jika stackHistory kosong, atau false jika stackHistory memiliki minimal satu riwayat
bool kosongHistory(const StackHistory& stackHistory);

// I.S.: stackHistory mungkin kosong atau sudah berisi sejumlah riwayat. idMusik adalah ID musik yang sedang diputar
// F.S.: idMusik ditambahkan pada puncak stackHistory dan menjadi riwayat terbaru
void pushHistory(StackHistory& stackHistory, const std::string& idMusik);

// I.S.: stackHistory mungkin kosong atau sudah berisi sejumlah riwayat
// F.S.: jika stackHistory kosong, stackHistory tidak berubah dan fungsi melempar pesan error. Jika tidak kosong, riwayat pada puncak dihapus dari stackHistory dan ID musiknya dikembalikan
std::string popHistory(StackHistory& stackHistory);

// I.S.: stackHistory mungkin kosong atau sudah berisi sejumlah riwayat
// F.S.: seluruh riwayat pada stackHistory dihapus dan stackHistory menjadi kosong
void hapusSemuaHistory(StackHistory& stackHistory);

#endif