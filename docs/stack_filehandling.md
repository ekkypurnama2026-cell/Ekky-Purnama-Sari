# Stack Riwayat dan File Handling — Tahap 09

> **Lingkup:** Stack LIFO manual untuk riwayat/undo sederhana, save/load CSV dengan escaping, load transactional, dan penanganan error file.
> **Status bukti:** build `PASS`, test `78 PASS / 0 FAIL`, ASan/UBSan+leak `PASS`; diverifikasi ulang dari source saat ini dengan artefak build di `/tmp/opencode`.

## 1. File implementasi

| File | Isi |
|---|---|
| `src/history_stack.h` | `HistoryEntry`, `HistoryStack` (array fixed-capacity) |
| `src/history_stack.cpp` | `push`, `pop`, `peek`, `isEmpty`, `isFull`, `size`, `clear` |
| `src/csv_loader.h` | `LoadResult`, `SaveResult`, deklarasi load/save |
| `src/csv_loader.cpp` | parse CSV dengan kutip/escape, validasi, load transactional, save CSV |
| `tools/test_stack_filehandling.cpp` | pengujian stack, round-trip save/load, dan error handling |

## 2. Stack LIFO manual (array)

Representasi:

```text
items_[0] ... items_[top_] ... items_[kCapacity-1]
                    ^
                   top_  (indeks elemen paling atas)

isEmpty: top_ == -1
isFull : top_ == kCapacity - 1
size   : top_ + 1
```

- `push`: tolak jika penuh (overflow); jika tidak, `top_++`, simpan entry di `items_[top_]`.
- `pop`: tolak jika kosong (underflow); jika tidak, salin `items_[top_]` ke `out`, lalu `top_--`.
- `peek`: salin `items_[top_]` tanpa mengubah `top_`.
- Kapasitas tetap `100` untuk mencegah pertumbuhan tak terbatas dan membuat kondisi overflow dapat diuji.

`HistoryEntry` menyimpan aksi (`ADD/UPDATE/DELETE`), detail, dan snapshot `Candidate` opsional untuk undo sederhana.

### Skenario LIFO (bukti uji)

Urutan push: `ADD(ID3)` -> `UPDATE(ID2)` -> `DELETE(ID1)`.
Urutan pop/undo: `DELETE(ID1)` -> `UPDATE(ID2)` -> `ADD(ID3)`. Ini membuktikan Last In, First Out.

## 3. Save CSV

- Menulis header tetap lalu satu baris per node linked list (traversal dari `head`).
- Field di-escape bila mengandung koma, kutip ganda, newline, atau CR: field dibungkus kutip dan kutip ganda internal digandakan (`"` -> `""`).
- Kegagalan buka/tulis/flush mengembalikan `SaveResult.success=false` dan pesan error.
- Loader mem-parsing per baris, sehingga field multi-baris (newline/CR) belum didukung untuk round-trip. Dataset sintetis dan input menu tidak menghasilkan newline pada field, jadi kasus ini tidak dipakai.

## 4. Load CSV (transactional)

1. Buka file; gagal buka -> error, data aktif tidak diubah.
2. Validasi header; file kosong/header salah -> error.
3. Parse tiap baris (termasuk kutip CSV), validasi jumlah field (15), tipe, rentang, kategori, `data_origin=SYNTHETIC`, seed, dan duplikasi ID.
4. Semua record valid dikumpulkan ke struktur sementara, lalu dibangun ke `LinkedList` sementara.
5. Hanya jika seluruh proses berhasil: `target = std::move(loaded)` (data aktif diganti atomik secara logis).
6. Jika gagal di baris mana pun: fungsi mengembalikan error dengan nomor baris; `target` tidak disentuh.

Kasus yang ditolak dengan nomor baris/pesan: file kosong, header salah, baris kosong, field kurang/lebih, kutip tidak valid, format angka salah, nilai di luar rentang, kategori tidak dikenal, ID duplikat, file tidak ditemukan.

## 5. Perbedaan Stack data aplikasi vs Call Stack runtime

| Aspek | Stack data aplikasi (`HistoryStack`) | Call Stack runtime |
|---|---|---|
| Dibuat oleh | Kode program (`push/pop/peek`) | Runtime C++ saat fungsi dipanggil |
| Isi | `HistoryEntry` (aksi + snapshot) | Frame fungsi, parameter, alamat kembali, variabel lokal |
| Kontrol | Dapat diperiksa/dikosongkan oleh aplikasi | Dikelola otomatis oleh kompiler/runtime |
| Tujuan | Riwayat/undo aksi pengguna | Menjalankan dan mengembalikan pemanggilan fungsi bertingkat |
| Contoh di proyek | `history.push(entry)` saat ADD/UPDATE/DELETE | `mainMenu()` memanggil `showRanking()` memanggil `buildRanking()` |

Keduanya LIFO, tetapi `HistoryStack` adalah struktur data eksplisit untuk fitur aplikasi; Call Stack adalah mekanisme eksekusi bahasa.

## 6. Bukti pengujian

Perintah:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp tools/test_stack_filehandling.cpp -o /tmp/opencode/stage09_test_stack_filehandling
/tmp/opencode/stage09_test_stack_filehandling
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp tools/test_stack_filehandling.cpp -o /tmp/opencode/stage09_test_stack_filehandling_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 /tmp/opencode/stage09_test_stack_filehandling_asan
```

Hasil aktual:

| Pemeriksaan | Hasil |
|---|---|
| Build | PASS (`BUILD_EXIT=0`, tanpa warning/error) |
| Test | PASS (`78 PASS, 0 FAIL`, `TEST_EXIT=0`) |
| Build ASan/UBSan | PASS (`ASAN_BUILD_EXIT=0`) |
| Test ASan/UBSan + leak detection | PASS (`78 PASS, 0 FAIL`, `ASAN_TEST_EXIT=0`, tanpa leak/UB terlapor) |

Cakupan test: push/pop/peek/isEmpty/isFull/overflow, LIFO + snapshot, round-trip save/load 30 record (identik), save list kosong, load file tidak ada/kosong/malformed/duplikat/field kurang/kutip rusak/kategori tak dikenal (data aktif tetap), escaping koma/kutip, save path invalid.

Log: `docs/stage09_build.log`, `docs/stage09_test.log`, `docs/stage09_asan_build.log`, `docs/stage09_asan_test.log`.
