# Pointer, Linked List, dan CRUD — Tahap 04

> **Lingkup:** implementasi `Candidate`, `Node`, singly linked list manual, operasi CRUD, dan pemuatan CSV 30 record. Belum termasuk menu aplikasi, formula skor, sorting/ranking, atau Stack.
>
> **Status bukti:** build normal `PASS`, test normal `79 PASS / 0 FAIL`, build ASan/UBSan `PASS`, test ASan/UBSan `79 PASS / 0 FAIL`.

## 1. File implementasi

| File | Isi |
|---|---|
| `src/candidate.h` | `Candidate`, `Status`, `statusToString` |
| `src/linked_list.h` | `Node`, deklarasi `LinkedList` |
| `src/linked_list.cpp` | insert, insertAt, update, delete, traversal, clear, destructor, move |
| `src/csv_loader.h` | `LoadResult`, deklarasi loader |
| `src/csv_loader.cpp` | parser CSV, validasi field, pemuatan transaksional |
| `tools/test_linked_list.cpp` | test driver manual tanpa framework eksternal |
| `data/fixtures/malformed_row.csv` | baris ke-4 gagal validasi IPK |
| `data/fixtures/duplicate_id.csv` | baris ke-3 berisi ID duplikat |

## 2. Struktur data dan pointer

```text
LinkedList
  head_ ──► Node(id=1) ──► Node(id=2) ──► Node(id=3) ──► nullptr
             data          data          data
             next          next          next

count_ = 3
```

`Node` menyimpan satu `Candidate` dan pointer `next`. Setiap node dialokasikan terpisah dengan `new`; karena itu alamat node tidak harus berurutan di memori. Relasi antar-node dibentuk oleh nilai alamat yang disimpan di `next`, bukan oleh posisi fisik.

- `head_` adalah pointer pemilik simpul pertama. Jika list kosong, `head_ == nullptr`.
- `nullptr` menandai akhir list dan tidak boleh didereference.
- `&objek` menghasilkan alamat objek; `*pointer` mengakses objek yang ditunjuk; `pointer->field` adalah singkatan dari `(*pointer).field`.
- `LinkedList` memiliki node yang dialokasikan dan bertanggung jawab menghapusnya melalui `clear()` dan destructor.
- Copy constructor dan copy assignment dinonaktifkan untuk mencegah dua owner menghapus node yang sama. Move constructor dan move assignment memindahkan `head_` dan `count_`, lalu mengosongkan sumber.

### Invariant yang dijaga

1. `head_ == nullptr` jika dan hanya jika `count_ == 0`.
2. `count_` sama dengan jumlah node yang dapat dicapai dari `head_`.
3. Setiap `next` menunjuk node berikutnya atau `nullptr`; tidak ada siklus.
4. ID setiap node positif dan unik di dalam list.
5. Node hanya dihapus oleh pemilik list; setelah `delete`, pointer tidak dipakai lagi.
6. Operasi insert, update, dan remove memeriksa `nullptr` sebelum dereference.

## 3. Operasi dan kompleksitas

| Operasi | Perilaku | Kompleksitas waktu | Kompleksitas ruang |
|---|---|---:|---:|
| `insert` | Tambah node di akhir; tolak ID <= 0 dan duplikat | `O(n)` karena traversal ke ekor | `O(1)` per node |
| `insertAt(0, ...)` | Tambah di awal, memperbarui `head_` | `O(1)` | `O(1)` |
| `insertAt(pos, ...)` | Tambah di tengah/akhir; posisi divalidasi | `O(n)` | `O(1)` |
| `findById` | Traversal linear sampai ID ditemukan | `O(n)` | `O(1)` |
| `idExists` | Memakai `findById` | `O(n)` | `O(1)` |
| `updateById` | Cari node lalu ganti `data`; tolak ID baru yang duplikat | `O(n)` | `O(1)` |
| `removeById` | Cari node, sambungkan ulang `next`, hapus node | `O(n)` | `O(1)` |
| `display` | Traversal dan cetak seluruh node | `O(n)` | `O(1)` tambahan |
| `count` | Mengembalikan `count_` | `O(1)` | `O(1)` |
| `clear` | Hapus semua node satu per satu | `O(n)` | `O(1)` |
| destructor | Memanggil `clear` | `O(n)` | `O(1)` |
| `loadCandidatesFromCsv` | Parse `n` baris, cek duplikat, bangun list sementara | `O(n²)` untuk `n = 30` karena pencarian duplikat dan insert ekor berulang | `O(n)` |

## 4. Detail CRUD

### Create

`insert` dan `insertAt` menolak ID nol/negatif dan ID yang sudah ada. Alokasi memakai `new (std::nothrow)`; jika alokasi gagal, operasi mengembalikan `false` tanpa mengubah list. Node baru disambungkan setelah semua validasi berhasil.

### Read

`findById` mengembalikan pointer node atau `nullptr`. `display` melakukan traversal dari `head_`, mencetak field utama, dan berhenti saat `next == nullptr`. `count` dan `empty` memakai metadata `count_`.

### Update

`updateById` mencari node berdasarkan ID lama. Penggantian data hanya dilakukan jika node ditemukan dan ID baru tidak bentrok dengan node lain. ID yang sama dengan ID lama tetap diterima.

### Delete

`removeById` menangani tiga kasus:

1. **Head:** `head_` dipindahkan ke `head_->next`.
2. **Tengah:** `previous->next` diarahkan ke `current->next`.
3. **Tail:** `previous->next` diatur menjadi `nullptr`.

Node yang dilepas dihapus tepat satu kali, lalu `count_` dikurangi. Jika ID tidak ditemukan, list tidak berubah.

## 5. Pemuatan CSV dan validasi

Loader membaca header tetap:

```text
id,nama,wilayah,pendapatan_per_kapita,tanggungan,kondisi_rumah,aset,bantuan_sosial,ipk,prestasi,kontribusi,generasi_pertama,belum_pernah_beasiswa,data_origin,seed
```

Validasi yang diterapkan:

- Tepat 15 field per baris; baris kosong ditolak.
- ID bilangan bulat positif, unik, dan masuk rentang `int`.
- `nama` dan `wilayah` tidak kosong.
- `pendapatan_per_kapita >= 0`; `tanggungan >= 0`.
- `ipk` berupa bilangan hingga 2 desimal pada data, berada pada `0.0..4.0`, dan finite.
- Kategori harus salah satu nilai yang dikenal untuk `kondisi_rumah`, `aset`, `bantuan_sosial`, `prestasi`, `kontribusi`, `generasi_pertama`, dan `belum_pernah_beasiswa`.
- `data_origin` harus `SYNTHETIC`; `seed` bilangan bulat tidak negatif.
- Nilai `BELUM_PERNAH` mengikuti ejaan aktual dataset dan diperlakukan sebagai kategori valid.

Pemuatan bersifat transaksional:

1. Seluruh baris diparse dan divalidasi ke `std::vector<Candidate>`.
2. List sementara dibangun dari vector tersebut.
3. Hanya jika semua baris berhasil, list sementara dipindahkan ke target dengan move assignment.
4. Jika satu baris gagal, target tidak berubah dan `LoadResult` memuat `errorLine` serta pesan kesalahan.

## 6. Bukti pengujian

Perintah build dan test:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_linked_list.cpp -o test_linked_list
./test_linked_list
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_linked_list.cpp -o test_linked_list_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./test_linked_list_asan
```

Hasil aktual:

| Pemeriksaan | Hasil |
|---|---|
| Build normal `-Wall -Wextra -pedantic` | `PASS`, `BUILD_EXIT=0`, tanpa warning |
| Test normal | `PASS`, `79 PASS, 0 FAIL`, `TEST_EXIT=0` |
| Build ASan/UBSan | `PASS`, `ASAN_BUILD_EXIT=0` |
| Test ASan/UBSan + leak detection | `PASS`, `79 PASS, 0 FAIL`, `ASAN_TEST_EXIT=0` |
| Load `data/dataset_synthetic.csv` | 30 record, 30 ID unik, status `VALID` |
| Malformed fixture | Gagal pada baris 4, target tidak berubah |
| Duplicate-ID fixture | Gagal pada baris 3, target tetap kosong |
| File tidak ditemukan | Gagal tanpa mengubah target |

Cakupan test: list kosong, satu node, banyak node, insert awal/tengah/akhir, posisi tidak valid, ID nol, ID duplikat, update ditemukan/tidak ditemukan/ID baru duplikat, delete head/tengah/tail, delete semua, clear, move constructor, move assignment, load 30 record, malformed transaksional, duplicate-ID transaksional, dan file tidak ditemukan.

Log ringkas tersedia di:

- `docs/stage04_build.log`
- `docs/stage04_test.log`
- `docs/stage04_asan_build.log`
- `docs/stage04_asan_test.log`

## 7. Batasan tahap ini

- Belum ada menu console, file handling save, formula E/P/R, sorting, searching aplikasi, atau Stack; bagian tersebut dikerjakan pada tahap berikutnya.
- Parser CSV sederhana belum mendukung tanda kutip, koma di dalam field, atau escaped delimiter. Dataset K01 tidak memakai format tersebut.
- Loader memvalidasi kategori dan rentang dasar, belum menghitung skor indikator atau status `DATA_INCOMPLETE`/`INVALID` lanjutan.
- Dataset utama tetap 30 record `VALID`; fixture status lanjutan belum dibuat.
- Test memakai driver manual, bukan framework test eksternal.
