#ifndef VIEW_PLAYBACK_HPP
#define VIEW_PLAYBACK_HPP

#include "../../abstract-data-type/list-musik/list-musik.hpp"
#include "../../abstract-data-type/list-playback/list-playback.hpp"
#include "../../abstract-data-type/stack-history/stack-history.hpp"

// I.S.: listMusik, listArtis, listAlbum, listGenre, listPlaylist, dan stackHistory terdefinisi (boleh kosong)
// F.S.: menu putar musik ditampilkan berulang sampai pengguna memilih kembali atau input berakhir. stackHistory dapat bertambah (musik diputar) atau berkurang (riwayat dilihat) sesuai menu yang dipilih
void viewMenuPutarMusik(const ListMusik& listMusik, const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory);

// I.S.: listArtis, listAlbum, listGenre, dan listPlaylist terdefinisi (boleh kosong). stackHistory terdefinisi
// F.S.: pengguna diminta mengisi judul playlist. Jika playlist tidak ditemukan atau belum memiliki musik, ditampilkan pesan dan tidak ada musik yang diputar. Jika ditemukan dan memiliki musik, musik-musiknya diputar melalui viewPutarPlayback dan setiap musik yang diputar ditambahkan ke stackHistory
void viewPutarPlaylist(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory);

// I.S.: listArtis, listAlbum, listGenre, dan listPlaylist terdefinisi (boleh kosong). stackHistory terdefinisi
// F.S.: pengguna diminta mengisi ID artis. Jika artis tidak ditemukan atau belum memiliki musik, ditampilkan pesan dan tidak ada musik yang diputar. Jika ditemukan dan memiliki musik, musik-musiknya diputar melalui viewPutarPlayback dan setiap musik yang diputar ditambahkan ke stackHistory
void viewPutarArtis(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory);

// I.S.: listArtis, listAlbum, listGenre, dan listPlaylist terdefinisi (boleh kosong). stackHistory terdefinisi
// F.S.: pengguna diminta mengisi ID album. Jika album tidak ditemukan atau belum memiliki musik, ditampilkan pesan dan tidak ada musik yang diputar. Jika ditemukan dan memiliki musik, musik-musiknya diputar melalui viewPutarPlayback dan setiap musik yang diputar ditambahkan ke stackHistory
void viewPutarAlbum(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory);

// I.S.: listArtis, listAlbum, listGenre, dan listPlaylist terdefinisi (boleh kosong). stackHistory terdefinisi
// F.S.: pengguna diminta mengisi nama genre. Jika genre tidak ditemukan atau belum memiliki musik, ditampilkan pesan dan tidak ada musik yang diputar. Jika ditemukan dan memiliki musik, musik-musiknya diputar melalui viewPutarPlayback dan setiap musik yang diputar ditambahkan ke stackHistory
void viewPutarGenre(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory);

// I.S.: listPlayback tidak kosong. listArtis, listAlbum, listGenre, listPlaylist, dan stackHistory terdefinisi
// F.S.: musik pertama pada listPlayback ditampilkan dan ditambahkan ke stackHistory, lalu pengguna dapat berpindah ke musik selanjutnya atau sebelumnya sampai memilih berhenti atau input berakhir. Setiap musik yang mulai diputar ditambahkan ke stackHistory. Di ujung daftar ditampilkan pesan dan stackHistory tidak berubah. listPlayback tidak berubah
void viewPutarPlayback(const ListPlayback& listPlayback, const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist, StackHistory& stackHistory);

// I.S.: musik menunjuk ke musik yang valid
// F.S.: ditampilkan data musik yang sedang diputar. Seluruh list tidak berubah
void viewTampilkanMusikDiputar(Musik* musik, const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist);

// I.S.: listMusik dan stackHistory terdefinisi (boleh kosong)
// F.S.: jika stackHistory kosong, ditampilkan pesan bahwa riwayat masih kosong. Jika tidak, riwayat teratas (terbaru) di-pop dari stackHistory dan ditampilkan, lalu pengguna dapat melihat riwayat sebelumnya satu per satu sampai memilih kembali atau riwayat habis. Riwayat yang sudah dilihat tidak dikembalikan ke stackHistory. Jika musik pada riwayat sudah dihapus dari listMusik, ditampilkan ID dan pesan bahwa musik sudah dihapus. listMusik tidak berubah
void viewLihatRiwayat(const ListMusik& listMusik, StackHistory& stackHistory);

#endif