# PROGRESS — K01 Pengelolaan Data Penerima Beasiswa

> **Terakhir diperbarui:** Tahap 07
> **Status keseluruhan:** Tahap 01–07 dan 09 selesai (dengan bukti); tahap 10 teruji sebagian dan **BLOCKED** oleh tahap 08; tahap 08, 11–12 belum dimulai.
> **Model/provider:** Big Pickle via OpenCode (hanya).
> **Status publikasi:** `PUBLISH_BLOCKED` — belum ada persetujuan eksplisit dan belum diminta.
> **Catatan sumber:** Tidak ada workbook data dictionary terpisah di workspace; spesifikasi K01 dari Prompt 01 dipakai sebagai sumber.

## Ringkasan 12 Tahap

| Tahap | Judul | Status | Bukti ringkas |
|---:|---|---|---|
| 01 | Analisis kebutuhan dan spesifikasi | **PASS** | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md` dibuat; tanpa source code. |
| 02 | Desain IPO, flowchart, kompleksitas | **PASS** | `docs/design.md` dibuat: IPO, pseudocode, struktur data, 6 flowchart Mermaid, kompleksitas; tanpa source code. |
| 03 | Generator 30 data sintetis C++17 | **PASS** | `tools/generate_data.cpp`, `data/dataset_synthetic.csv`, `docs/data_dictionary.md`; build + 30 record + reproducible lolos. |
| 04 | Pointer, linked list, CRUD | **PASS** | `src/candidate.h`, `src/linked_list.*`, `src/csv_loader.*`, `tools/test_linked_list.cpp`, fixture, `docs/linked_list.md`; build + 79 test + ASan/UBSan lolos. |
| 05 | Sorting, searching, call stack | **PASS** | `src/ranking.*`, `src/search.*`, `tools/test_algorithms.cpp`, `docs/algorithm_notes.md`; build + 34 test + ASan/UBSan lolos. |
| 06 | Implementasi formula M1 (Ekonomi/E) | **PASS** | `src/m1.*`, `tools/test_m1.cpp`, `docs/m1_method.md`; build + 86 test + ASan/UBSan lolos; 30 record E valid. |
| 07 | Implementasi formula M2 (Prestasi/P dan Pemerataan/R) | **PASS** | `src/m2.*`, `tools/test_m2.cpp`, `docs/m2_method.md`; build + 140 test + ASan/UBSan lolos; 30 record P/R valid; kuantil wilayah teruji. |
| 08 | Integrasi M1/M2, skor akhir, menu | NOT STARTED | — |
| 09 | Stack, riwayat, file handling | **PASS** | `src/history_stack.*`, save/load CSV + escaping, load transactional, `tools/test_stack_filehandling.cpp`, `docs/stack_filehandling.md`; build + 78 test + ASan/UBSan lolos. |
| 10 | Pengujian fungsional dan algoritma | **PARTIAL / BLOCKED** | `docs/test_plan.md`, `tools/test_stage10.cpp`; 214 assert PASS. M1 dan M2 kini tersedia (tahap 06–07); formula/status/menu masih NOT RUN karena tahap 08 belum ada. |
| 11 | Validasi, statistik, sensitivitas | NOT STARTED | — |
| 12 | Dokumentasi, demo, audit final | NOT STARTED | — |

---

## Tahap 01 — Analisis Kebutuhan dan Spesifikasi

**Status:** PASS (untuk lingkup tahap 01)
**Tanggal:** Tahap 01

### Pekerjaan yang dilakukan
- Membaca `00_README (3).md` sampai selesai dan mematuhi batasannya.
- Membaca `01_analisis_spesifikasi (1).md` dan mengekstrak spesifikasi K01.
- Memeriksa workspace: hanya tersedia 13 file prompt Markdown; **tidak ada** workbook data dictionary atau dokumen pembagian kelompok terpisah.
- Membuat `PROJECT_SPEC.md` (masalah, tujuan, aktor, ruang lingkup, fitur/non-fitur, FR/NFR, IPO, status data, pemetaan enam materi RPS, asumsi, risiko, batasan, acceptance criteria).
- Membuat `AGENTS.md` (aturan kerja OpenCode).
- Tidak menulis source code fitur (sesuai batasan tahap 01).

### File dibuat
- `PROJECT_SPEC.md`
- `AGENTS.md`
- `PROGRESS.md`

### Perintah yang dijalankan
```bash
ls -la
git remote -v
git status --short
git log --oneline -10
git ls-files
```
Tidak ada perintah build/test karena tahap ini belum menghasilkan source code.

### Hasil aktual
- `git status --short` sebelum pekerjaan: bersih (tidak ada perubahan).
- Remote: `origin https://github.com/ekkypurnama2026-cell/Ekky-Purnama-Sari`.
- Build/test C++: **NOT RUN** (belum ada source code pada tahap 01).
- Bobot diverifikasi: E = 40+15+20+15+10 = 100%; P = 40+40+20 = 100%; R = 40+30+30 = 100%.

### Masalah / asumsi terbuka (perlu keputusan dosen sebelum implementasi)
1. Metode skor pendapatan: rubrik pita eksplisit vs min–maks COST (usulan: rubrik pita eksplisit).
2. Label modul ganda "M2" pada spesifikasi (Prestasi dan Pemerataan) — usulan: E/P/R tiga blok; R dikerjakan bersama P pada tahap 07.
3. Aturan tie kuantil wilayah (usulan deterministik di `PROJECT_SPEC.md` Bagian 15).
4. Batas pita pendapatan (interpretasi setengah terbuka).
5. Toleransi floating point untuk tie-break.

### Acceptance criteria tahap 01
- [x] `PROJECT_SPEC.md` lengkap sesuai daftar tugas.
- [x] Indikator/satuan/bobot/arah/rubrik disalin tanpa mengubah bobot.
- [x] Tabel pemetaan enam materi RPS tersedia.
- [x] Status record terdefinisi; hanya VALID dihitung/diranking.
- [x] `AGENTS.md` dan `PROGRESS.md` (12 tahap) dibuat.
- [x] Tidak ada source code fitur pada tahap 01.
- [ ] Persetujuan asumsi terbuka — menunggu keputusan dosen.

### Langkah berikutnya
- Menunggu instruksi eksplisit pengguna untuk Tahap 02 (`02_desain_ipo_flowchart (1).md`). Jangan lanjut otomatis.

---

## Tahap 02 — Desain IPO, Flowchart, dan Kompleksitas

**Status:** PASS (untuk lingkup tahap 02)
**Tanggal:** Tahap 02

### Pekerjaan yang dilakukan
- Membaca `02_desain_ipo_flowchart (1).md`, `PROJECT_SPEC.md`, dan `AGENTS.md`.
- Membuat `docs/design.md` berisi:
  - IPO keseluruhan dan IPO per blok E/P/R (M1-Ekonomi, M2-Prestasi, M2-Pemerataan).
  - Metode konversi per indikator dan bobot tetap.
  - Rancangan struktur `Candidate`, `Node`, `LinkedList`, `HistoryEntry`, `Stack`, dan `Dataset`.
  - Penjelasan pointer, invariant linked list, menu aplikasi, validasi, error handling, dan aturan ranking.
  - Pseudocode untuk alur utama, load CSV transactional, klasifikasi status, hitung skor, Selection Sort, Linear Search, linked list, Stack LIFO, dan save CSV.
  - Enam flowchart Mermaid: alur utama, input/validasi, hitung skor, sorting/ranking, searching, dan penyimpanan/pemuatan.
  - Analisis kompleksitas Selection Sort `O(n²)`, Linear Search `O(n)`, traversal `O(n)`, Stack `O(1)`, dan operasi lain.
- Menyelaraskan asumsi tie kuantil wilayah di `PROJECT_SPEC.md` dengan aturan final pada desain (pengelompokan tingkat frekuensi; frekuensi sama → skor sama).
- Tidak menulis source code aplikasi (sesuai batasan tahap 02).

### File dibuat/diubah
- Dibuat: `docs/design.md`
- Diubah: `PROJECT_SPEC.md` (asumsi #4 tie kuantil wilayah diselaraskan)
- Diubah: `PROGRESS.md` (status tahap 02)

### Perintah yang dijalankan
```bash
mkdir -p docs
ls -la docs
grep -n "Tie kuantil wilayah" PROJECT_SPEC.md
```
Tidak ada perintah build/test karena tahap ini belum menghasilkan source code.

### Hasil aktual
- `docs/design.md` tersedia dengan 6 blok Mermaid (alur utama, input/validasi, hitung skor, sorting/ranking, searching, penyimpanan/pemuatan).
- Struktur data dan kompleksitas terdokumentasi.
- Build/test C++: **NOT RUN** (belum ada source code pada tahap 02).
- Tidak ada file source aplikasi yang dibuat pada tahap ini.

### Masalah / asumsi terbuka (perlu keputusan dosen sebelum implementasi)
1. Metode skor pendapatan: rubrik pita eksplisit vs min–maks COST (desain baseline: rubrik pita eksplisit).
2. Label modul ganda "M2" pada spesifikasi — desain memakai tiga blok E/P/R; R dikerjakan bersama P pada tahap 07.
3. Batas pita pendapatan (interpretasi setengah terbuka).
4. Toleransi floating point tie-break `1e-9` (usulan desain).
5. Aturan tie wilayah final telah didokumentasikan; tetap perlu persetujuan sebelum simulasi.

### Acceptance criteria tahap 02
- [x] `docs/design.md` memuat IPO keseluruhan dan IPO per blok E/P/R.
- [x] Pseudocode tersedia untuk alur utama, validasi, skor, ranking, searching, linked list, stack, save/load.
- [x] Struktur `Candidate`, `Node`, linked list, stack, dan dataset ditetapkan; pointer dijelaskan.
- [x] Menu aplikasi, validasi, error handling, dan aturan ranking ditetapkan.
- [x] Enam flowchart Mermaid tersedia dan menggunakan sintaks `flowchart TD`.
- [x] Kompleksitas dianalisis dengan benar.
- [x] Tidak ada source code aplikasi pada tahap 02.
- [ ] Persetujuan asumsi terbuka — menunggu keputusan dosen.

### Langkah berikutnya
- Menunggu instruksi eksplisit pengguna untuk Tahap 03 (`03_generator_30_data_cpp17 (1).md`). Jangan lanjut otomatis.

---

## Tahap 03 — Generator 30 Data Sintetis C++17

**Status:** PASS (untuk lingkup tahap 03)
**Tanggal:** Tahap 03

### Pekerjaan yang dilakukan
- Membaca `03_generator_30_data_cpp17 (1).md`, `PROJECT_SPEC.md`, `docs/design.md`, dan `AGENTS.md`.
- Membuat `tools/generate_data.cpp` (C++17, `std::mt19937`, seed default 42) yang menghasilkan tepat 30 record sintetis.
- Menghasilkan `data/dataset_synthetic.csv` dengan header 15 kolom, `data_origin=SYNTHETIC`, dan `seed=42` per record.
- Membuat `docs/data_dictionary.md` berisi definisi kolom, satuan, rentang, distribusi aktual, hubungan antarvariabel, asumsi, keterbatasan, dan bukti validasi.
- Menyimpan log ringkas: `docs/stage03_build.log`, `docs/stage03_generator_run.log`, `docs/stage03_validation.log`, `docs/stage03_reproducibility.log`, `docs/stage03_distribution.log`.
- Tidak menulis source code aplikasi utama (CRUD/formula/menu); tahap ini hanya generator data.

### File dibuat/diubah
- Dibuat: `tools/generate_data.cpp`
- Dibuat: `data/dataset_synthetic.csv`
- Dibuat: `docs/data_dictionary.md`
- Dibuat: `docs/stage03_*.log`
- Diubah: `PROGRESS.md`
- Build artifact lokal: `generate_data` (binary, belum di-commit)

### Perintah yang dijalankan
```bash
mkdir -p tools data docs
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data
./generate_data
wc -l data/dataset_synthetic.csv
grep -cE '^[0-9]+,Calon-' data/dataset_synthetic.csv
cut -d, -f1 data/dataset_synthetic.csv | grep -E '^[0-9]+$' | sort -u | wc -l
grep -c ',SYNTHETIC,42$' data/dataset_synthetic.csv
grep -cE ',-' data/dataset_synthetic.csv
cp data/dataset_synthetic.csv /tmp/dataset_run1.csv
./generate_data
cmp -s /tmp/dataset_run1.csv data/dataset_synthetic.csv
```

### Hasil aktual
- Compile: **PASS** (`COMPILE_EXIT=0`, tanpa warning/error dengan `-Wall -Wextra -pedantic`).
- Run generator: **PASS** (`RUN_EXIT=0`, `Validation: PASS`).
- Baris file: **31** (1 header + 30 record).
- Record: **30**; ID unik: **30**.
- Metadata `SYNTHETIC,42`: **30** baris.
- Nilai negatif: **0**.
- Region counts: `REGION_01=9`, `REGION_02=7`, `REGION_03=5`, `REGION_04=4`, `REGION_05=3`, `REGION_06=2`.
- Income bands: `<=500000=3`, `500001-1000000=8`, `1000001-1500000=8`, `1500001-2500000=7`, `2500001-4000000=3`, `>4000000=1`.
- Reproducibility: **PASS** (`REPRODUCIBLE_EXIT=0`, dua run identik).
- Pasangan tie ID 11/12: indikator identik (disengaja untuk uji tie-break).

### Masalah yang ditemukan dan diperbaiki
- Pemeriksaan file output awal memakai `std::ofstream`, sehingga file ter-truncate setelah ditulis dan verifikasi pertama melihat 0 baris. Diperbaiki dengan `writeCsv` mengembalikan status tulis dan pengecekan melalui aliran output; build/run/verifikasi diulang dan **PASS**.

### Masalah / asumsi terbuka
1. Dataset utama berisi 30 record `VALID`; fixture `DATA_INCOMPLETE`/`INVALID` terpisah belum dibuat (direncanakan pada tahap pengujian).
2. Metode skor pendapatan, label modul ganda "M2", batas pita pendapatan, tie wilayah, dan toleransi floating point masih menunggu persetujuan dosen (lihat `PROJECT_SPEC.md`).
3. Binary `generate_data` adalah artefak build lokal; jangan di-commit tanpa keputusan.

### Acceptance criteria tahap 03
- [x] `tools/generate_data.cpp` dibuat dengan C++17 dan standard library.
- [x] Tepat 30 record sintetis, ID unik, seed default 42.
- [x] Distribusi bervariasi dan hubungan antarvariabel dibangun secara skenario.
- [x] Nilai valid, tanpa negatif, tanpa duplikasi ID, tanpa pembagian nol.
- [x] Variasi batas/kategori/tie tersedia.
- [x] `data/dataset_synthetic.csv` memiliki header lengkap, `data_origin=SYNTHETIC`, `seed=42`.
- [x] `docs/data_dictionary.md` dibuat.
- [x] Kompilasi dan eksekusi dijalankan; tepat 30 record tervalidasi.
- [x] Reproducibility diuji dengan dua run dan `cmp`.
- [ ] Persetujuan asumsi terbuka — menunggu keputusan dosen.

### Langkah berikutnya
- Menunggu instruksi eksplisit pengguna untuk Tahap 04 (`04_pointer_linked_list_crud (1).md`). Jangan lanjut otomatis.

---

## Tahap 04 — Pointer, Linked List, dan CRUD

**Status:** PASS (untuk lingkup tahap 04)
**Tanggal:** Tahap 04

### Pekerjaan yang dilakukan
- Membaca `04_pointer_linked_list_crud (1).md` sampai selesai, `PROGRESS.md`, header dataset, dan bagian kategori pada `docs/data_dictionary.md`.
- Mengimplementasikan `Candidate` dan `Status` di `src/candidate.h`.
- Mengimplementasikan singly linked list manual dengan `Node { Candidate data; Node* next; }`, `head_`, dan `count_` di `src/linked_list.h` dan `src/linked_list.cpp`.
- Menyediakan insert, insertAt, traverse/display, findById, idExists, updateById, removeById (head/tengah/tail), count, empty, clear, destructor, serta move constructor/assignment.
- Menonaktifkan copy constructor/assignment untuk mencegah double free; node milik list hanya dihapus oleh pemiliknya.
- Mengimplementasikan `loadCandidatesFromCsv` transaksional di `src/csv_loader.*`: seluruh baris divalidasi dulu, list sementara dibangun, lalu dipindahkan ke target hanya jika semua baris berhasil.
- Menambahkan validasi header, jumlah field, ID positif/unik, nama/wilayah, pendapatan/tanggungan, IPK finite `0..4`, kategori, `data_origin=SYNTHETIC`, dan seed.
- Membuat fixture `data/fixtures/malformed_row.csv` (gagal di baris 4) dan `data/fixtures/duplicate_id.csv` (ID duplikat di baris 3).
- Membuat test driver manual `tools/test_linked_list.cpp` untuk list kosong, satu node, banyak node, insert awal/tengah/akhir, ID duplikat, ID tidak ditemukan, update, delete semua posisi, clear, move, load 30 record, malformed transaksional, duplicate-ID transaksional, dan file tidak ditemukan.
- Membuat `docs/linked_list.md` berisi konsep pointer/alamat, invariant, traversal, kasus delete, kompleksitas, validasi loader, dan bukti pengujian.
- Tidak menulis menu aplikasi, formula skor, sorting/ranking aplikasi, atau Stack; bagian itu belum masuk lingkup tahap 04.

### File dibuat/diubah
- Dibuat: `src/candidate.h`
- Dibuat: `src/linked_list.h`
- Dibuat: `src/linked_list.cpp`
- Dibuat: `src/csv_loader.h`
- Dibuat: `src/csv_loader.cpp`
- Dibuat: `tools/test_linked_list.cpp`
- Dibuat: `data/fixtures/malformed_row.csv`
- Dibuat: `data/fixtures/duplicate_id.csv`
- Dibuat: `docs/linked_list.md`
- Dibuat: `docs/stage04_build.log`
- Dibuat: `docs/stage04_test.log`
- Dibuat: `docs/stage04_asan_build.log`
- Dibuat: `docs/stage04_asan_test.log`
- Diubah: `PROGRESS.md`
- Build artifact lokal: `test_linked_list` dan `test_linked_list_asan` (binary, belum di-commit)

### Perintah yang dijalankan
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_linked_list.cpp -o test_linked_list
./test_linked_list
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_linked_list.cpp -o test_linked_list_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./test_linked_list_asan
```

### Hasil aktual
- Build normal: **PASS** (`BUILD_EXIT=0`, tanpa warning/error dengan `-Wall -Wextra -pedantic`).
- Test normal: **PASS** (`TEST_EXIT=0`, `79 PASS, 0 FAIL`).
- Build ASan/UBSan: **PASS** (`ASAN_BUILD_EXIT=0`).
- Test ASan/UBSan + leak detection: **PASS** (`ASAN_TEST_EXIT=0`, `79 PASS, 0 FAIL`; tidak ada laporan leak, dangling pointer, double free, atau undefined behavior).
- Load dataset utama: **PASS**; `recordsLoaded=30`, `count=30`, ID 1 dan 30 ditemukan, ID 31 tidak ditemukan, status record `VALID`.
- Malformed fixture: **PASS**; load gagal pada `errorLine=4`, target tetap berisi data lama, tidak ada record parsial.
- Duplicate-ID fixture: **PASS**; load gagal pada `errorLine=3`, target tetap kosong.
- File tidak ditemukan: **PASS**; load gagal tanpa mengubah target.

### Masalah yang ditemukan dan diperbaiki
- Run test pertama menghasilkan `TEST_EXIT=1` dengan `73 PASS, 6 FAIL`. Penyebab: test `insertAt` memakai ID 0, sedangkan implementasi memang menolak ID <= 0; test diperbaiki memakai ID 9 setelah ID 0 tetap diuji sebagai kasus ditolak.
- Fixture duplikat awal menaruh ID duplikat di baris 4, bukan baris 3; fixture disesuaikan agar ID duplikat berada di baris 3. Setelah kedua perbaikan, test normal dan ASan/UBSan menjadi `79 PASS, 0 FAIL`.
- Tidak ada kegagalan implementasi linked list/loader yang tersisa pada pengujian tahap ini.

### Masalah / asumsi terbuka
1. Parser CSV sederhana belum mendukung tanda kutip, koma di dalam field, atau escaped delimiter; dataset K01 tidak memakai format tersebut.
2. Loader baru memvalidasi field dan kategori dasar; perhitungan skor indikator, status `DATA_INCOMPLETE`/`INVALID` lanjutan, dan ranking belum diimplementasikan.
3. Asumsi metode skor pendapatan, label ganda "M2", batas pita pendapatan, tie wilayah, dan toleransi floating point masih menunggu persetujuan dosen.
4. Binary `test_linked_list` dan `test_linked_list_asan` adalah artefak build lokal; jangan di-commit tanpa keputusan.

### Acceptance criteria tahap 04
- [x] `struct Candidate` dan `struct Node` tersedia sesuai field spesifikasi.
- [x] Singly linked list manual memakai `head` dan `next`.
- [x] Insert, traverse/display, cari node, update, delete awal/tengah/akhir, count, dan destructor/clear tersedia.
- [x] Pointer memakai `nullptr` dan pemeriksaan sebelum dereference; ASan/UBSan tidak menemukan leak/double free/UB.
- [x] CRUD memakai field tema K01.
- [x] Load 30 record CSV dengan validasi; baris gagal melaporkan nomor baris dan tidak memasukkan record parsial.
- [x] Test list kosong, satu node, banyak node, ID duplikat, ID tidak ditemukan, dan delete semua posisi.
- [x] Dokumentasi pointer, alamat secara konseptual, traversal, dan kompleksitas tersedia di `docs/linked_list.md`.
- [ ] Persetujuan asumsi terbuka — menunggu keputusan dosen.

### Langkah berikutnya
- Menunggu instruksi eksplisit pengguna untuk Tahap 05 (`05_sort_search_callstack (1).md`). Jangan lanjut otomatis.

---

## Tahap 06 — Implementasi Formula M1 (Ekonomi/E)

**Status:** PASS (untuk lingkup tahap 06)
**Tanggal:** Tahap 06 (dikerjakan setelah tahap 10)

### Pekerjaan yang dilakukan
- Membaca `06_implementasi_m1 (1).md`, `PROJECT_SPEC.md` (rubrik, bobot, status), `docs/design.md` Bagian 3.1/3.5, dan `AGENTS.md`.
- Mengimplementasikan `src/m1.h`/`src/m1.cpp`:
  - Konversi generik BENEFIT/COST/URGENCY, aturan `max==min -> 50`, ordinal urgency/cost 0–4.
  - Fungsi terpisah per indikator: `scorePendapatan`, `scoreTanggungan`, `scoreKondisiRumah`, `scoreAset`, `scoreBantuanSosial`.
  - Peta kategori eksplisit; kategori kosong/tidak diketahui menjadi `DATA_INCOMPLETE`, kategori tak dikenal/nilai negatif menjadi `INVALID`.
  - Agregasi `E = 0.40*pendapatan + 0.15*tanggungan + 0.20*rumah + 0.15*aset + 0.10*bantuan`; total bobot 100%.
  - Status M1 `INVALID` mengalahkan `DATA_INCOMPLETE`; skor non-VALID diisi `NaN`, bukan 0.
- Menulis `tools/test_m1.cpp` (batas, tengah, max==min, kategori, kosong, status, contoh manual, integrasi 30 record).
- Menulis `docs/m1_method.md` (rumus, bobot, konversi, contoh manual, asumsi, keterbatasan, bukti).

### File dibuat/diubah
- Dibuat: `src/m1.h`, `src/m1.cpp`
- Dibuat: `tools/test_m1.cpp`
- Dibuat: `docs/m1_method.md`
- Dibuat: `docs/stage06_build.log`, `docs/stage06_test.log`, `docs/stage06_asan_build.log`, `docs/stage06_asan_test.log`
- Diubah: `PROGRESS.md`
- Artefak build lokal (tidak di-commit): `test_m1`, `test_m1_asan`

### Perintah yang dijalankan
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp tools/test_m1.cpp -o test_m1
./test_m1
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp tools/test_m1.cpp -o test_m1_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./test_m1_asan
```

### Hasil aktual
- Build: **PASS** (`BUILD_EXIT=0`, tanpa warning/error).
- Unit test: **PASS** (`TEST_EXIT=0`, `86 PASS, 0 FAIL`).
- Build ASan/UBSan: **PASS** (`ASAN_BUILD_EXIT=0`).
- Test ASan/UBSan + leak: **PASS** (`ASAN_TEST_EXIT=0`, `86 PASS, 0 FAIL`, tanpa leak/UB).
- Contoh manual: E = 67.5; kombinasi minimum 7.0; maksimum 100.0.
- Integrasi dataset: 30 record E valid, skor 0–100, agregasi konsisten dengan bobot.
- Status: bantuan `TIDAK_DIKETAHUI` -> `DATA_INCOMPLETE` dengan skor `NaN`; pendapatan negatif + bantuan tidak diketahui -> `INVALID`.

### Masalah / asumsi terbuka
1. Rubrik pita pendapatan masih asumsi #1 `PROJECT_SPEC.md` dan menunggu persetujuan dosen.
2. Loader CSV tahap 04/09 belum menerima `TIDAK_DIKETAHUI` untuk kategori; klasifikasi status semantik penuh menunggu tahap 08. Unit test M1 menguji lewat `Candidate` langsung.
3. M1 belum diintegrasikan ke ranking final/menu; P, R, dan formula `S` masih tahap 07–08.
4. Artefak build lokal tidak di-commit.

### Acceptance criteria tahap 06
- [x] Modul M1 sesuai indikator, bobot, satuan, arah, dan rubrik spesifikasi.
- [x] Setiap indikator memiliki fungsi konversi terpisah.
- [x] Konversi BENEFIT/COST/URGENCY dan aturan `max==min` diimplementasikan serta diuji.
- [x] Kategori memakai mapping eksplisit; tak dikenal menjadi `DATA_INCOMPLETE`/`INVALID`, bukan angka default.
- [x] M1 dihitung dari `(bobot/100 x skor indikator)`; total bobot 100%.
- [x] Skor indikator disimpan tanpa pembulatan; tampilan dua desimal disediakan ranking.
- [x] Unit test minimum, maksimum, tengah, batas kategori, data kosong, rentang nol, dan contoh manual.
- [x] `docs/m1_method.md` dibuat.
- [ ] Persetujuan asumsi terbuka — menunggu keputusan dosen.

### Langkah berikutnya
- Menunggu instruksi eksplisit pengguna untuk Tahap 07 (`07_implementasi_m2 (1).md`). Jangan lanjut otomatis.

---

## Tahap 07 — Implementasi Formula M2 (Prestasi/P dan Pemerataan/R)

**Status:** PASS (untuk lingkup tahap 07)
**Tanggal:** Tahap 07

### Pekerjaan yang dilakukan
- Membaca `07_implementasi_m2 (1).md`, `PROJECT_SPEC.md` (rubrik P/R, kuantil wilayah), `docs/design.md` Bagian 3.2–3.4, `src/candidate.h`, dan `src/linked_list.h`.
- Mengimplementasikan `src/m2.h`/`src/m2.cpp`:
  - P: `scoreIpk` (`IPK/4*100`), `scorePrestasi`, `scoreKontribusi`, `calculateP`, `applyP`.
  - R: `scoreGenerasiPertama`, `scoreBelumPernahBeasiswa`, `buildWilayahTable`, `wilayahScoreForLevel`, `calculateR`, `applyR`.
  - `WilayahTable` menghitung frekuensi wilayah tidak kosong dari seluruh record, mengelompokkan tingkat frekuensi unik secara manual (insertion sort), lalu memetakan kuantil 100/50/0.
  - Bobot P 40/40/20 dan R 40/30/30, total 100% dijaga `static_assert`.
  - Status: kosong/`TIDAK_DIKETAHUI` -> `DATA_INCOMPLETE`; IPK di luar 0–4 atau kategori tak dikenal -> `INVALID`; `INVALID` mengalahkan `DATA_INCOMPLETE`; skor non-VALID `NaN`.
- Menulis `tools/test_m2.cpp` (kuantil 1–7 tingkat, tabel wilayah, tie frekuensi, wilayah kosong, seluruh batas IPK/kategori, status, contoh manual, integrasi 30 record).
- Menulis `docs/m2_method.md` (formula, bobot, kuantil, status, contoh hitung, asumsi, batasan, bukti).

### File dibuat/diubah
- Dibuat: `src/m2.h`, `src/m2.cpp`
- Dibuat: `tools/test_m2.cpp`
- Dibuat: `docs/m2_method.md`
- Dibuat: `docs/stage07_build.log`, `docs/stage07_test.log`, `docs/stage07_asan_build.log`, `docs/stage07_asan_test.log`
- Diubah: `PROGRESS.md`
- Artefak build lokal (tidak di-commit): `test_m2`, `test_m2_asan`

### Perintah yang dijalankan
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/m2.cpp tools/test_m2.cpp -o test_m2
./test_m2
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/m2.cpp tools/test_m2.cpp -o test_m2_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./test_m2_asan
```

### Hasil aktual
- Build: **PASS** (`BUILD_EXIT=0`, tanpa warning/error).
- Unit test: **PASS** (`TEST_EXIT=0`, `140 PASS, 0 FAIL`).
- Build ASan/UBSan: **PASS** (`ASAN_BUILD_EXIT=0`).
- Test ASan/UBSan + leak: **PASS** (`ASAN_TEST_EXIT=0`, `140 PASS, 0 FAIL`, tanpa leak/UB).
- Contoh manual: P = 55.0; R = 80.0; P minimum 0, maksimum 100; R minimum 0, maksimum 100.
- Kuantil wilayah dataset: REGION_01 (9) = 0; REGION_02 (7) = 0; REGION_03 (5) = 50; REGION_04 (4) = 50; REGION_05 (3) = 100; REGION_06 (2) = 100.
- Integrasi dataset: 30 record P dan R valid; skor 0–100; agregasi P/R konsisten dengan bobot.
- Catatan: M2 tidak memiliki indikator COST, ordinal 0–4, atau normalisasi min–maks `max==min`; aturan tersebut tetap diimplementasikan dan diuji pada M1. Kasus `max==min` M2 tidak berlaku.

### Masalah / asumsi terbuka
1. Asumsi #1 pita pendapatan M1 masih menunggu persetujuan dosen.
2. Loader CSV belum menerima seluruh nilai `TIDAK_DIKETAHUI`; penanganan status semantik penuh menunggu tahap 08. Unit test M2 menguji lewat `Candidate` langsung.
3. M2 belum digabung dengan E; formula akhir `S`, ranking final, dan menu belum dibuat (tahap 08).
4. Artefak build lokal tidak di-commit.

### Acceptance criteria tahap 07
- [x] Modul M2 (P dan R) sesuai indikator, bobot, satuan, arah, dan rubrik.
- [x] Turunan indikator memakai variabel sumber yang tepat; rumus dan unit didokumentasikan.
- [x] Kategori/boolean memakai peta eksplisit; normalisasi yang tidak relevan dicatat; kasus `max==min` dan ordinal tetap tercakup di M1.
- [x] Skor tidak dihitung bila indikator wajib kosong/tidak valid; status non-VALID memakai `NaN`.
- [x] M2 dihitung dari `(bobot/100 x skor indikator)`; total bobot P dan R masing-masing 100%.
- [x] Unit test batas, kategori, nilai ekstrem sah, pembagian nol/kuantil, dan contoh manual.
- [x] `docs/m2_method.md` dibuat.
- [ ] Persetujuan asumsi terbuka — menunggu keputusan dosen.

### Langkah berikutnya
- Menunggu instruksi eksplisit pengguna untuk Tahap 08 (`08_integrasi_menu (1).md`). Jangan lanjut otomatis.

---

## Tahap 09 — Stack, Riwayat, dan File Handling

**Status:** PASS (untuk lingkup tahap 09)
**Tanggal:** Tahap 09

### Pekerjaan yang dilakukan
- Membaca `09_stack_filehandling (1).md`, `PROJECT_SPEC.md`, `AGENTS.md`, dan desain terkait.
- Mengimplementasikan `HistoryStack` manual berbasis array fixed-capacity (100) dengan `push`, `pop`, `peek`, `isEmpty`, `isFull`, `size`, `clear`; ada penolakan overflow/underflow.
- Menambahkan `HistoryEntry` (aksi/detail + snapshot `Candidate` opsional) untuk skenario riwayat/undo sederhana.
- Menambah `saveCandidatesToCsv` dengan escaping CSV (koma/kutip/newline) dan pengecekan error tulis.
- Memperkuat `loadCandidatesFromCsv`: parser CSV mendukung kutip/escaped quote, tetap transactional (data aktif hanya diganti jika semua valid), melaporkan nomor baris/pesan untuk file tidak ada/kosong/header salah/baris kosong/field kurang/format/rentang/kategori/ID duplikat.
- Menulis `tools/test_stack_filehandling.cpp` dan dokumentasi `docs/stack_filehandling.md` (termasuk perbedaan Stack data aplikasi vs Call Stack runtime).
- Re-verifikasi sesi ini: log test lama pada commit sebelumnya masih menunjukkan `66 PASS` (belum memuat test escaping), sehingga seluruh build/test dijalankan ulang. Ditambahkan test kutip rusak dan kategori tak dikenal; hasil aktual kini `78 PASS, 0 FAIL` dan log diperbarui.

### File dibuat/diubah
- Dibuat: `src/history_stack.h`, `src/history_stack.cpp`
- Dibuat: `tools/test_stack_filehandling.cpp`
- Dibuat: `docs/stack_filehandling.md`
- Dibuat: `docs/stage09_build.log`, `docs/stage09_test.log`, `docs/stage09_asan_build.log`, `docs/stage09_asan_test.log`
- Diubah: `src/csv_loader.h`, `src/csv_loader.cpp` (save + parser/escaping + SaveResult)
- Diubah: `PROGRESS.md`
- Artefak build lokal (tidak di-commit): `test_stack_filehandling`, `test_stack_filehandling_asan`

### Perintah yang dijalankan
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp tools/test_stack_filehandling.cpp -o test_stack_filehandling
./test_stack_filehandling
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp tools/test_stack_filehandling.cpp -o test_stack_filehandling_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./test_stack_filehandling_asan
```

### Hasil aktual
- Build: **PASS** (`BUILD_EXIT=0`, tanpa warning/error).
- Test: **PASS** (`TEST_EXIT=0`, `78 PASS, 0 FAIL`).
- Build ASan/UBSan: **PASS** (`ASAN_BUILD_EXIT=0`).
- Test ASan/UBSan + leak detection: **PASS** (`ASAN_TEST_EXIT=0`, `78 PASS, 0 FAIL`; tidak ada leak/UB terlapor).
- Stack: push/pop/peek/isEmpty/isFull/overflow **PASS**; urutan LIFO terbukti (`DELETE` -> `UPDATE` -> `ADD`).
- Save/load: round-trip 30 record identik (isi + urutan ID) **PASS**; escaping koma/kutip **PASS**.
- Error handling: file tidak ada/kosong/malformed/duplikat/field kurang/kutip rusak/kategori tak dikenal ditolak dengan nomor baris; data aktif tidak berubah (transactional) **PASS**.

### Masalah / batasan
- Load menolak file hanya-header (tanpa record) sebagai error baris 2; save list kosong menghasilkan header saja (konsisten dengan "tanpa record data").
- Stack riwayat saat ini diuji sebagai modul; integrasi ke menu aplikasi penuh menunggu tahap 08 (menu).
- Belum ada perhitungan skor E/P/R/final dan menu console lengkap (tahap 06–08).
- Artefak build lokal tidak di-commit.

### Langkah berikutnya
- Menunggu instruksi eksplisit pengguna untuk tahap berikutnya. Jangan lanjut otomatis.

---

## Tahap 10 — Pengujian Fungsional dan Algoritma

**Status:** PARTIAL / BLOCKED (modul yang ada PASS; M1/M2/formula/status belum dapat diuji)
**Tanggal:** Tahap 10

### Pekerjaan yang dilakukan
- Membaca `10_pengujian (1).md`, `PROJECT_SPEC.md`, `AGENTS.md`, source tahap 03–05/09, dan dokumentasi data.
- Membuat `tools/test_stage10.cpp` untuk memverifikasi dataset: 30 record, ID unik 1..30, nama/wilayah, frekuensi wilayah, rentang tanggungan/IPK, seluruh kategori, metadata sintetis, enam pita dan nilai batas pendapatan, serta pasangan tie ID 11/12.
- Membuat `docs/test_plan.md`: test plan ber-ID (T10-01..T10-52) dengan tujuan, prasyarat, input, expected, actual, dan status.
- Menjalankan clean build empat binary uji dan seluruh suite; menyimpan log ringkas.
- Menandai pengujian M1/M2/formula/status/menu sebagai `NOT RUN — BLOCKED` karena tahap 06–08 belum diimplementasikan. Tidak mengarang PASS dan tidak mengubah formula/bobot.

### File dibuat/diubah
- Dibuat: `tools/test_stage10.cpp`
- Dibuat: `docs/test_plan.md`
- Dibuat: `docs/stage10_build.log`, `docs/stage10_test_linked_list.log`, `docs/stage10_test_algorithms.log`, `docs/stage10_test_stack.log`, `docs/stage10_test_dataset.log`, `docs/stage10_asan_build.log`, `docs/stage10_asan_dataset.log`
- Diubah: `PROGRESS.md`
- Artefak build lokal (tidak di-commit): `test_stage10`, `test_stage10_asan`, dan binary suite lain yang ter-rebuild

### Perintah yang dijalankan
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_linked_list.cpp -o test_linked_list
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/ranking.cpp src/search.cpp tools/test_algorithms.cpp -o test_algorithms
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp tools/test_stack_filehandling.cpp -o test_stack_filehandling
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_stage10.cpp -o test_stage10
./test_linked_list
./test_algorithms
./test_stack_filehandling
./test_stage10
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_stage10.cpp -o test_stage10_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./test_stage10_asan
```

### Hasil aktual
- Clean build: **PASS** (`BUILD_EXIT=0`, tanpa warning/error).
- Linked list/CRUD/load: **PASS** (`79 PASS, 0 FAIL`).
- Sorting/searching/ranking: **PASS** (`34 PASS, 0 FAIL`).
- Stack/save-load: **PASS** (`78 PASS, 0 FAIL`).
- Dataset/batas/tie: **PASS** (`23 PASS, 0 FAIL`).
- Dataset ASan/UBSan/leak: **PASS** (`23 PASS, 0 FAIL`, tanpa leak/UB).
- Total assert dijalankan: **214 PASS, 0 FAIL**.
- M1/M2/formula akhir/status data tidak lengkap-tidak valid/menu: **NOT RUN — BLOCKED** (tahap 06–08 belum ada).
- Paritas web: **NOT APPLICABLE** (`web/` belum ada).

### Defect yang ditemukan dan diperbaiki
- Test driver baru sempat gagal pada pita `>4.000.000` karena logika batas atas pada tes salah (bukan defect aplikasi). Helper diperbaiki, lalu rebuild dan seluruh suite menjadi PASS.

### Masalah / batasan
1. Tahap 10 tidak dapat lengkap tanpa implementasi tahap 06 (M1), 07 (P dan R), serta 08 (formula akhir, menu, klasifikasi status).
2. Klasifikasi status `DATA_INCOMPLETE`/`INVALID` belum ada; loader saat ini menolak seluruh file jika ada nilai di luar rentang/kategori tak dikenal.
3. Urutan tahap terlewati (06–08 lalu 10) atas instruksi pengguna; tidak ada implementasi 06–08 yang dikerjakan pada tahap ini.
4. Artefak build lokal tidak di-commit.

### Langkah berikutnya
- Pengguna perlu memutuskan: kerjakan tahap 06–08 terlebih dahulu, lalu ulangi item T10-44..T10-51. Jangan lanjut otomatis.
