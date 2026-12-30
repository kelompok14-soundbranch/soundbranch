#ifndef VIEW_ARTIS_HPP
#define VIEW_ARTIS_HPP

#include "../../abstract-data-type/list-artis/list-artis.hpp"
#include "../../abstract-data-type/list-musik/list-musik.hpp"

// I.S.: listArtis, listAlbum, dan listMusik terdefinisi (boleh kosong)
// F.S.: menu kelola artis ditampilkan berulang sampai pengguna memilih kembali atau input berakhir. Isi listArtis dan relasi musiknya dapat berubah sesuai menu yang dipilih
void viewMenuKelolaArtis(ListArtis& listArtis, const ListAlbum& listAlbum, const ListMusik& listMusik);

// I.S.: listArtis terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID dan nama artis. Jika kedua input tidak kosong dan ID belum terdaftar, artis ditambahkan pada bagian akhir listArtis. Jika tidak, ditampilkan pesan error dan listArtis tidak berubah
void viewTambahArtis(ListArtis& listArtis);

// I.S.: listArtis terdefinisi (boleh kosong)
// F.S.: jika listArtis kosong, ditampilkan pesan bahwa belum ada artis yang terdaftar. Jika tidak kosong, seluruh artis ditampilkan. listArtis tidak berubah
void viewTampilkanSemuaArtis(const ListArtis& listArtis);

// I.S.: listArtis terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID artis. Data artis ditampilkan jika ditemukan, atau ditampilkan pesan bahwa artis tidak ditemukan jika tidak. listArtis tidak berubah
void viewCariArtis(const ListArtis& listArtis);

// I.S.: listArtis terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID artis yang akan diupdate, lalu nama barunya (ID tidak dapat diubah). Jika artis ditemukan dan nama baru tidak kosong, nama artis diperbarui. Jika tidak, ditampilkan pesan error dan data artis tidak berubah
void viewUpdateArtis(ListArtis& listArtis);

// I.S.: listArtis dan listAlbum terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID artis yang akan dihapus. Jika artis ditemukan, tidak memiliki relasi musik, dan tidak menjadi artis pada album mana pun, artis dihapus dari listArtis. Jika tidak, ditampilkan pesan error dan listArtis tidak berubah
void viewHapusArtis(ListArtis& listArtis, const ListAlbum& listAlbum);

// I.S.: listArtis dan listMusik terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID artis dan ID musik. Jika musik tidak ditemukan di listMusik, artis tidak ditemukan, atau musik sudah terdaftar pada artis tersebut, ditampilkan pesan error dan listArtis tidak berubah. Jika tidak, relasi artis musik ditambahkan pada artis tersebut
void viewTambahRelasiArtisMusik(ListArtis& listArtis, const ListMusik& listMusik);

// I.S.: listArtis dan listMusik terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID artis dan ID musik. Jika musik tidak ditemukan di listMusik, artis tidak ditemukan, atau musik tidak terdaftar pada artis tersebut, ditampilkan pesan error dan listArtis tidak berubah. Jika tidak, relasi artis musik dihapus
void viewHapusRelasiArtisMusik(ListArtis& listArtis, const ListMusik& listMusik);

#endif