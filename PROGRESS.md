# PROGRESS — K01 Pengelolaan Data Penerima Beasiswa

> **Terakhir diperbarui:** Tahap 11
> **Status keseluruhan:** Tahap 01–11 selesai (dengan bukti); Tahap 11 diverifikasi dari source dan dataset saat ini. Tahap 12 belum dimulai.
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
| 08 | Integrasi M1/M2, skor akhir, menu | **PASS** | `src/scoring.*`, `src/menu.*`, `src/main.cpp`, `tools/test_integration.cpp`, `docs/integration_menu.md`; build + 79 test + ASan/UBSan lolos; smoke 30 record VALID. |
| 09 | Stack, riwayat, file handling | **PASS** | `src/history_stack.*`, save/load CSV + escaping, load transactional, `tools/test_stack_filehandling.cpp`, `docs/stack_filehandling.md`; diverifikasi ulang: build + 78 test normal + 78 test ASan/UBSan lolos. |
| 10 | Pengujian fungsional dan algoritma | **PASS** | `docs/test_plan.md`, `tools/test_stage10.cpp`; 266 assert normal + 266 assert ASan/UBSan PASS, 0 FAIL. M1/M2/formula/status/menu kini teruji; T10-52 N/A (tahap 12). |
| 11 | Validasi, statistik, sensitivitas | **PASS** | `tools/validate_stage11.cpp`, `docs/validation_report.md`, log; 29/29 pemeriksaan normal + 29/29 ASan/UBSan PASS, 0 FAIL. |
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

## Tahap 08 — Integrasi M1/M2, Skor Akhir, dan Menu

**Status:** PASS (untuk lingkup tahap 08)
**Tanggal:** Tahap 08 (diselesaikan pada sesi lanjutan setelah progres partial 71 PASS tersimpan)
**Model/provider:** Big Pickle via OpenCode (hanya)

### Pekerjaan yang dilakukan
- Membaca `08_integrasi_menu_ranking (1).md`, `00_README (3).md`, `PROJECT_SPEC.md`, `AGENTS.md`, dan `PROGRESS.md` sebelum mengubah file.
- Memeriksa pekerjaan partial yang sudah ada: `src/scoring.*`, `src/menu.*`, `src/main.cpp`, `tools/test_integration.cpp`, serta log 71 PASS dari sesi sebelumnya. Tidak menimpa tanpa pemeriksaan.
- Menyambungkan linked list/CRUD, M1, P/R, Selection Sort manual, Linear Search manual, Stack riwayat, save/load CSV, dan menu konsol melalui `runApplication`.
- Mengimplementasikan klasifikasi `VALID`/`DATA_INCOMPLETE`/`INVALID` dan formula akhir K01 `S = 0.50E + 0.30P + 0.20R`; hanya `VALID` yang masuk ranking.
- Memperbaiki konsistensi status: field kosong pada bantuan sosial, generasi pertama, riwayat beasiswa, dan asal data kini `DATA_INCOMPLETE`, bukan `INVALID`/0. `INVALID` tetap mengalahkan `DATA_INCOMPLETE`.
- Menambah uji untuk field kosong, mode pencarian di luar menu, dan pengecualian tiga record non-VALID dari ranking beserta alasannya.
- Menulis `docs/integration_menu.md` berisi peta integrasi, formula, status, menu, validasi, bukti uji, dan batasan simulasi.

### File dibuat/diubah
- Dibuat sebelumnya, diverifikasi dan tetap dipakai: `src/scoring.h`, `src/scoring.cpp`, `src/menu.h`, `src/menu.cpp`, `src/main.cpp`, `tools/test_integration.cpp`
- Diubah: `src/scoring.cpp` (klasifikasi field kosong)
- Diubah: `tools/test_integration.cpp` (uji tambahan)
- Dibuat: `docs/integration_menu.md`, `docs/stage08_app_smoke.log`
- Diperbarui: `docs/stage08_build.log`, `docs/stage08_test_build.log`, `docs/stage08_test.log`, `docs/stage08_asan_build.log`, `docs/stage08_asan_test.log`
- Diubah: `PROGRESS.md`
- Artefak build lokal di `/tmp/opencode/stage08_*`; tidak ada binary baru yang ditambahkan ke repository.

### Perintah yang dijalankan
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/search.cpp src/scoring.cpp src/menu.cpp src/main.cpp -o /tmp/opencode/stage08_k01
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/search.cpp src/scoring.cpp src/menu.cpp tools/test_integration.cpp -o /tmp/opencode/stage08_test_integration
/tmp/opencode/stage08_test_integration
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/search.cpp src/scoring.cpp src/menu.cpp tools/test_integration.cpp -o /tmp/opencode/stage08_test_integration_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 /tmp/opencode/stage08_test_integration_asan
wc -l data/dataset_synthetic.csv
printf '6\n11\n' | /tmp/opencode/stage08_k01
```

### Hasil aktual
- Build aplikasi: **PASS** (`BUILD_EXIT=0`, tanpa warning/error dengan `-Wall -Wextra -pedantic`).
- Build test integrasi: **PASS** (`BUILD_EXIT=0`).
- Test integrasi normal: **PASS** (`TEST_EXIT=0`, `79 PASS, 0 FAIL`).
- Build ASan/UBSan: **PASS** (`ASAN_BUILD_EXIT=0`).
- Test ASan/UBSan + leak detection: **PASS** (`ASAN_TEST_EXIT=0`, `79 PASS, 0 FAIL`; tanpa leak, dangling pointer, double free, atau UB terlapor).
- Smoke aplikasi dengan dataset 30 record: **PASS** (`APP_SMOKE_EXIT=0`); `wc -l` = 31 baris (1 header + 30 record); initial load `30 record, VALID=30`; ranking berisi 30 record; keluar bersih.
- Contoh peringkat teratas: ID 1 `S=90.00`, ID 30 `S=82.01`, ID 13 `S=77.43`. Tie ID 11/12 tetap diurutkan menurut ID.
- Formula, bobot, skor komponen, urutan, status, dan alasan pengecualian divalidasi oleh test integrasi.

### Masalah yang ditemukan dan diperbaiki
- Sesi sebelumnya berhenti dengan progres partial `71 PASS` sebelum batas sesi/inferensi; pekerjaan disimpan lokal dan dilanjutkan hanya setelah pengguna meminta tahap 08 lagi. Tidak ada provider/model pengganti.
- `classifyCandidate` awalnya menganggap bantuan sosial, generasi pertama, riwayat beasiswa, dan asal data yang kosong sebagai `INVALID`, bertentangan dengan aturan "data kosong = DATA_INCOMPLETE". Diperbaiki; test lama yang mengharapkan `INVALID` disesuaikan dan ditambah uji field kosong.
- Log build tahap 08 dari sesi partial berisi 0 baris; log diisi ulang dari eksekusi nyata pada sesi ini.

### Masalah / batasan
1. Item yang dulu `NOT RUN — BLOCKED` pada `docs/test_plan.md` (T10-44..T10-51) belum dicentang ulang karena Tahap 10 tidak dikerjakan pada sesi ini.
2. Kapasitas riwayat tetap 100 entri; overflow ditolak dengan pesan.
3. Undo hanya membatalkan satu aksi terakhir bersnapshot.
4. Asumsi terbuka `PROJECT_SPEC.md` (metode pita pendapatan, batas kuantil wilayah, toleransi tie) belum mendapat persetujuan dosen tertulis; implementasi mengikuti aturan deterministik yang sudah didokumentasikan.
5. Tidak ada klaim kebijakan resmi, fairness, diagnosis, atau validitas empiris.

### Acceptance criteria tahap 08
- [x] Linked list, CRUD, M1, P/R, sorting, searching, dan menu terintegrasi.
- [x] Skor akhir memakai `S = 0.50E + 0.30P + 0.20R` K01, bukan formula kelompok lain.
- [x] Hanya record `VALID` yang dihitung dan masuk ranking.
- [x] Skor komponen, skor akhir, urutan, dan alasan pengecualian ditampilkan.
- [x] Menu tambah, tampil, ubah, hapus, hitung, ranking, cari, riwayat, simpan, muat, keluar tersedia.
- [x] Input nonangka, pilihan di luar menu, string kosong, EOF, dan list kosong ditangani.
- [x] Uji end-to-end dengan 30 record dijalankan dan lolos.
- [x] `docs/integration_menu.md` dan log bukti dibuat/diperbarui.
- [ ] Persetujuan dosen atas asumsi terbuka — menunggu keputusan.

### Langkah berikutnya
- Menunggu instruksi eksplisit pengguna untuk Tahap 09/10. Jangan lanjut otomatis.

---

## Tahap 09 — Stack, Riwayat, dan File Handling

**Status:** PASS (untuk lingkup tahap 09)
**Tanggal:** Tahap 09 (diverifikasi ulang pada sesi lanjutan setelah proses sebelumnya terpotong)

### Pekerjaan yang dilakukan
- Membaca `09_stack_filehandling (1).md`, `PROJECT_SPEC.md`, `AGENTS.md`, dan desain terkait.
- Mengimplementasikan `HistoryStack` manual berbasis array fixed-capacity (100) dengan `push`, `pop`, `peek`, `isEmpty`, `isFull`, `size`, `clear`; ada penolakan overflow/underflow.
- Menambahkan `HistoryEntry` (aksi/detail + snapshot `Candidate` opsional) untuk skenario riwayat/undo sederhana.
- Menambah `saveCandidatesToCsv` dengan escaping CSV (koma/kutip/newline) dan pengecekan error tulis.
- Memperkuat `loadCandidatesFromCsv`: parser CSV mendukung kutip/escaped quote, tetap transactional (data aktif hanya diganti jika semua valid), melaporkan nomor baris/pesan untuk file tidak ada/kosong/header salah/baris kosong/field kurang/format/rentang/kategori/ID duplikat.
- Menulis `tools/test_stack_filehandling.cpp` dan dokumentasi `docs/stack_filehandling.md` (termasuk perbedaan Stack data aplikasi vs Call Stack runtime).
- Re-verifikasi sesi sebelumnya: log test lama pada commit sebelumnya masih menunjukkan `66 PASS` (belum memuat test escaping), sehingga seluruh build/test dijalankan ulang. Ditambahkan test kutip rusak dan kategori tak dikenal; hasil aktual kini `78 PASS, 0 FAIL` dan log diperbarui.
- Sesi lanjutan ini: proses sebelumnya terpotong setelah build/test normal; log ASan/UBSan masih kosong/lama. Seluruh build dan test normal dijalankan ulang dari source saat ini, lalu build/test ASan/UBSan dijalankan sampai selesai. Log `docs/stage09_*.log` kini memuat perintah dan exit code aktual.
- Audit ulang menemukan satu ketidaksesuaian dokumentasi: penulisan field newline/CR memang di-escape, tetapi loader bekerja per baris sehingga round-trip multi-baris belum didukung. Batasan ini dicatat di `docs/stack_filehandling.md`; tidak dipakai dataset/menu.

### File dibuat/diubah
- Dibuat: `src/history_stack.h`, `src/history_stack.cpp`
- Dibuat: `tools/test_stack_filehandling.cpp`
- Dibuat: `docs/stack_filehandling.md`
- Dibuat: `docs/stage09_build.log`, `docs/stage09_test.log`, `docs/stage09_asan_build.log`, `docs/stage09_asan_test.log`
- Diubah: `src/csv_loader.h`, `src/csv_loader.cpp` (save + parser/escaping + SaveResult)
- Diubah: `PROGRESS.md`
- Artefak build lokal (tidak di-commit): `/tmp/opencode/stage09_test_stack_filehandling`, `/tmp/opencode/stage09_test_stack_filehandling_asan`

### Perintah yang dijalankan
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp tools/test_stack_filehandling.cpp -o /tmp/opencode/stage09_test_stack_filehandling
/tmp/opencode/stage09_test_stack_filehandling
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp tools/test_stack_filehandling.cpp -o /tmp/opencode/stage09_test_stack_filehandling_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 /tmp/opencode/stage09_test_stack_filehandling_asan
```

### Hasil aktual
- Build normal (source saat ini): **PASS** (`BUILD_EXIT=0`, tanpa warning/error).
- Test normal (source saat ini): **PASS** (`TEST_EXIT=0`, `78 PASS, 0 FAIL`).
- Build ASan/UBSan: **PASS** (`ASAN_BUILD_EXIT=0`).
- Test ASan/UBSan + leak detection: **PASS** (`ASAN_TEST_EXIT=0`, `78 PASS, 0 FAIL`; tidak ada leak, dangling pointer, double free, atau UB terlapor).
- Stack: push/pop/peek/isEmpty/isFull/overflow **PASS**; urutan LIFO terbukti (`DELETE` -> `UPDATE` -> `ADD`).
- Save/load: round-trip 30 record identik (isi + urutan ID) **PASS**; escaping koma/kutip **PASS**.
- Error handling: file tidak ada/kosong/malformed/duplikat/field kurang/kutip rusak/kategori tak dikenal ditolak dengan nomor baris; data aktif tidak berubah (transactional) **PASS**.

### Masalah / batasan
- Load menolak file hanya-header (tanpa record) sebagai error baris 2; save list kosong menghasilkan header saja (konsisten dengan "tanpa record data").
- Stack riwayat kini juga dipakai menu aplikasi tahap 08 (`src/menu.cpp`) untuk riwayat dan undo aksi bersnapshot; pengujian tahap 09 tetap menguji Stack secara modular.
- Loader mem-parsing per baris: field dengan newline/CR ditulis ter-escape oleh save, tetapi round-trip multi-baris belum didukung. Dataset/menu tidak memakai kasus ini.
- Tahap 10 belum dijalankan ulang setelah tahap 08; item yang dulu `NOT RUN` belum dicentang pada sesi ini.
- Artefak build lokal di `/tmp/opencode` tidak di-commit.

### Langkah berikutnya
- Menunggu instruksi eksplisit pengguna untuk tahap 10. Jangan lanjut otomatis.

---

## Tahap 10 — Pengujian Fungsional dan Algoritma

**Status:** PASS (untuk lingkup tahap 10)
**Tanggal:** Tahap 10 (diverifikasi ulang setelah tahap 08 dan 09 tersedia)

### Pekerjaan yang dilakukan
- Membaca `10_pengujian (1).md`, `PROJECT_SPEC.md`, `AGENTS.md`, `docs/test_plan.md`, dan source terkait sebelum mengubah file.
- Mengaudit test plan lama: 214 assert PASS, tetapi T10-44..T10-51 masih `NOT RUN — BLOCKED` oleh tahap 06–08; log ASan build kosong; log dataset baru 23 assert.
- Memperluas `tools/test_stage10.cpp` dari 23 assert dataset menjadi 75 assert: bobot dan `S=0.50E+0.30P+0.20R`, konsistensi E/P/R dengan M1/M2, batas rubrik pendapatan/IPK/prestasi/bantuan/wilayah, klasifikasi `VALID`/`DATA_INCOMPLETE`/`INVALID`, pengecualian non-`VALID` dari ranking, tie ID 11/12, searching, serta alur menu tambah/ubah/hapus/undo/simpan/muat/validasi/EOF/list kosong.
- Menjalankan ulang clean build empat binary uji normal dan empat binary uji ASan/UBSan dari source saat ini; artefak ditulis ke `/tmp/opencode` agar binary ter-track di root repo tidak berubah.
- Menjalankan seluruh suite normal dan ASan/UBSan dengan `ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1`; log ringkas ditulis ulang dengan exit code aktual.
- Memperbarui `docs/test_plan.md`: status akhir, ringkasan delapan suite, baris T10-44..T10-51 menjadi PASS, serta perintah reproduksi memakai `/tmp/opencode`.
- Tidak mengubah rumus, bobot, dataset, atau source aplikasi pada tahap ini; perubahan hanya test driver, test plan, log, dan `PROGRESS.md`.

### File dibuat/diubah
- Diubah: `tools/test_stage10.cpp` (diperluas menjadi 649 baris assertion dan helper; total 75 assert pada driver ini)
- Diubah: `docs/test_plan.md`
- Diubah: `docs/stage10_build.log`, `docs/stage10_asan_build.log`
- Diubah: `docs/stage10_test_linked_list.log`, `docs/stage10_test_algorithms.log`, `docs/stage10_test_stack.log`, `docs/stage10_test_dataset.log`
- Diubah: `docs/stage10_asan_dataset.log`
- Dibuat: `docs/stage10_asan_linked_list.log`, `docs/stage10_asan_algorithms.log`, `docs/stage10_asan_stack.log`
- Diubah: `PROGRESS.md`
- Artefak build lokal (tidak di-commit): `/tmp/opencode/stage10_test_linked_list`, `/tmp/opencode/stage10_test_algorithms`, `/tmp/opencode/stage10_test_stack`, `/tmp/opencode/stage10_test_stage10`, serta empat varian `_asan`

### Perintah yang dijalankan
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_linked_list.cpp -o /tmp/opencode/stage10_test_linked_list
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/ranking.cpp src/search.cpp tools/test_algorithms.cpp -o /tmp/opencode/stage10_test_algorithms
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp tools/test_stack_filehandling.cpp -o /tmp/opencode/stage10_test_stack
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/search.cpp src/scoring.cpp src/menu.cpp tools/test_stage10.cpp -o /tmp/opencode/stage10_test_stage10
/tmp/opencode/stage10_test_linked_list
/tmp/opencode/stage10_test_algorithms
/tmp/opencode/stage10_test_stack
/tmp/opencode/stage10_test_stage10
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp tools/test_linked_list.cpp -o /tmp/opencode/stage10_test_linked_list_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 /tmp/opencode/stage10_test_linked_list_asan
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/ranking.cpp src/search.cpp tools/test_algorithms.cpp -o /tmp/opencode/stage10_test_algorithms_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 /tmp/opencode/stage10_test_algorithms_asan
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp tools/test_stack_filehandling.cpp -o /tmp/opencode/stage10_test_stack_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 /tmp/opencode/stage10_test_stack_asan
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/history_stack.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/search.cpp src/scoring.cpp src/menu.cpp tools/test_stage10.cpp -o /tmp/opencode/stage10_test_stage10_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 /tmp/opencode/stage10_test_stage10_asan
```

### Hasil aktual
- Build normal: **PASS** (`LINKED_LIST_BUILD_EXIT=0`, `ALGORITHMS_BUILD_EXIT=0`, `STACK_BUILD_EXIT=0`, `STAGE10_BUILD_EXIT=0`; tanpa warning/error).
- Build ASan/UBSan: **PASS** (`LINKED_LIST_ASAN_BUILD_EXIT=0`, `ALGORITHMS_ASAN_BUILD_EXIT=0`, `STACK_ASAN_BUILD_EXIT=0`, `STAGE10_ASAN_BUILD_EXIT=0`; tanpa warning/error).
- Linked list/CRUD/load: **PASS** (`79 PASS, 0 FAIL`, `TEST_EXIT=0`).
- Sorting/searching/ranking: **PASS** (`34 PASS, 0 FAIL`, `TEST_EXIT=0`).
- Stack/save-load: **PASS** (`78 PASS, 0 FAIL`, `TEST_EXIT=0`).
- Dataset + M1/M2/formula/status/menu: **PASS** (`75 PASS, 0 FAIL`, `TEST_EXIT=0`).
- Keempat suite ASan/UBSan + leak detection: **PASS** (`79`, `34`, `78`, `75` PASS; 0 FAIL; seluruh `ASAN_TEST_EXIT=0`; tidak ada leak, dangling pointer, double free, atau UB terlapor).
- Total assert: **266 PASS normal, 266 PASS ASan/UBSan, 0 FAIL**.
- T10-44..T10-51: **PASS** (sebelumnya `NOT RUN — BLOCKED`).
- T10-52 paritas web: **NOT APPLICABLE** (`web/` belum ada; lingkup tahap 12).
- `git diff --check`: **PASS**; tidak ada commit.

### Defect yang ditemukan dan diperbaiki
- Test driver baru sempat gagal pada pita `>4.000.000` karena logika batas atas pada tes salah (bukan defect aplikasi); helper diperbaiki sebelum hasil akhir.
- Test driver baru sempat gagal karena ekspektasi nama hasil ubah dicari di output menu; aplikasi memang tidak mencetak detail tersebut. Ekspektasi diubah menjadi pengecekan `Record diubah.`, `UBAH - ID 31`, dan nama pada CSV hasil simpan (bukan defect aplikasi).
- Build ASan sempat memakai flag `-extra` sehingga linker memberi warning entry symbol; perintah dibetulkan ke `-Wextra` dan seluruh build ASan dijalankan ulang bersih.

### Masalah / batasan
1. Klasifikasi status diuji lewat konstruksi record di test driver; loader CSV tetap menolak baris dengan nilai di luar rentang/kategori tak dikenal (perilaku tahap 04/09).
2. Paritas web tidak diuji karena `web/` belum ada; akan menjadi lingkup tahap 12.
3. Hasil pengujian membuktikan konsistensi implementasi terhadap spesifikasi dan rubrik simulasi, bukan validitas empiris, diagnosis, atau rekomendasi nyata.
4. Artefak build lokal di `/tmp/opencode` tidak di-commit.

### Langkah berikutnya
- Menunggu instruksi eksplisit pengguna untuk Tahap 11. Jangan lanjut otomatis.

---

## Tahap 11 — Validasi, Statistik, dan Sensitivitas

**Status:** PASS (untuk lingkup tahap 11)
**Tanggal:** Tahap 11

### Pekerjaan yang dilakukan
- Membaca `11_validasi_sensitivitas (1).md`, `00_README (3).md`, `AGENTS.md`, `PROJECT_SPEC.md`, dan state progres sebelum mengubah file.
- Membaca source/header terkait (`candidate.h`, `csv_loader.*`, `m1.*`, `m2.*`, `scoring.*`, `ranking.*`) serta `docs/data_dictionary.md`, `docs/m1_method.md`, dan `docs/m2_method.md`.
- Membuat validator C++17 `tools/validate_stage11.cpp` tanpa Python: memuat CSV 30 record, memeriksa header/field/tipe/rentang/kategori/ID unik/metadata, menjalankan klasifikasi status, memverifikasi agregasi E/P/R dan formula akhir, memeriksa rubrik turunan, normalisasi `max==min`/`max<min`, outlier IQR, tie ID 11/12, dan ranking VALID.
- Menambahkan statistik deskriptif min/max/mean/median/Q1/Q3 serta frekuensi kategori, dan ringkasan skor E/P/R/S.
- Menambahkan analisis sensitivitas sebagai skenario WHAT-IF terpisah dengan bobot berjumlah 100%; bobot baseline tidak diubah.
- Membuat `docs/validation_report.md` dengan hasil aktual, temuan, keterbatasan, dan rekomendasi.
- Menjalankan build normal dan ASan/UBSan dengan `-Wall -Wextra -pedantic`; menyimpan log ringkas ke file.
- Tidak menyentuh tahap 12, tidak mengubah rumus/bobot/dataset, tidak commit/push, dan tidak mengubah pengaturan publikasi.

### File dibuat/diubah
- Dibuat: `tools/validate_stage11.cpp`
- Dibuat: `docs/stage11_validate.log`
- Dibuat: `docs/stage11_asan_validate.log`
- Dibuat: `docs/validation_report.md`
- Diubah: `PROGRESS.md`
- Artefak build lokal (tidak di-commit): `validate_stage11`, `validate_stage11_asan`

### Perintah yang dijalankan
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp tools/validate_stage11.cpp -o validate_stage11
./validate_stage11 > docs/stage11_validate.log 2>&1
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp tools/validate_stage11.cpp -o validate_stage11_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./validate_stage11_asan > docs/stage11_asan_validate.log 2>&1
git status --short
```

### Hasil aktual
- Build normal: **PASS** (exit 0, tanpa warning/error dengan `-Wall -Wextra -pedantic`).
- Validator normal: **PASS** (`BUILD_AND_RUN_EXIT=0`, `SUMMARY checks=29 pass=29 fail=0`).
- Build ASan/UBSan: **PASS** (exit 0, tanpa warning/error).
- Validator ASan/UBSan + leak detection: **PASS** (`ASAN_BUILD_AND_RUN_EXIT=0`, `SUMMARY checks=29 pass=29 fail=0`, tanpa leak/UB terdeteksi).
- Dataset: tepat 30 record, 30 ID unik, `SYNTHETIC`, seed 42, 30 `VALID`, 0 `DATA_INCOMPLETE`, 0 `INVALID`.
- Statistik: pendapatan min 400000/max 4000001/mean 1481666.833333; IPK min 0/max 4/mean 2.949333; E mean 54.5; P mean 54.493333; R mean 37.666667; S min 29/max 90/mean 51.131333.
- Outlier IQR: pendapatan 2 tinggi; IPK 1 rendah; E/P/R/S 0. Sesuai edge case generator, bukan anomali data nyata.
- Normalisasi: `max == min` → 50; `max < min` → NaN; tidak ada skor NaN/INF pada dataset; tidak ada pembagian nol yang diam-diam menjadi 0.
- Formula: agregasi E/P/R dan `S = 0.50E + 0.30P + 0.20R` konsisten; bobot baseline tidak diubah.
- Tie: ID 11 dan 12 memiliki indikator identical dan skor identical; ranking deterministik.
- Sensitivitas WHAT-IF: BASELINE, E60P25R15, E40P35R25, dan EQUAL top-3 = 1,30,13; E40P20R40 top-3 = 1,13,30. Hanya skenario aritmetik terpisah.
- `git status --short` sebelum akhir tahap menunjukkan file tahap 11 belum di-commit; sesuai aturan tanpa persetujuan commit.

### Masalah yang ditemukan dan diperbaiki
- Build pertama gagal karena `classifyCandidate` membutuhkan `std::string&`, sedangkan driver mengirim temporary string. Driver diperbaiki memakai variabel `classifyReason`, lalu build dijalankan ulang.
- Pemeriksaan `max < min` pada awalnya ikut mengharuskan `normalizeBenefit(8,7,7)` NaN, padahal fungsi memang menetapkan 50 untuk semua nilai saat `max == min`. Ekspektasi driver diperbaiki menjadi hanya menguji Kasus `max == min` → 50; build/run diulang dan lolos.

### Batasan
- Hasil hanya untuk 30 data sintetis seed 42; bukan validitas empiris, fairness, diagnosis, keamanan, atau standar profesional.
- Skenario sensitivitas hanya mengubah bobot akhir E/P/R, bukan rubrik indikator atau kuantil wilayah.
- Validator memakai modul aplikasi yang sama, sehingga membuktikan konsistensi implementasi terhadap spesifikasi simulasi, bukan kebenaran kebijakan nyata.
- Publikasi masih `PUBLISH_BLOCKED`; tahap 12 belum dikerjakan.

### Langkah berikutnya
- Tahap 12 telah dikerjakan pada sesi berikutnya; lihat bagian Tahap 12 di bawah.

---

## Tahap 12 — Dokumentasi, Demo, dan Audit Final

**Status:** PASS untuk lingkup lokal tahap 12; **PUBLISH_BLOCKED / DEPLOY_BLOCKED / NOT VERIFIED** untuk publikasi GitHub Pages.
**Tanggal:** 14 Desember 2026 (bukti log: `docs/stage12_final_tests.log`, `docs/stage12_audit.log`).

### Pekerjaan yang dilakukan
- Membaca `12_dokumentasi_demo_audit (3).md`, `00_README (3).md`, `AGENTS.md`, `PROJECT_SPEC.md`, dan state `PROGRESS.md` sebelum mengubah file.
- Membuat demo web statis C++17-facing di `web/`: `index.html`, `style.css`, `app.js`, `dataset.js`.
- Menyisipkan dataset 30 record ke `web/dataset.js` dari CSV dan memastikan JS membaca CSV yang sama dengan program C++17.
- Mengguard kode DOM pada `web/app.js` agar engine dapat di-`require` dari Node untuk test paritas tanpa browser; engine tetap dipakai UI browser.
- Menambah `data-id` pada baris tabel dan menyempurnakan filter pencarian agar hasil search menyembunyikan baris yang tidak cocok.
- Menyalin file web yang sama ke `docs/` sebagai persiapan GitHub Pages bila publikasi disetujui.
- Membuat `tools/test_parity_vectors.cpp` dan `tools/test_web_parity.js`: 10 vektor status/skor yang sama serta kuantil wilayah yang sama untuk C++17 dan web.
- Menjalankan build/test final: build aplikasi, test integrasi normal, test integrasi ASan/UBSan, validator tahap 11, test paritas, syntax check JS, sync file web/docs, dan pemeriksaan jumlah baris dataset.
- Membuat `README.md` berisi tujuan, fitur, kebutuhan C++17, build/run Codespaces, struktur folder, cara memakai dataset, troubleshooting, akses demo, fitur demo, dan batasan demo.
- Membuat `docs/technical_report.md` berisi masalah, kebutuhan, desain IPO/flowchart, struktur data, formula M1/M2/final, generator data, enam materi RPS, implementasi, test, validasi, keterbatasan, dan status publikasi.
- Membuat `docs/demo_guide.md` berisi panduan demo 8–12 menit: build, load 30 data, hitung skor, ranking, search, sorting, pointer, linked list, stack, call stack, save/load, dan demo web.
- Memastikan tabel pemetaan enam materi RPS ke file/fungsi/bukti ada di `docs/technical_report.md` bagian 5.
- Melakukan audit secret/privasi/free-tier dengan regex yang hanya menghitung jumlah kecocokan, tidak mencetak baris yang cocok; log ringkas disimpan ke `docs/stage12_audit.log`.
- Menulis `WEB_DEMO_URL.txt` dengan `DEPLOY_BLOCKED / NOT VERIFIED` karena belum ada persetujuan publikasi dan URL belum diuji.
- Memperbarui `PROGRESS.md` berdasarkan bukti aktual; tidak mengubah bobot, rumus, dataset, atau source algoritma utama.

### File dibuat/diubah
- Dibuat: `README.md`
- Dibuat: `TEST_PARITY.md`
- Dibuat: `WEB_DEMO_URL.txt`
- Dibuat: `docs/demo_guide.md`
- Dibuat: `docs/technical_report.md`
- Dibuat: `docs/stage12_final_tests.log`
- Dibuat: `docs/stage12_audit.log`
- Dibuat: `docs/index.html`, `docs/style.css`, `docs/app.js`, `docs/dataset.js`
- Dibuat: `web/index.html`, `web/style.css`, `web/app.js`, `web/dataset.js`
- Dibuat: `tools/test_parity_vectors.cpp`, `tools/test_web_parity.js`
- Diubah: `PROGRESS.md`
- Tidak ada commit/push/perubahan visibility/aktivasi Pages.

### Perintah yang dijalankan
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp src/history_stack.cpp src/search.cpp src/menu.cpp src/main.cpp -o /tmp/opencode/stage12_k01
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp src/history_stack.cpp src/search.cpp src/menu.cpp tools/test_integration.cpp -o /tmp/opencode/stage12_test_integration
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp src/history_stack.cpp src/search.cpp src/menu.cpp tools/test_integration.cpp -o /tmp/opencode/stage12_test_integration_asan
/tmp/opencode/stage12_k01
/tmp/opencode/stage12_test_integration
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 /tmp/opencode/stage12_test_integration_asan
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp tools/validate_stage11.cpp -o /tmp/opencode/stage12_validate_stage11
/tmp/opencode/stage12_validate_stage11
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp tools/test_parity_vectors.cpp -o /tmp/opencode/stage12_parity_vectors
/tmp/opencode/stage12_parity_vectors > /tmp/opencode/stage12_cpp_vectors.txt
node tools/test_web_parity.js > /tmp/opencode/stage12_js_vectors.txt
cmp /tmp/opencode/stage12_cpp_vectors.txt /tmp/opencode/stage12_js_vectors.txt
node --check web/app.js
node --check web/dataset.js
node --check tools/test_web_parity.js
cmp web/index.html docs/index.html
cmp web/style.css docs/style.css
cmp web/app.js docs/app.js
cmp web/dataset.js docs/dataset.js
wc -l data/dataset_synthetic.csv
git remote -v
git status --short
gh auth status
```
- Audit secret/free-tier dijalankan dengan regex hitung-jejak pada 139 file dari `git ls-files -co --exclude-standard`; detail di `docs/stage12_audit.log`.

### Hasil aktual
- Build aplikasi C++17: **PASS** (exit 0, tanpa warning/error dengan `-Wall -Wextra -pedantic`).
- Smoke aplikasi: **PASS** (exit 0; `Dataset awal dimuat: 30 record, VALID=30.`; menu tampil).
- Build test integrasi normal dan ASan/UBSan: **PASS** (exit 0, tanpa warning/error).
- Test integrasi normal: **PASS** (`79 PASS, 0 FAIL`, exit 0).
- Test integrasi ASan/UBSan + leak detection: **PASS** (`79 PASS, 0 FAIL`, exit 0; tidak ada leak/UB terlapor).
- Validator tahap 11: **PASS** (`SUMMARY checks=29 pass=29 fail=0`, exit 0).
- Build parity C++17: **PASS** (exit 0, tanpa warning/error setelah perbaikan driver).
- Paritas C++17 vs web: **PASS** (`cmp` exit 0; 10 vektor status/skor identik; kuantil wilayah identik).
- Node syntax check: **PASS** (`web/app.js`, `web/dataset.js`, `tools/test_web_parity.js`, exit 0; Node `v24.22.2`).
- Web engine test: **PASS** (dataset JS identik dengan CSV, 30 record, `VALID=30`, ranking top-3 `1,30,13`).
- HTML static check: **PASS** (ID tombol/tabel/form ada; script `dataset.js` dimuat sebelum `app.js`).
- Sync demo `web/` vs `docs/`: **PASS** (empat file identik, `cmp` exit 0).
- Dataset: **PASS** (`wc -l` = 31 baris = 1 header + 30 record).
- Audit secret/privasi: **PASS** (`AUDIT_REAL_TOKEN_PATTERNS=0`, `AUDIT_ASSIGNMENT_CREDENTIAL_PATTERNS=0`, `AUDIT_PRIVATE_KEY_HEADERS=0`, `AUDIT_BEARER_HEADER_PATTERNS=0`, `AUDIT_PERSONAL_EMAIL_PATTERNS=0`, `AUDIT_PHONE_PATTERNS=0`, `AUDIT_NIK_PATTERNS=0`, `AUDIT_SENSITIVE_FILENAMES=0`).
- Audit implementasi/biaya: **PASS** (`AUDIT_PYTHON_IMPLEMENTATION_FILES=0`, `AUDIT_PAID_DEPENDENCY_MANIFESTS=0`, `PAID_SERVICE_CONFIG_PATTERNS=0`; tidak ada layanan/dependency berbayar ditambahkan).
- Remote: **PASS** (`origin` = repository kelompok K01 `ekkypurnama2026-cell/Ekky-Purnama-Sari`).
- Autentikasi GitHub: **PASS** (`gh auth status` terautentikasi; token tidak dicatat di file proyek atau log).
- Persetujuan publikasi: **TIDAK DIBERIKAN**.
- Commit: **NOT RUN**. Push: **NOT RUN**. Aktivasi Pages: **NOT RUN**.
- Uji URL tanpa login: **NOT VERIFIED / DEPLOY_BLOCKED**.
- Uji interaksi browser nyata: **NOT RUN** (tidak ada deployment; engine JS dan struktur HTML/CSS sudah diperiksa statis dan lewat Node).
- Keseluruhan log final: `docs/stage12_final_tests.log` (semua exit 0).

### Defect yang ditemukan dan diperbaiki
- `tools/test_parity_vectors.cpp` awalnya menghasilkan warning `-Wunused-function` untuk helper `wilayahVector`; helper dihapus, build ulang bersih.
- `tools/test_web_parity.js` awalnya salah memuat `./app.js`/`./dataset.js` relatif terhadap `tools/`; diperbaiki menjadi path `web/` dari root repository.
- Daftar sampel kuantil web awalnya memakai 12 nilai, sedangkan driver C++ memakai 9 nilai; diperbaiki menjadi 9 pasangan `(totalLevels, levelIndex)` yang sama.
- Filter pencarian demo web awalnya hanya mengganti isi tabel tanpa menghapus baris non-cocok; ditambahkan `data-id` dan penghapusan baris non-cocok sebelum render hasil.

### Masalah / batasan
- Publikasi repository dan GitHub Pages **tidak dapat dilanjutkan** tanpa persetujuan eksplisit; status `PUBLISH_BLOCKED`.
- `WEB_DEMO_URL.txt` berisi `DEPLOY_BLOCKED / NOT VERIFIED`, bukan URL palsu.
- Demo web adalah HTML/CSS/JavaScript statis, bukan binary C++17 dan bukan backend C++.
- Hasil build/test membuktikan konsistensi implementasi terhadap spesifikasi simulasi, bukan validitas empiris, fairness, diagnosis, atau rekomendasi kebijakan nyata.
- Artefak build lokal di `/tmp/opencode` tidak di-commit.
- File hasil tahap 12 masih untracked di working tree; tidak ada commit sesuai aturan.

### Langkah berikutnya
- Untuk publikasi: minta dan tunggu persetujuan eksplisit persis: **“Saya menyetujui repository kelompok ini dipublikasikan secara public dan demo diterbitkan melalui GitHub Pages. Saya sudah memeriksa bahwa tidak ada data pribadi, token, password, API key, atau secret.”**
- Setelah persetujuan: audit ulang file yang akan dikirim, commit/push ke branch yang benar jika disetujui, aktifkan Pages dari folder `docs/` sesuai izin, tunggu deployment nyata, uji URL tanpa login, lalu perbarui `WEB_DEMO_URL.txt` dan `PROGRESS.md`.
- Jangan mengaktifkan billing/kartu, mengubah visibility, atau pindah hosting berbayar.
