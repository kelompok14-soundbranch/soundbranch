#ifndef VIEW_MUSIK_HPP
#define VIEW_MUSIK_HPP

#include "../../abstract-data-type/list-musik/list-musik.hpp"
#include "../../abstract-data-type/list-artis/list-artis.hpp"
#include "../../abstract-data-type/list-album/list-album.hpp"
#include "../../abstract-data-type/list-genre/list-genre.hpp"
#include "../../abstract-data-type/list-playlist/list-playlist.hpp"

// I.S.: listMusik, listArtis, listAlbum, listGenre, dan listPlaylist terdefinisi (boleh kosong)
// F.S.: menu kelola musik ditampilkan berulang sampai pengguna memilih kembali atau input berakhir. Isi listMusik dan relasi musik pada list artis, album, genre, dan playlist dapat berubah sesuai menu yang dipilih
void viewMenuKelolaMusik(ListMusik& listMusik, ListArtis& listArtis, ListAlbum& listAlbum, ListGenre& listGenre, ListPlaylist& listPlaylist);

// I.S.: listMusik terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID, judul, durasi (detik), dan tahun rilis musik. Jika ID dan judul tidak kosong, durasi dan tahun rilis berupa angka, dan ID belum terdaftar, musik ditambahkan ke listMusik. Jika tidak, ditampilkan pesan error dan listMusik tidak berubah
void viewTambahMusik(ListMusik& listMusik);

// I.S.: listMusik, listArtis, listAlbum, listGenre, dan listPlaylist terdefinisi (boleh kosong)
// F.S.: jika listMusik kosong, ditampilkan pesan bahwa belum ada musik yang terdaftar. Jika tidak kosong, seluruh musik beserta artis, album, genre, dan playlist-nya ditampilkan terurut berdasarkan ID. Seluruh list tidak berubah
void viewTampilkanSemuaMusik(ListMusik& listMusik, ListArtis& listArtis, ListAlbum& listAlbum, ListGenre& listGenre, ListPlaylist& listPlaylist);

// I.S.: listMusik terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID musik. Data musik ditampilkan jika ditemukan, atau ditampilkan pesan bahwa musik tidak ditemukan jika tidak. listMusik tidak berubah
void viewCariMusik(const ListMusik& listMusik);

// I.S.: listMusik terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID musik yang akan diupdate, lalu judul, durasi (detik), dan tahun rilis barunya (ID tidak dapat diubah). Jika musik ditemukan, judul baru tidak kosong, dan durasi serta tahun rilis berupa angka, data musik diperbarui. Jika tidak, ditampilkan pesan error dan data musik tidak berubah
void viewUpdateMusik(ListMusik& listMusik);

// I.S.: listMusik, listArtis, listAlbum, listGenre, dan listPlaylist terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID musik yang akan dihapus. Jika musik ditemukan, musik beserta seluruh relasinya pada list artis, album, genre, dan playlist dihapus. Jika tidak, ditampilkan pesan error dan seluruh list tidak berubah
void viewHapusMusik(ListMusik& listMusik, ListArtis& listArtis, ListAlbum& listAlbum, ListGenre& listGenre, ListPlaylist& listPlaylist);

#endif