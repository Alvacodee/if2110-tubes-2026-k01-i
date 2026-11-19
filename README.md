# Tugas Besar IF2110 AP2 2026/2027 (K01-I) "NangorNotes"

NangorNotes adalah aplikasi jurnal digital berbasis terminal (terinspirasi dari Notion) yang ditulis dalam bahasa C. Pengguna dapat menyusun halaman dan subhalaman, mengisi catatan dan checklist, menautkan halaman, serta mengelompokkan halaman dengan tag.

## Anggota Kelompok

| NIM      | Nama                         |
| -------- | ---------------------------- |
| 13524118 | Dylan Gregory Tondang        |
| 13524124 | Zahran Alvan Putra Winarko   |
| 13525013 | Samantha Michelle S. Silaban |
| 13525049 | Hugo Daniel J Napitupulu     |
| 13525091 | Muhammad Fauzi Muharam       |
| 13525133 | Chatima Anandakhorita        |

Asisten pembimbing: **Haegen Quinston** (13523109).

## Kompilasi dan Menjalankan

Prasyarat: `gcc`/`cc` dan `make` di Linux/WSL.

```sh
make          # kompilasi ke bin/nangornotes
make run      # kompilasi lalu jalankan
make clean    # hapus build/ dan bin/
make help     # daftar target
```

Saat dijalankan, program meminta folder konfigurasi, misalnya `sample-data/jurnal;` atau `sample-data/kosong;`. Path relatif terhadap working directory.

## Menjalankan Driver ADT

```sh
make run-driver DRIVER=drivers/adt_driver.c
```

Penjelasan lengkap ada di [drivers/README.md](drivers/README.md).

## Struktur Folder

```text
.
├── Makefile
├── README.md
├── header/                    # Seluruh file header (.h)
│   ├── utils/
│   │   └── str.h              # Operasi string (pengganti string.h)
│   ├── adt/                   # ADT murni, tidak mengenal domain jurnal
│   │   ├── id.h               # ADT Sederhana: ID P/B/T
│   │   ├── mesin_karakter.h
│   │   ├── mesin_kata.h
│   │   ├── list_berkait.h     # F05
│   │   ├── tree.h             # F02–F04
│   │   ├── graph.h            # F06, B05
│   │   ├── multilist.h        # F07
│   │   ├── stack.h            # B04
│   │   ├── queue.h            # B05
│   │   └── trie.h             # B03
│   ├── core/                  # Logika domain, tanpa printf, mengembalikan status
│   │   ├── status.h           # Kode status bersama
│   │   ├── journal.h          # Agregat seluruh store + counter ID + dirty flag
│   │   ├── page.h
│   │   ├── block.h
│   │   ├── link.h
│   │   ├── tag.h
│   │   ├── history.h          # B04
│   │   └── keyword.h          # B02
│   ├── io/                    # Masukan pengguna dan file
│   │   ├── input.h
│   │   ├── csv.h
│   │   ├── storage.h
│   │   └── cipher.h           # B06
│   └── fitur/                 # Handler perintah (satu file per kelompok fitur)
│       ├── command.h          # Dispatcher
│       ├── cmd_system.h       # F01, F10
│       ├── cmd_page.h         # F02–F04
│       ├── cmd_block.h        # F05
│       ├── cmd_link.h         # F06, B05
│       ├── cmd_tag.h          # F07
│       ├── cmd_search.h       # F08
│       ├── cmd_storage.h      # F09, B06
│       ├── cmd_history.h      # B04
│       ├── cmd_keyword.h      # B02
│       ├── cmd_prefix.h       # B03
│       ├── tui.h              # B07
│       └── cmd_dashboard.h    # B08
├── src/                       # Seluruh implementasi (.c), subfolder sama dengan header/
│   ├── main.c                 # Satu-satunya entry point
│   ├── utils/
│   ├── adt/
│   ├── core/
│   ├── io/
│   └── fitur/
├── drivers/                   # Driver pengujian, satu per ADT (<adt>_driver.c)
├── sample-data/
│   ├── jurnal/                # 3 halaman, 3 blok, 2 tag, 2 link
│   └── kosong/                # Jurnal kosong
└── doc/                       # Laporan IF2110_LaporanTB_K01-I.pdf
```

Header berada di `header/` dan implementasinya di `src/` dengan subfolder serta nama file yang sama (contoh: `header/adt/tree.h` -> `src/adt/tree.c`). Semua `#include` ditulis relatif terhadap `header/`, misalnya `#include "header/core/page.h"`.

### Aturan Dependensi

```text
utils  ←  adt  ←  core  ←  io / fitur  ←  main.c
```

- `adt/` tidak boleh meng-include `core/`, `io/`, atau `fitur/`.
- Modul `core/` tidak saling meng-include (kecuali `journal.h` yang mengagregasi). Relasi antar-entitas (blok, link, tag) disimpan di store masing-masing dengan kunci ID halaman.
- Hanya `fitur/` yang mencetak output dan mengorkestrasi beberapa modul `core/` (contoh: cascade PAGEDELETE).

## Pembagian Tugas

| Paket | PIC | ADT + Driver                 | Fitur Wajib   | Bonus                          |
| ----- | --- | ---------------------------- | ------------- | ------------------------------ |
| WP1   | Zahran | Mesin Karakter, Mesin Kata, ADT Sederhana | F00, F01, F10 | B07 (TUI)          |
| WP2   | Dylan | Tree                         | F02, F03, F04 | —                              |
| WP3   | Hugo | List Berkait, Stack          | F05           | B04                            |
| WP4   | Chatima | Graph, Queue                 | F06           | B05, B02, B08 (Dashboard)      |
| WP5   | Fauzi | Multilist, Trie              | F07           | B03                            |
| WP6   | Samantha | —                            | F08, F09      | B06                            |

B01 (Git Best Practice) menjadi tanggung jawab bersama.

## Status Fitur

| Kode | Fitur                                | Status   | Keterangan |
| ---- | ------------------------------------ | -------- | ---------- |
| F00  | Rencana Implementasi                 | Sebagian | Driver multilist, stack, dan trie serta laporan belum ada |
| F01  | Inisialisasi                         | Sebagian | Jurnal bertag menunggu F07 |
| F02  | Manajemen Halaman                    | Selesai  | Tag di PAGEVIEW tampil setelah F07 |
| F03  | Hierarki Halaman                     | Selesai  | |
| F04  | Pemindahan dan Penghapusan Halaman   | Selesai  | |
| F05  | Blok Teks dan Checklist              | Selesai  | |
| F06  | Link dan Backlink                    | Selesai  | |
| F07  | Tag                                  | Belum    | |
| F08  | Pencarian dan Pengurutan Halaman     | Selesai  | |
| F09  | Save dan Load                        | Sebagian | Tag menunggu F07 |
| F10  | Perintah Umum                        | Selesai  | |
| B01  | Git Best Practice                    | Selesai  | Semua perubahan lewat Pull Request |
| B02  | Keyword Analysis                     | Selesai  | |
| B03  | Advanced Search                      | Belum    | |
| B04  | Undo/Redo Perubahan Blok             | Belum    | |
| B05  | Jalur Referensi Terpendek            | Selesai  | |
| B06  | Data Security                        | Belum    | |
| B07  | Kreativitas (TUI)                    | Selesai  | Lihat bagian Fitur Kreativitas |
| B08  | Kreativitas (Fitur Interaktif)       | Belum    | |

## Fitur Kreativitas

### B07: TUI

- **Banner beranimasi**: logo NangorNotes muncul baris demi baris saat program dibuka.
- **Warna**: prompt `>>>`, judul, pesan sukses, dan pesan galat diberi warna ANSI agar mudah dibedakan.
- **HELP terkelompok**: daftar perintah ditampilkan per kategori (Halaman, Blok, Link, Tag, Pencarian dan Analisis, Penyimpanan, Umum) di dalam kotak.
- **MENU**: navigasi dengan angka. Ketik `MENU;`, pilih nomor kategori, lalu pilih nomor perintah, dan perintah tersebut langsung dijalankan. `0` untuk kembali atau keluar dari menu.
- **Penanda perubahan**: tanda `*` muncul sebelum `>>>` selama ada perubahan yang belum disimpan, dan hilang setelah `SAVE`.

## Sample Data

- **sample-data/jurnal:** 3 halaman, 3 blok, 2 tag, 2 link, dan 3 relasi halaman–tag.
- **sample-data/kosong:** jurnal kosong yang valid untuk memulai aplikasi.
