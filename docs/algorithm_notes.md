# Algorithm Notes — Sorting, Searching, dan Call Stack

> **Tahap:** 05  
> **Lingkup:** Selection Sort manual, Linear Search manual, tie-break ranking, dan alur Call Stack runtime.  
> **Belum termasuk:** perhitungan skor indikator E/P/R (tahap 06–07), menu aplikasi lengkap (tahap 08), Stack LIFO riwayat (tahap 09).

## 1. Aturan ranking dan tie-break

Ranking hanya memuat record berstatus `VALID`. Record `DATA_INCOMPLETE` dan `INVALID` tidak disalin ke daftar ranking.

Urutan prioritas:

1. `skor_akhir` menurun.
2. Jika selisih `skor_akhir <= 1e-9`, `skor_E` (M1) menurun.
3. Jika masih sama, `id` menaik.

Konstanta `kScoreEpsilon = 1e-9` dipakai agar perbedaan floating point yang sangat kecil dianggap seri dan hasil deterministik.

## 2. Selection Sort manual

### Tujuan

Mengurutkan salinan record `VALID` berdasarkan aturan tie-break di atas. Linked list tetap menjadi struktur penyimpanan utama; Selection Sort bekerja pada `std::vector<Candidate>` hasil salinan. Setiap pertukaran menukar **seluruh objek `Candidate`**, bukan hanya satu field.

### Pseudocode

```text
procedure selectionSortByFinalScore(daftar):
    n = panjang(daftar)
    untuk i dari 0 sampai n-2:
        selected = i
        untuk j dari i+1 sampai n-1:
            jika lebihPrioritas(daftar[j], daftar[selected]):
                selected = j
        jika selected != i:
            tukar seluruh daftar[i] dengan daftar[selected]

function lebihPrioritas(a, b):
    jika |a.skor_akhir - b.skor_akhir| > 1e-9:
        return a.skor_akhir > b.skor_akhir
    jika |a.skor_E - b.skor_E| > 1e-9:
        return a.skor_E > b.skor_E
    return a.id < b.id
```

### Trace

Input enam record demo dengan format `(ID, skor_akhir, skor_E)`:

```text
[ (1, 80.0, 70.0), (2, 95.0, 80.0), (3, 80.0, 90.0),
  (4, 80.0000000005, 10.0), (5, 95.0, 85.0), (6, 70.0, 100.0) ]
```

| Pass | `i` | Kandidat minimum yang dipilih | Aksi | Hasil sementara |
|---|---:|---|---|---|
| 1 | 0 | ID 5; `95 > 80`, lalu `skor_E 85 > 80` mengalahkan ID 2 | Tukar indeks 0 dan 4 | `5,2,3,4,1,6` |
| 2 | 1 | ID 2 | Tidak ada tukar | `5,2,3,4,1,6` |
| 3 | 2 | ID 3 | Tidak ada tukar | `5,2,3,4,1,6` |
| 4 | 3 | ID 1; skor ID 4 hanya berbeda `5e-10` sehingga dianggap tie, lalu `skor_E 70 > 10` | Tukar indeks 3 dan 4 | `5,2,3,1,4,6` |
| 5 | 4 | ID 4 | Tidak ada tukar | `5,2,3,1,4,6` |

Hasil akhir: `5,2,3,1,4,6`.

- ID 5 dan ID 2 sama-sama `95`; ID 5 menang karena `skor_E=85 > 80`.
- ID 3, ID 1, dan ID 4 dianggap tie skor karena selisih ID 4 hanya `5e-10`; urutan ditentukan `skor_E` menurun.
- ID 6 memiliki skor terendah.

### Kompleksitas

| Aspek | Nilai | Penjelasan |
|---|---|---|
| Perbandingan | `n(n-1)/2` | Dua loop bersarang; selalu memeriksa seluruh pasangan kandidat |
| Pertukaran | Maksimum `n-1` | Hanya dilakukan jika kandidat minimum bukan posisi saat ini |
| Waktu | `O(n²)` untuk semua kasus | Tidak ada early exit |
| Ruang tambahan | `O(n)` | Salinan record `VALID` ke vector |
| Stabilitas | Tidak menjadi syarat | Tie-break ID membuat urutan total deterministik |

### Lokasi kode

- `src/ranking.h:9` — deklarasi `kScoreEpsilon`
- `src/ranking.cpp:8` — `morePriority`
- `src/ranking.cpp:18` — `selectionSortByFinalScore`
- `src/ranking.cpp:35` — `buildRanking`
- `src/ranking.cpp:46` — `displayRanking`

## 3. Linear Search manual

### Pseudocode

```text
function linearSearchById(list, targetId):
    hasil = kosong
    curr = list.head
    selama curr != nullptr:
        jika curr.data.id == targetId:
            tambahkan curr.data ke hasil
        curr = curr.next
    return hasil

function linearSearchByWilayah(list, targetWilayah):
    hasil = kosong
    curr = list.head
    selama curr != nullptr:
        jika curr.data.wilayah == targetWilayah:
            tambahkan curr.data ke hasil
        curr = curr.next
    return hasil
```

Pencarian tidak memakai `std::find` dan tidak menghentikan traversal pada kecocokan pertama untuk wilayah, karena satu wilayah dapat memiliki beberapa record. Pencarian ID mengembalikan vector berisi nol atau satu record karena ID dijaga unik oleh linked list dan loader.

### Trace

List: `1(REGION_01) -> 2(REGION_02) -> 3(REGION_01) -> 4(REGION_02)`.

| Pencarian | Node yang diperiksa | Hasil |
|---|---|---|
| `linearSearchById(list, 3)` | ID 1, 2, 3 | 1 record, ID 3 |
| `linearSearchById(list, 99)` | ID 1, 2, 3, 4 | 0 record |
| `linearSearchByWilayah(list, "REGION_02")` | ID 1, 2, 3, 4 | 2 record, ID 2 dan 4 |
| `linearSearchByWilayah(list, "REGION_99")` | ID 1, 2, 3, 4 | 0 record |

### Kompleksitas

| Kasus | Waktu | Keterangan |
|---|---|---|
| Best | `O(1)` | Target berada di head untuk pencarian ID |
| Average | `O(n)` | Target di tengah atau tidak ditemukan |
| Worst | `O(n)` | Target di tail atau tidak ditemukan |
| Ruang tambahan | `O(k)` | `k` record hasil; pencarian ID maksimum 1 pada data valid |

### Lokasi kode

- `src/search.h:9` — deklarasi `linearSearchById`
- `src/search.h:10` — deklarasi `linearSearchByWilayah`
- `src/search.cpp:3` — `linearSearchById`
- `src/search.cpp:13` — `linearSearchByWilayah`

## 4. Call Stack runtime

Alur fungsi bertingkat nyata pada `tools/stage05_demo.cpp`:

```text
main()
  -> mainMenu()
       -> showRanking()
            -> buildRanking()
                 -> selectionSortByFinalScore()
                      -> morePriority()
       -> showSearch()
            -> linearSearchById()
            -> linearSearchByWilayah()
```

### Urutan masuk dan keluar

| Langkah | Stack runtime dari bawah ke atas | Bukti |
|---:|---|---|
| 1 | `main` | Program mulai |
| 2 | `main -> mainMenu` | `[call] mainMenu` |
| 3 | `main -> mainMenu -> showRanking` | `[call] showRanking` |
| 4 | `main -> mainMenu -> showRanking -> buildRanking` | `[call] buildRanking` |
| 5 | `main -> mainMenu -> showRanking -> buildRanking -> selectionSortByFinalScore -> morePriority` | Perbandingan di dalam Selection Sort |
| 6 | Kembali ke `buildRanking` | `[return] buildRanking` |
| 7 | Kembali ke `showRanking`, tampilkan ranking | Output tabel ranking |
| 8 | Kembali ke `mainMenu` | `[return] showRanking` |
| 9 | `mainMenu -> showSearch -> linearSearchById` | `[call] showSearch` dan hasil ID |
| 10 | `mainMenu -> showSearch -> linearSearchByWilayah` | Hasil wilayah |
| 11 | Kembali ke `mainMenu`, lalu `main` | `[return] showSearch`, `[return] mainMenu` |

Alur tersebut memakai **Call Stack mesin** yang dibentuk oleh pemanggilan fungsi C++ biasa. Tidak ada struktur data `CallStack` buatan yang menggantikan mekanisme runtime. Penanda `[call]` dan `[return]` hanya jejak observasi untuk dokumentasi.

### Lokasi kode

- `tools/stage05_demo.cpp:48` — `showRanking`
- `tools/stage05_demo.cpp:57` — `showSearch`
- `tools/stage05_demo.cpp:69` — `mainMenu`
- `tools/stage05_demo.cpp:94` — `main`

## 5. Bukti pengujian

Perintah yang dijalankan:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/ranking.cpp src/search.cpp tools/test_algorithms.cpp -o test_algorithms
./test_algorithms
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/ranking.cpp src/search.cpp tools/test_algorithms.cpp -o test_algorithms_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./test_algorithms_asan
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/ranking.cpp src/search.cpp tools/stage05_demo.cpp -o stage05_demo
./stage05_demo
```

Hasil aktual:

| Pemeriksaan | Hasil |
|---|---|
| Build normal | `PASS`, `BUILD_EXIT=0`, tanpa warning |
| Test normal | `PASS`, `34 PASS, 0 FAIL`, `TEST_EXIT=0` |
| Build ASan/UBSan | `PASS`, `ASAN_BUILD_EXIT=0` |
| Test ASan/UBSan + leak detection | `PASS`, `34 PASS, 0 FAIL`, `ASAN_TEST_EXIT=0` |
| Build demo | `PASS`, `DEMO_BUILD_EXIT=0` |
| Demo runtime | `PASS`, `DEMO_EXIT=0` |
| Dataset utama | 30 record, `load PASS` |
| Ranking dataset | 30 record `VALID`; skor default masih 0 sehingga urutan tie memakai ID menaik |
| Pencarian dataset | ID 12 ditemukan; ID 999 tidak ditemukan; `REGION_06` memiliki 2 record |

Log ringkas:

- `docs/stage05_build.log`
- `docs/stage05_test.log`
- `docs/stage05_asan_build.log`
- `docs/stage05_asan_test.log`
- `docs/stage05_demo_build.log`
- `docs/stage05_demo.log`

## 6. Batasan tahap ini

- `skor_akhir` dan `skor_E` belum dihitung dari dataset; perhitungan indikator dan modul dikerjakan pada tahap 06–07. Dataset utama karenanya masih memiliki skor `0` dan ranking default mengikuti ID menaik.
- Data demo pada `tools/stage05_demo.cpp` memakai skor eksplisit untuk menguji algoritma, bukan skor resmi atau hasil simulasi akhir.
- Pencarian wilayah memakai pencocokan string persis dan case-sensitive.
- Ranking bekerja pada salinan `std::vector<Candidate>`; linked list tetap menjadi penyimpanan utama.
- Belum ada menu interaktif lengkap, Stack LIFO riwayat, atau penyimpanan hasil ranking ke file.
