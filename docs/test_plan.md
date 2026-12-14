# Test Plan dan Bukti Pengujian — Tahap 10

> **Kelompok:** K01 — Pengelolaan Data Penerima Beasiswa
> **Lingkup:** pengujian fungsional dan algoritma untuk modul yang sudah ada (tahap 03–05 dan 09).
> **Status hasil:** 214 assert **PASS**, 0 **FAIL**; pengujian M1/M2/formula/status **NOT RUN** karena tahap 06–08 belum diimplementasikan.
> **Sifat data:** sintetis, 30 record, seed 42. Hasil bukan bukti empiris/kebijakan resmi.

## 1. Lingkungan dan build bersih

| Item | Nilai |
|---|---|
| Compiler | `g++` (C++17) |
| Flag | `-std=c++17 -Wall -Wextra -pedantic` |
| Sanitizer (test dataset) | `-fsanitize=address,undefined -fno-omit-frame-pointer -g` |
| Working dir | root repository |
| Log build | `docs/stage10_build.log` |

Build bersih dijalankan ulang untuk empat binary uji. Hasil aktual: **PASS** (`BUILD_EXIT=0`, log hanya berisi `BUILD OK`, tanpa warning/error).

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_linked_list.cpp -o test_linked_list
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/ranking.cpp src/search.cpp tools/test_algorithms.cpp -o test_algorithms
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp tools/test_stack_filehandling.cpp -o test_stack_filehandling
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_stage10.cpp -o test_stage10
```

## 2. Ringkasan hasil per suite

| Suite | Log | Hasil aktual |
|---|---|---|
| Linked list, CRUD, load/error | `docs/stage10_test_linked_list.log` | 79 PASS, 0 FAIL |
| Sorting, searching, ranking | `docs/stage10_test_algorithms.log` | 34 PASS, 0 FAIL |
| Stack, riwayat, save/load CSV | `docs/stage10_test_stack.log` | 78 PASS, 0 FAIL |
| Dataset, batas, tie (baru) | `docs/stage10_test_dataset.log` | 23 PASS, 0 FAIL |
| Dataset + ASan/UBSan/leak | `docs/stage10_asan_dataset.log` | 23 PASS, 0 FAIL, tanpa leak/UB |
| **Total assert dijalankan** | — | **214 PASS, 0 FAIL** |

## 3. Test plan dan hasil

Kolom **Status** hanya berisi `PASS` bila perintah benar-benar dijalankan. `NOT RUN` dipakai untuk modul yang belum ada.

### 3.1 Build dan dataset

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| T10-01 | Clean build semua binary uji | Source tahap 03–05, 09 | Empat perintah build pada Bagian 1 | Exit 0, tanpa warning | Exit 0, log `BUILD OK` | PASS |
| T10-02 | Dataset tepat 30 record | File dataset ada | `data/dataset_synthetic.csv` | 30 record termuat | `recordsLoaded=30` | PASS |
| T10-03 | ID unik dan lengkap | Dataset termuat | ID seluruh node | ID 1..30 masing-masing sekali | Unik dan lengkap | PASS |
| T10-04 | Nama dan wilayah sah | Dataset termuat | `nama`, `wilayah` | `Calon-01..30`; `REGION_01..06` | Sesuai | PASS |
| T10-05 | Distribusi frekuensi wilayah | Dataset termuat | `wilayah` | 9/7/5/4/3/2 | Sesuai | PASS |
| T10-06 | Pendapatan non-negatif | Dataset termuat | `pendapatan_per_kapita` | Semua `>= 0` | Sesuai | PASS |
| T10-07 | Tanggungan mencakup 0..7 | Dataset termuat | `tanggungan` | 0..7 terwakili | Sesuai | PASS |
| T10-08 | IPK pada 0..4 termasuk batas | Dataset termuat | `ipk` | Semua `0..4`; ada 0.00 dan 4.00 | Sesuai | PASS |
| T10-09 | Seluruh kategori dikenal | Dataset termuat | 7 kolom kategori | Semua nilai dalam daftar sah | Sesuai | PASS |
| T10-10 | Seluruh kategori terwakili | Dataset termuat | 7 kolom kategori | Setiap kategori muncul >= 1 | Sesuai | PASS |
| T10-11 | Metadata sintetis | Dataset termuat | `data_origin`, `seed` | `SYNTHETIC`, `42` | Sesuai | PASS |
| T10-12 | Enam pita pendapatan terwakili | Dataset termuat | `pendapatan_per_kapita` | 6 pita masing-masing >= 1 | Sesuai | PASS |
| T10-13 | Nilai batas pita ID 1..10 | Dataset termuat | ID 1..10 | `500000..4000001` persis | Sesuai | PASS |
| T10-14 | Pasangan tie sintetis | Dataset termuat | ID 11 dan 12 | Indikator identik, identitas beda | Sesuai | PASS |
| T10-15 | Relasi antarvariabel sintetis | Dataset termuat | Dokumentasi `docs/data_dictionary.md` | Hanya invariant struktural yang dapat diuji (tie + distribusi); korelasi tidak diuji kausalitas | Sesuai; bukan klaim empiris | PASS (terbatas) |

### 3.2 CRUD, pointer, linked list, validasi load

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| T10-16 | List kosong | — | Operasi pada list kosong | `empty`, `count=0`, `head=nullptr`, display pesan | Sesuai | PASS |
| T10-17 | Insert head/tengah/akhir + traversal | List valid | `insert`, `insertAt` | Urutan node sesuai | Sesuai | PASS |
| T10-18 | Insert ID duplikat/ID 0 | List valid | ID duplikat, ID 0 | Ditolak | Ditolak | PASS |
| T10-19 | Update ditemukan/tidak/duplikat | List valid | `updateById` | Berhasil hanya untuk ID ada dan tidak duplikat | Sesuai | PASS |
| T10-20 | Delete head/tengah/tail/semua | List valid | `removeById` | Struktur dan count konsisten | Sesuai | PASS |
| T10-21 | Clear dan move semantics | List valid | `clear`, move | Tidak ada double free; source kosong | Sesuai; ASan tahap 04 bersih | PASS |
| T10-22 | Load dataset utama | File ada | 30 record | 30 termuat, status awal `VALID` | Sesuai | PASS |
| T10-23 | File rusak (nilai di luar rentang) | Fixture ada | `malformed_row.csv` | Gagal di baris 4, target tidak berubah | Sesuai | PASS |
| T10-24 | ID duplikat | Fixture ada | `duplicate_id.csv` | Gagal di baris 3, target tidak berubah | Sesuai | PASS |
| T10-25 | File tidak ditemukan | — | Path tidak ada | Gagal, target tidak berubah | Sesuai | PASS |
| T10-26 | Kutip CSV rusak | File sementara | Kutip tidak ditutup | Gagal di baris 2, target tidak berubah | Sesuai | PASS |
| T10-27 | Kategori tak dikenal | File sementara | `kondisi_rumah=RUMAH_ASAL` | Gagal di baris 2, target tidak berubah | Sesuai | PASS |

### 3.3 Sorting, searching, ranking

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| T10-28 | Comparator dan tie-break | — | Skor akhir/M1/ID | Skor turun, lalu E, lalu ID menaik | Sesuai | PASS |
| T10-29 | Toleransi floating point | — | Selisih <= / > `1e-9` | Tie bila <= epsilon | Sesuai | PASS |
| T10-30 | Selection Sort kasus dasar | — | Kosong, satu, terbalik | Kosong/satu tetap; terbalik jadi menurun | Sesuai | PASS |
| T10-31 | Selection Sort banyak tie | — | 6 record dengan tie | Urutan sesuai aturan; deterministik | Sesuai | PASS |
| T10-32 | Ranking hanya VALID | List campuran | VALID/INVALID/INCOMPLETE | Hanya VALID diranking | Sesuai | PASS |
| T10-33 | Ranking dataset tanpa skor | Dataset termuat | 30 record, skor default | Tie default memakai ID menaik | Sesuai (1 di depan, 30 di belakang) | PASS |
| T10-34 | Linear Search ID | List valid | Ada/tidak ada/head/tail/kosong | Hasil tepat | Sesuai | PASS |
| T10-35 | Linear Search wilayah | List valid | Wilayah ada/tidak/kosong | Semua kecocokan / kosong | Sesuai | PASS |

### 3.4 Stack, riwayat, save/load

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| T10-36 | Operasi Stack LIFO | — | push/pop/peek | Urutan LIFO; peek tidak menghapus | Sesuai | PASS |
| T10-37 | Overflow/underflow | Kapasitas 100 | Push 100 + 1; pop kosong | Overflow/underflow ditolak | Sesuai | PASS |
| T10-38 | Riwayat/undo ADD/UPDATE/DELETE | List valid | Tiga aksi + snapshot | Undo urut terbalik mengembalikan state | Sesuai | PASS |
| T10-39 | Round-trip save/load 30 record | Dataset termuat | Save lalu load | Isi dan urutan ID identik | Sesuai | PASS |
| T10-40 | Save list kosong | List kosong | Save | File header saja, 0 record | Sesuai | PASS |
| T10-41 | Load file hanya header | File header saja | Load | Ditolak, error baris 2 | Sesuai | PASS |
| T10-42 | Escaping koma/kutip | List valid | Nama `Calon, "Spesial"` | Round-trip utuh | Sesuai | PASS |
| T10-43 | Error tulis | — | Path direktori tidak ada | Gagal dengan pesan error | Sesuai | PASS |

### 3.5 M1/M2, formula akhir, status, menu

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| T10-44 | Skor indikator M1-Ekonomi | Implementasi M1 | 30 record + rubrik E | Skor tiap indikator + agregasi E | Belum ada modul M1 | **NOT RUN — BLOCKED (tahap 06)** |
| T10-45 | Skor indikator M2-Prestasi | Implementasi M2 | Rubrik P | Skor P + agregasi | Belum ada modul P | **NOT RUN — BLOCKED (tahap 07)** |
| T10-46 | Skor indikator M2-Pemerataan | Implementasi M2 | Frekuensi wilayah + rubrik R | Kuantil wilayah + agregasi R | Belum ada modul R | **NOT RUN — BLOCKED (tahap 07)** |
| T10-47 | Formula akhir `S=0.50E+0.30P+0.20R` | M1/M2 terintegrasi | E, P, R valid | S dihitung, tampil 2 desimal | Belum ada integrasi | **NOT RUN — BLOCKED (tahap 08)** |
| T10-48 | Data tidak lengkap | Klasifikasi status | `TIDAK_DIKETAHUI`/kosong | `DATA_INCOMPLETE`, tidak diranking | Klasifikasi belum ada; loader menolak nilai tak dikenal | **NOT RUN — BLOCKED (tahap 06–08)** |
| T10-49 | Data tidak valid | Klasifikasi status | Nilai di luar rentang | `INVALID`, tidak diranking | Loader menolak file, belum ada status per record | **NOT RUN — BLOCKED (tahap 06–08)** |
| T10-50 | Klasifikasi batas rubrik | Implementasi rubrik | Nilai batas pita | Skor sesuai rubrik eksplisit | Belum ada modul skor | **NOT RUN — BLOCKED (tahap 06–07)** |
| T10-51 | Integrasi menu + riwayat | Menu aplikasi | Alur add/update/delete/load/save | Menu memakai Stack riwayat | Menu belum ada | **NOT RUN — BLOCKED (tahap 08)** |
| T10-52 | Paritas web vs C++ | Folder `web/` | Test vector sama | Hasil M1/M2/S/urutan sama | Folder `web/` belum ada | **NOT APPLICABLE (tahap 12)** |

## 4. Kesimpulan

- Seluruh modul yang sudah diimplementasikan (CRUD/pointer/linked list, sorting, searching, stack, save/load, validasi file, dataset) diuji dan **PASS** dengan bukti log.
- Pengujian M1/M2, formula akhir, klasifikasi `DATA_INCOMPLETE`/`INVALID`, dan integrasi menu **belum dapat dijalankan** karena tahap 06, 07, dan 08 belum dikerjakan. Item tersebut dicatat `NOT RUN — BLOCKED`, bukan `PASS`.
- Tidak ada formula/bobot yang diubah pada tahap ini.
- Defect yang ditemukan pada sesi ini hanya ada di test driver baru (logika pita terbuka), sudah diperbaiki sebelum hasil akhir; tidak ada defect aplikasi yang tersisa dari suite yang dijalankan.

## 5. Cara mereproduksi

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_linked_list.cpp -o test_linked_list
./test_linked_list
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/ranking.cpp src/search.cpp tools/test_algorithms.cpp -o test_algorithms
./test_algorithms
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp tools/test_stack_filehandling.cpp -o test_stack_filehandling
./test_stack_filehandling
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_stage10.cpp -o test_stage10
./test_stage10
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_stage10.cpp -o test_stage10_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./test_stage10_asan
```
