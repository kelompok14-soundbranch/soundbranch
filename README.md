# SoundBranch

SoundBranch adalah aplikasi manajemen musik dan playlist berbasis **C++17** yang berjalan di terminal. Aplikasi ini memungkinkan pengguna mengelola koleksi musik beserta artis, album, genre, dan playlist, lengkap dengan relasi antar-entitasnya.

## Fitur

- **Kelola musik** — tambah, tampilkan, cari, ubah, dan hapus data musik.
- **Kelola artis, album, genre, dan playlist** — CRUD lengkap untuk setiap entitas.
- **Relasi musik** — hubungkan satu musik dengan banyak artis, album, genre, dan playlist (dan sebaliknya).
- **Penghapusan aman** — entitas yang masih memiliki relasi musik tidak dapat dihapus; menghapus musik otomatis membersihkan seluruh relasinya.
- **Validasi input** — ID/judul wajib diisi, durasi dan tahun rilis harus berupa angka, serta data duplikat ditolak.

## Struktur Data yang Digunakan

Seluruh koleksi disimpan sebagai **single linked list** tanpa library STL container.

| ADT | Isi Node | Kunci Unik |
| --- | --- | --- |
| `ListMusik` | `Musik`, `next` | `id` |
| `ListArtis` | `Artis`, `NodeRelasiMusik* firstMusik`, `next` | `id` |
| `ListAlbum` | `Album`, `NodeRelasiMusik* firstMusik`, `next` | `id` |
| `ListGenre` | `Genre`, `NodeRelasiMusik* firstMusik`, `next` | `nama` |
| `ListPlaylist` | `Playlist`, `NodeRelasiMusik* firstMusik`, `next` | `judul` |

Relasi musik disimpan sebagai linked list kedua di dalam setiap node artis/album/genre/playlist:

```cpp
struct NodeRelasiMusik {
    Musik* musik;          // menunjuk ke node musik pada ListMusik
    NodeRelasiMusik* next;
};
```

Dengan demikian, relasi bersifat **many-to-many** dan hanya disimpan satu arah (dari artis/album/genre/playlist menuju musik). Untuk menampilkan relasi sebuah musik, program menelusuri keempat list dan mencari node yang memiliki pointer ke musik tersebut.

Operasi utama pada setiap ADT mengikuti pola yang sama: `buatListX`, `hitungTotalX`, `kosongX`, `cariX`, `tambahX`, `hapusX`, `tampilkanSemuaX`, serta `tambahXMusik`, `hapusXMusik`, `hapusSemuaXMusik`, dan `tampilkanSemuaXMusik` untuk relasinya.

Kompleksitas operasi:
- Pencarian: **O(n)**
- Penambahan (cek duplikat + append di akhir): **O(n)**
- Penghapusan: **O(n + m)**, dengan `m` jumlah relasi musik yang ikut dibersihkan

## Struktur Project

```
soundbranch/
├── CMakeLists.txt
├── main.cpp                     # entry point + menu utama
├── abstract-data-type/
│   ├── __common__/
│   │   └── node-relasi-musik.hpp
│   ├── list-musik/              # ADT + implementasi ListMusik
│   ├── list-artis/
│   ├── list-album/
│   ├── list-genre/
│   └── list-playlist/
├── entitas/                     # struct data: musik, artis, album, genre, playlist
│   ├── musik/
│   ├── artis/
│   ├── album/
│   ├── genre/
│   └── playlist/
└── view/                        # tampilan menu dan input/output terminal
    ├── view-musik/
    ├── view-artis/
    ├── view-album/
    ├── view-genre/
    └── view-playlist/
```

Project memisahkan **entitas**, **abstract data type**, dan **view** agar setiap lapisan memiliki tanggung jawab yang jelas.

## Kebutuhan

- Compiler C++17 (GCC, Clang, atau MSVC)
- CMake 3.16 atau lebih baru
- Terminal yang mendukung input/output teks

## Build dan Menjalankan

```bash
cmake -S . -B build
cmake --build build
./build/program
```

Pada Windows, executable berada di `build\program.exe` (atau sesuai generator yang dipakai).

## Cara Menggunakan

Saat program dijalankan, akan muncul menu utama:

```
====================================
           SOUNDBRANCH
====================================
1. Kelola musik
2. Kelola artis
3. Kelola album
4. Kelola genre
5. Kelola playlist
0. Keluar
Pilih menu >
```

Setiap submenu menyediakan opsi tambah, tampilkan, cari, update, hapus, dan (kecuali musik) tambah/hapus relasi musik. Tekan `0` untuk kembali ke menu utama.

### Alur penggunaan yang disarankan

1. Tambahkan **artis** terlebih dahulu.
2. Tambahkan **album** dan isi ID artis yang sudah dibuat.
3. Tambahkan **musik**.
4. Tambahkan **genre** dan **playlist**.
5. Gunakan menu **Tambah relasi** untuk menghubungkan musik dengan artis, album, genre, atau playlist.
6. Gunakan **Tampilkan semua musik** untuk melihat data musik beserta seluruh relasinya.

### Model Data

| Entitas | Atribut |
| --- | --- |
| Musik | `id`, `judul`, `durasi` (detik), `tahunRilis` |
| Artis | `id`, `nama` |
| Album | `id`, `nama`, `deskripsi`, `tahunRilis`, `artis` (pointer ke `Artis`) |
| Genre | `nama` |
| Playlist | `judul`, `deskripsi`, `frekuensiAkses` (diinisialisasi 0) |

## Batasan

- **Data hanya tersimpan di memori.** Seluruh data hilang ketika program ditutup; belum ada fitur simpan/muat ke file.
- ID musik/artis/album, nama genre, dan judul playlist harus unik.
- Artis, album, genre, atau playlist yang masih memiliki relasi musik tidak dapat dihapus. Hapus relasinya terlebih dahulu.
- Menghapus artis tidak otomatis menghapus album yang mereferensikannya, jadi hapus album terkait lebih dulu.

## Lisensi

Project ini menggunakan [MIT License](LICENSE).
