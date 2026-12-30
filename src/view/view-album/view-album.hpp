#ifndef VIEW_ALBUM_HPP
#define VIEW_ALBUM_HPP

#include "../../abstract-data-type/list-album/list-album.hpp"
#include "../../abstract-data-type/list-artis/list-artis.hpp"
#include "../../abstract-data-type/list-musik/list-musik.hpp"

// I.S.: listAlbum, listArtis, dan listMusik terdefinisi (boleh kosong)
// F.S.: menu kelola album ditampilkan berulang sampai pengguna memilih kembali atau input berakhir. Isi listAlbum dan relasi musiknya dapat berubah sesuai menu yang dipilih
void viewMenuKelolaAlbum(ListAlbum& listAlbum, const ListArtis& listArtis, const ListMusik& listMusik);

// I.S.: listAlbum dan listArtis terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID, nama, deskripsi, tahun rilis, dan ID artis album. Jika ID dan nama tidak kosong, tahun rilis berupa angka, artis ditemukan di listArtis, dan ID belum terdaftar, album ditambahkan pada bagian akhir listAlbum. Jika tidak, ditampilkan pesan error dan listAlbum tidak berubah
void viewTambahAlbum(ListAlbum& listAlbum, const ListArtis& listArtis);

// I.S.: listAlbum terdefinisi (boleh kosong)
// F.S.: jika listAlbum kosong, ditampilkan pesan bahwa belum ada album yang terdaftar. Jika tidak kosong, seluruh album ditampilkan. listAlbum tidak berubah
void viewTampilkanSemuaAlbum(const ListAlbum& listAlbum);

// I.S.: listAlbum terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID album. Data album ditampilkan jika ditemukan, atau ditampilkan pesan bahwa album tidak ditemukan jika tidak. listAlbum tidak berubah
void viewCariAlbum(const ListAlbum& listAlbum);

// I.S.: listAlbum dan listArtis terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID album yang akan diupdate, lalu nama, deskripsi, tahun rilis, dan ID artis barunya (ID album tidak dapat diubah). Jika album ditemukan, nama baru tidak kosong, tahun rilis berupa angka, dan artis baru ditemukan di listArtis, data album diperbarui. Jika tidak, ditampilkan pesan error dan data album tidak berubah
void viewUpdateAlbum(ListAlbum& listAlbum, const ListArtis& listArtis);

// I.S.: listAlbum terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID album yang akan dihapus. Jika album ditemukan dan tidak memiliki relasi musik, album dihapus dari listAlbum. Jika tidak, ditampilkan pesan error dan listAlbum tidak berubah
void viewHapusAlbum(ListAlbum& listAlbum);

// I.S.: listAlbum dan listMusik terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID album dan ID musik. Jika musik tidak ditemukan di listMusik, album tidak ditemukan, atau musik sudah terdaftar pada album tersebut, ditampilkan pesan error dan listAlbum tidak berubah. Jika tidak, relasi album musik ditambahkan pada album tersebut
void viewTambahRelasiAlbumMusik(ListAlbum& listAlbum, const ListMusik& listMusik);

// I.S.: listAlbum dan listMusik terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi ID album dan ID musik. Jika musik tidak ditemukan di listMusik, album tidak ditemukan, atau musik tidak terdaftar pada album tersebut, ditampilkan pesan error dan listAlbum tidak berubah. Jika tidak, relasi album musik dihapus
void viewHapusRelasiAlbumMusik(ListAlbum& listAlbum, const ListMusik& listMusik);

#endif