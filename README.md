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
│   ├── kosong/                # Jurnal kosong
│   ├── rusak-*/               # Data tidak valid untuk menguji LOAD
│   ├── urutan-acak/           # Jurnal contoh dengan urutan baris acak
│   └── terenkripsi/           # Jurnal contoh hasil SAVE_ENCRYPTED (B06)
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
| F00  | Rencana Implementasi                 | Sebagian | Driver semua ADT sudah ada; laporan belum |
| F01  | Inisialisasi                         | Selesai  | |
| F02  | Manajemen Halaman                    | Selesai  | |
| F03  | Hierarki Halaman                     | Selesai  | |
| F04  | Pemindahan dan Penghapusan Halaman   | Selesai  | |
| F05  | Blok Teks dan Checklist              | Selesai  | |
| F06  | Link dan Backlink                    | Selesai  | |
| F07  | Tag                                  | Selesai  | |
| F08  | Pencarian dan Pengurutan Halaman     | Selesai  | |
| F09  | Save dan Load                        | Selesai  | |
| F10  | Perintah Umum                        | Selesai  | |
| B01  | Git Best Practice                    | Selesai  | Semua perubahan lewat Pull Request |
| B02  | Keyword Analysis                     | Selesai  | |
| B03  | Advanced Search                      | Selesai  | |
| B04  | Undo/Redo Perubahan Blok             | Selesai  | |
| B05  | Jalur Referensi Terpendek            | Selesai  | |
| B06  | Data Security                        | Selesai  | Lihat bagian Data Security |
| B07  | Kreativitas (TUI)                    | Selesai  | Lihat bagian Fitur Kreativitas |
| B08  | Kreativitas (Fitur Interaktif)       | Belum    | |

## Data Security (B06)

`SAVE_ENCRYPTED;` dan `LOAD_ENCRYPTED;` meminta folder lalu kunci. Keenam file konfigurasi disimpan dengan akhiran `.enc` (misalnya `pages.csv.enc`), dan kunci tidak ikut disimpan.

- **Algoritma**: XOR per byte dengan kunci berulang (*repeating-key XOR*). Byte ke-`i` sebuah file di-XOR dengan karakter kunci ke-`i mod panjang kunci`, dan posisi kunci diulang dari awal untuk setiap file. Karena `(x XOR k) XOR k = x`, operasi yang sama dipakai untuk enkripsi dan dekripsi.
- **Penyimpanan**: isi CSV ditulis lewat `CsvWriter` (`io/csv`) yang mengenkripsi setiap byte sebelum `fputc`, sehingga format CSV sama persis dengan `SAVE` biasa.
- **Pemuatan**: dekripsi dipasang sebagai decoder pada mesin karakter (`charMachineSetDecoder`), sehingga file didekripsi per karakter saat dibaca tanpa membuat file sementara. Setelah itu validasinya sama dengan `LOAD`.
- **Folder terpisah**: `SAVE_ENCRYPTED` menolak folder yang berisi `workspace.csv`, dan `SAVE` menolak folder yang berisi `workspace.csv.enc`.
- **Kunci salah**: hasil dekripsi tidak lolos validasi CSV, sehingga pemuatan gagal dan jurnal saat ini tetap dipakai.
- **Batasan**: XOR berulang bukan enkripsi yang kuat. Algoritma ini cukup untuk mencegah file dibaca langsung, tetapi kunci yang merupakan pengulangan kunci asli (misalnya `abcabc` untuk `abc`) menghasilkan aliran kunci yang sama.

Contoh: muat `sample-data/terenkripsi` dengan kunci `KunciFrod2026`.

## Fitur Kreativitas

### B07: TUI

- **Banner beranimasi**: logo NangorNotes muncul baris demi baris saat program dibuka.
- **Warna**: prompt `>>>`, judul, pesan sukses, dan pesan galat diberi warna ANSI agar mudah dibedakan.
- **HELP terkelompok**: daftar perintah ditampilkan per kategori (Halaman, Blok, Link, Tag, Pencarian dan Analisis, Penyimpanan, Umum) di dalam kotak.
- **MENU**: navigasi dengan angka. Ketik `MENU;`, pilih nomor kategori, lalu pilih nomor perintah, dan perintah tersebut langsung dijalankan. `0` untuk kembali atau keluar dari menu.
- **Penanda perubahan**: tanda `*` muncul sebelum `>>>` selama ada perubahan yang belum disimpan, dan hilang setelah `SAVE`.

## Sample Data

| Folder | Isi | Hasil saat dimuat |
| ------ | --- | ----------------- |
| `jurnal` | 3 halaman, 3 blok, 2 tag, 2 link, dan 3 relasi halaman–tag | Berhasil |
| `kosong` | Jurnal kosong yang valid untuk memulai aplikasi | Berhasil, jurnal kosong |
| `rusak-parent` | Sama dengan `jurnal`, tetapi parent P2 adalah P9 yang tidak ada | Gagal: parent tidak ditemukan |
| `rusak-tidak-lengkap` | Sama dengan `jurnal`, tetapi tanpa `blocks.csv` | Gagal: file tidak ditemukan |
| `rusak-posisi` | Sama dengan `jurnal`, tetapi posisi blok P3 melompat dari 1 ke 3 | Gagal: posisi tidak berurutan |
| `rusak-tag` | Sama dengan `jurnal`, tetapi P2 memakai tag T7 yang tidak ada | Gagal: tag tidak ditemukan |
| `urutan-acak` | Isi sama dengan `jurnal`, tetapi baris CSV diacak | Berhasil, hasil sama dengan `jurnal` |
| `terenkripsi` | Isi `jurnal` dalam bentuk `.enc`, dimuat dengan `LOAD_ENCRYPTED` dan kunci `KunciFrod2026` | Berhasil dengan kunci benar, gagal dengan kunci salah |

Folder `rusak-*` dan `urutan-acak` dipakai sebagai Data Test 3 sampai 7 pada laporan.
