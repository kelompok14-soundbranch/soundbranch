#ifndef VIEW_GENRE_HPP
#define VIEW_GENRE_HPP

#include "../../abstract-data-type/list-genre/list-genre.hpp"
#include "../../abstract-data-type/list-musik/list-musik.hpp"

// I.S.: listGenre dan listMusik terdefinisi (boleh kosong)
// F.S.: menu kelola genre ditampilkan berulang sampai pengguna memilih kembali atau input berakhir. Isi listGenre dan relasi musiknya dapat berubah sesuai menu yang dipilih
void viewMenuKelolaGenre(ListGenre& listGenre, const ListMusik& listMusik);

// I.S.: listGenre terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi nama genre. Jika nama tidak kosong dan belum terdaftar, genre ditambahkan pada bagian akhir listGenre. Jika tidak, ditampilkan pesan error dan listGenre tidak berubah
void viewTambahGenre(ListGenre& listGenre);

// I.S.: listGenre terdefinisi (boleh kosong)
// F.S.: jika listGenre kosong, ditampilkan pesan bahwa belum ada genre yang terdaftar. Jika tidak kosong, seluruh genre ditampilkan. listGenre tidak berubah
void viewTampilkanSemuaGenre(const ListGenre& listGenre);

// I.S.: listGenre terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi nama genre. Data genre ditampilkan jika ditemukan, atau ditampilkan pesan bahwa genre tidak ditemukan jika tidak. listGenre tidak berubah
void viewCariGenre(const ListGenre& listGenre);

// I.S.: listGenre terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi nama genre yang akan diupdate, lalu nama barunya. Jika genre ditemukan, nama baru tidak kosong, dan nama baru tidak dipakai genre lain, nama genre diperbarui. Jika tidak, ditampilkan pesan error dan data genre tidak berubah
void viewUpdateGenre(ListGenre& listGenre);

// I.S.: listGenre terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi nama genre yang akan dihapus. Jika genre ditemukan dan tidak memiliki relasi musik, genre dihapus dari listGenre. Jika tidak, ditampilkan pesan error dan listGenre tidak berubah
void viewHapusGenre(ListGenre& listGenre);

// I.S.: listGenre dan listMusik terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi nama genre dan ID musik. Jika musik tidak ditemukan di listMusik, genre tidak ditemukan, atau musik sudah terdaftar pada genre tersebut, ditampilkan pesan error dan listGenre tidak berubah. Jika tidak, relasi genre musik ditambahkan pada genre tersebut
void viewTambahRelasiGenreMusik(ListGenre& listGenre, const ListMusik& listMusik);

// I.S.: listGenre dan listMusik terdefinisi (boleh kosong)
// F.S.: pengguna diminta mengisi nama genre dan ID musik. Jika musik tidak ditemukan di listMusik, genre tidak ditemukan, atau musik tidak terdaftar pada genre tersebut, ditampilkan pesan error dan listGenre tidak berubah. Jika tidak, relasi genre musik dihapus
void viewHapusRelasiGenreMusik(ListGenre& listGenre, const ListMusik& listMusik);

#endif