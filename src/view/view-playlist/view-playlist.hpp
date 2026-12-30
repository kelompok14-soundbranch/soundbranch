#ifndef VIEW_PLAYLIST_HPP
#define VIEW_PLAYLIST_HPP

#include "../../abstract-data-type/list-playlist/list-playlist.hpp"
#include "../../abstract-data-type/list-musik/list-musik.hpp"

// I.S.: listPlaylist dan listMusik terdefinisi (boleh kosong)
// F.S.: menu kelola playlist ditampilkan berulang sampai pengguna memilih kembali atau input berakhir. Isi listPlaylist dan relasi musiknya dapat berubah sesuai menu yang dipilih
void viewMenuKelolaPlaylist(ListPlaylist& listPlaylist, const ListMusik& listMusik);

// I.S.: listPlaylist terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi judul dan deskripsi playlist. Jika judul tidak kosong dan belum terdaftar, playlist dengan frekuensi akses 0 ditambahkan pada bagian akhir listPlaylist. Jika tidak, ditampilkan pesan error dan listPlaylist tidak berubah
void viewTambahPlaylist(ListPlaylist& listPlaylist);

// I.S.: listPlaylist terdefinisi (boleh kosong)
// F.S.: jika listPlaylist kosong, ditampilkan pesan bahwa belum ada playlist yang terdaftar. Jika tidak kosong, seluruh playlist ditampilkan. listPlaylist tidak berubah
void viewTampilkanSemuaPlaylist(const ListPlaylist& listPlaylist);

// I.S.: listPlaylist terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi judul playlist. Data playlist ditampilkan jika ditemukan, atau ditampilkan pesan bahwa playlist tidak ditemukan jika tidak. listPlaylist tidak berubah
void viewCariPlaylist(const ListPlaylist& listPlaylist);

// I.S.: listPlaylist terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi judul playlist yang akan diupdate, lalu judul dan deskripsi barunya. Jika playlist ditemukan, judul baru tidak kosong, dan judul baru tidak dipakai playlist lain, judul dan deskripsi playlist diperbarui dan frekuensi akses tidak berubah. Jika tidak, ditampilkan pesan error dan data playlist tidak berubah
void viewUpdatePlaylist(ListPlaylist& listPlaylist);

// I.S.: listPlaylist terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi judul playlist yang akan dihapus. Jika playlist ditemukan dan tidak memiliki relasi musik, playlist dihapus dari listPlaylist. Jika tidak, ditampilkan pesan error dan listPlaylist tidak berubah
void viewHapusPlaylist(ListPlaylist& listPlaylist);

// I.S.: listPlaylist dan listMusik terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi judul playlist dan ID musik. Jika musik tidak ditemukan di listMusik, playlist tidak ditemukan, atau musik sudah terdaftar pada playlist tersebut, ditampilkan pesan error dan listPlaylist tidak berubah. Jika tidak, relasi playlist musik ditambahkan pada playlist tersebut
void viewTambahRelasiPlaylistMusik(ListPlaylist& listPlaylist, const ListMusik& listMusik);

// I.S.: listPlaylist dan listMusik terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi judul playlist dan ID musik. Jika musik tidak ditemukan di listMusik, playlist tidak ditemukan, atau musik tidak terdaftar pada playlist tersebut, ditampilkan pesan error dan listPlaylist tidak berubah. Jika tidak, relasi playlist musik dihapus
void viewHapusRelasiPlaylistMusik(ListPlaylist& listPlaylist, const ListMusik& listMusik);

#endif