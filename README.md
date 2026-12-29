# SoundBranch

SoundBranch adalah aplikasi manajemen musik dan playlist berbasis **C++17** yang berjalan di terminal. Aplikasi ini memungkinkan pengguna mengelola koleksi musik beserta artis, album, genre, dan playlist, lengkap dengan relasi antar-entitasnya.

## Fitur

- **Kelola musik** — tambah, tampilkan, cari, ubah, dan hapus data musik. Data musik disimpan dalam **Binary Search Tree (BST)** berdasarkan ID.
- **Kelola artis, album, genre, dan playlist** — CRUD lengkap untuk setiap entitas.
- **Relasi musik** — hubungkan satu musik dengan banyak artis, album, genre, dan playlist (dan sebaliknya).
- **Putar musik** — putar koleksi berdasarkan playlist, artis, album, atau genre, lalu navigasi ke musik sebelumnya/berikutnya.
- **Riwayat pemutaran** — setiap musik yang mulai diputar dicatat ke dalam **Stack**, lalu dapat dilihat dari menu **5. Lihat riwayat pemutaran** di menu Putar musik.
- **Penghapusan aman** — entitas yang masih memiliki relasi musik tidak dapat dihapus; menghapus musik otomatis membersihkan seluruh relasinya.
- **Validasi input** — ID/judul wajib diisi, durasi dan tahun rilis harus berupa angka, serta data duplikat ditolak.

## Struktur Data yang Digunakan

Project ini mengimplementasikan struktur data secara manual tanpa container STL.

| ADT | Struktur | Isi Node | Kunci Unik |
| --- | --- | --- | --- |
| `ListMusik` | Binary Search Tree | `Musik`, `left`, `right` | `id` |
| `ListArtis` | Single linked list | `Artis`, `NodeRelasiMusik* firstMusik`, `next` | `id` |
| `ListAlbum` | Single linked list | `Album`, `NodeRelasiMusik* firstMusik`, `next` | `id` |
| `ListGenre` | Single linked list | `Genre`, `NodeRelasiMusik* firstMusik`, `next` | `nama` |
| `ListPlaylist` | Single linked list | `Playlist`, `NodeRelasiMusik* firstMusik`, `next` | `judul` |
| `ListPlayback` | Doubly linked list | `Musik*`, `prev`, `next` | — (sementara) |
| `StackHistory` | Stack (linked list) | `std::string idMusik`, `next` | — (riwayat) |

### BST pada ListMusik

`ListMusik` menyimpan seluruh musik pada BST dengan `id` sebagai kunci (perbandingan leksikografis `std::string`): ID lebih kecil berada di subtree kiri dan ID lebih besar di subtree kanan. Penelusuran **inorder** dipakai saat menampilkan semua musik sehingga output otomatis terurut berdasarkan ID.

Saat menghapus node dengan dua anak, program memindahkan **node suksesor inorder** (bukan menyalin isi `Musik`). Ini penting karena relasi artis/album/genre/playlist menyimpan `Musik*`, sehingga alamat data musik lain tidak berubah dan relasinya tetap valid.

### Relasi Antar-Entitas

Relasi musik disimpan sebagai linked list kedua di dalam setiap node artis/album/genre/playlist:

```cpp
struct NodeRelasiMusik {
    Musik* musik;          // menunjuk ke node musik pada ListMusik
    NodeRelasiMusik* next;
};
```

Dengan demikian, relasi bersifat **many-to-many** dan hanya disimpan satu arah (dari artis/album/genre/playlist menuju musik). Untuk menampilkan relasi sebuah musik, program menelusuri keempat list dan mencari node yang memiliki pointer ke musik tersebut.

### Playback

Saat pengguna memutar musik, program membentuk `ListPlayback` sementara dari relasi musik milik playlist/artis/album/genre yang dipilih:

```cpp
struct NodePlayback {
    Musik* musik;
    NodePlayback* prev;
    NodePlayback* next;
};
```

Karena berupa doubly linked list, perpindahan ke musik sebelumnya dan berikutnya berjalan **O(1)**. List ini hanya berisi pointer ke data musik dan dihapus kembali setelah sesi pemutaran selesai; data musik aslinya tidak ikut terhapus.

### Stack Riwayat Pemutaran

Setiap kali sebuah musik mulai diputar (musik pertama, musik selanjutnya, atau musik sebelumnya), ID musik tersebut didorong ke `StackHistory`:

```cpp
struct NodeHistory {
    std::string idMusik;
    NodeHistory* next;
};
```

`StackHistory` bekerja dengan prinsip **LIFO (Last In, First Out)** dan hanya menyimpan pointer `top`. Menu **5. Lihat riwayat pemutaran** mengambil riwayat terbaru dengan `popHistory`, lalu mencari ID tersebut di BST `ListMusik` untuk menampilkan data musiknya. Karena riwayat yang sudah dilihat di-pop dari stack, riwayat tersebut tidak ditampilkan lagi pada kesempatan berikutnya. Jika musik pada riwayat sudah dihapus dari koleksi, program tetap menampilkan ID musiknya beserta informasi bahwa musik sudah dihapus. Seluruh node riwayat dibersihkan saat program keluar.

Operasi utama pada setiap ADT mengikuti pola yang sama: `buatListX`, `hitungTotalX`, `kosongX`, `cariX`, `tambahX`, `hapusX`, `tampilkanSemuaX`, serta `tambahXMusik`, `hapusXMusik`, `hapusSemuaXMusik`, dan `tampilkanSemuaXMusik` untuk relasinya. Khusus `StackHistory`, operasinya adalah `buatStackHistory`, `kosongHistory`, `pushHistory`, `popHistory`, dan `hapusSemuaHistory`.

Kompleksitas operasi:
- Pencarian musik pada BST: **O(h)**, rata-rata **O(log n)** dan terburuk **O(n)** karena BST tidak diseimbangkan otomatis (`h` = tinggi tree).
- Penambahan dan penghapusan musik: **O(h)**, ditambah **O(m)** untuk membersihkan `m` relasi saat menghapus.
- Menampilkan semua musik: **O(n)** (inorder).
- Operasi pada linked list artis/album/genre/playlist: **O(n)** untuk pencarian dan penambahan.
- Navigasi playback: **O(1)**.
- Operasi stack riwayat (`push`, `pop`, `hapusSemuaHistory`): **O(1)** per elemen.
- Menampilkan riwayat: **O(k·h)** untuk `k` riwayat yang ditampilkan, karena setiap ID dicari di BST.

## Struktur Project

```
soundbranch/
├── CMakeLists.txt
├── README.md
├── LICENSE
└── src/
    ├── main.cpp                     # entry point + menu utama
    ├── abstract-data-type/
    │   ├── __common__/
    │   │   └── node-relasi-musik.hpp
    │   ├── list-musik/              # BST musik
    │   ├── list-artis/              # singly linked list + relasi musik
    │   ├── list-album/
    │   ├── list-genre/
    │   ├── list-playlist/
    │   ├── list-playback/           # doubly linked list untuk sesi pemutaran
    │   └── stack-history/           # stack riwayat pemutaran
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
        ├── view-playlist/
        └── view-playback/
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
============================
        SOUNDBRANCH
============================


======== MENU UTAMA ========

1. Kelola musik
2. Kelola artis
3. Kelola album
4. Kelola genre
5. Kelola playlist
6. Putar musik
0. Keluar

? Pilih menu
>
```

Submenu kelola menyediakan opsi tambah, tampilkan, cari, update, hapus, dan (kecuali musik) tambah/hapus relasi musik. Menu **Putar musik** menyediakan pilihan memutar berdasarkan playlist, artis, album, atau genre, opsi **5. Lihat riwayat pemutaran**, serta opsi memutar musik selanjutnya/sebelumnya saat musik sedang diputar. Data musik ditampilkan dengan durasi dalam format `menit detik`.

### Alur penggunaan yang disarankan

1. Tambahkan **artis** terlebih dahulu.
2. Tambahkan **album** dan isi ID artis yang sudah dibuat.
3. Tambahkan **musik**.
4. Tambahkan **genre** dan **playlist**.
5. Gunakan menu **Tambah relasi** untuk menghubungkan musik dengan artis, album, genre, atau playlist.
6. Gunakan **Tampilkan semua musik** untuk melihat data musik terurut berdasarkan ID beserta seluruh relasinya.
7. Gunakan **Putar musik** untuk memutar koleksi berdasarkan playlist, artis, album, atau genre.
8. Gunakan **5. Lihat riwayat pemutaran** pada menu Putar musik untuk melihat riwayat musik yang pernah diputar, mulai dari yang terbaru.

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
- BST musik tidak diseimbangkan otomatis, sehingga performa terburuk dapat menjadi **O(n)** jika ID dimasukkan dalam urutan yang sudah terurut.
- Artis, album, genre, atau playlist yang masih memiliki relasi musik tidak dapat dihapus. Hapus relasinya terlebih dahulu.
- Menghapus artis tidak otomatis menghapus album yang mereferensikannya, jadi hapus album terkait lebih dulu.
- Riwayat pemutaran hanya menyimpan ID musik di stack. Melihat riwayat akan mengeluarkan (pop) riwayat tersebut dari stack, dan seluruh riwayat hilang saat program ditutup.

## Lisensi

Project ini menggunakan [MIT License](LICENSE).