# Laporan Teknis Akhir — K01 Pengelolaan Data Penerima Beasiswa

> **Tahap:** 12 — dokumentasi, demo, dan audit final.
> **Status:** Implementasi dan pengujian lokal selesai. Publikasi GitHub Pages **tidak diverifikasi** karena belum ada persetujuan eksplisit; lihat `WEB_DEMO_URL.txt` dan `PROGRESS.md`.

## 1. Ringkasan

K01 mengimplementasikan aplikasi console C++17 untuk mengelola 30 record calon penerima beasiswa sintetis fiktif. Aplikasi menghitung tiga komponen skor E/P/R dan skor akhir `S = 0.50E + 0.30P + 0.20R`, menghasilkan ranking hanya untuk record `VALID`, serta mendemonstrasikan enam materi RPS secara manual.

Demo web statis di `web/` dan salinan `docs/` menyajikan antarmuka uji untuk dataset yang sama. Demo tersebut bukan eksekusi C++17 di browser; C++17 tetap menjadi implementasi utama dan menjadi objek audit.

Seluruh formula dan rubrik adalah simulasi UAS. Tidak ada klaim validitas empiris, fairness, diagnosis, standar keselamatan, atau rekomendasi kebijakan nyata.

## 2. Masalah dan tujuan

Masalah yang diselesaikan:

- Perlunya pengelolaan data kandidat yang konsisten, reproducible, dan dapat diaudit.
- Perlunya klasifikasi data kosong/tidak diketahui tanpa menyamarkannya sebagai nol.
- Perlunya perhitungan skor multi-kriteria dengan bobot eksplisit dan ranking yang deterministik.
- Perlunya bukti bahwa algoritma dasar diimplementasikan manual, bukan sekadar memanggil STL.

Tujuan:

- Aplikasi C++17 modular yang dapat dibangun dengan `g++ -std=c++17 -Wall -Wextra -pedantic`.
- Dataset sintetis tepat 30 record dengan seed default 42.
- Skor E/P/R/S sesuai rubrik dan bobot yang ditetapkan.
- Ranking valid dengan tie-break jelas.
- Demo web statis yang logika numeriknya sepadan dengan C++17.
- Dokumentasi, bukti uji, dan audit akhir yang jujur.

## 3. Kebutuhan

### Fungsional

- Load CSV 30 record dan validasi per baris.
- Menu tampil, tambah, ubah, hapus, hitung skor, ranking, cari, riwayat/undo, simpan, muat, keluar.
- Klasifikasi `VALID`, `DATA_INCOMPLETE`, `INVALID`; `INVALID` mengalahkan `DATA_INCOMPLETE`.
- Perhitungan indikator dan agregasi modul dengan bobot tetap.
- Sorting manual, searching manual, linked list manual, dan stack LIFO manual.
- Save/load CSV transaksional.

### Nonfungsional

- C++17, `g++`, standard library; tanpa Python sebagai implementasi utama.
- Tanpa `std::sort`, `std::find`, `std::list`, atau `std::stack` sebagai pengganti implementasi manual.
- Presisi internal disimpan; tampilan dua desimal.
- Tidak ada secret, kredensial, atau data pribadi di repository.
- Full online/free tier; tanpa layanan berbayar.

## 4. Desain IPO dan flowchart

Detail lengkap ada di `docs/design.md`. Ringkasan:

| Komponen | Input | Proses | Output |
|---|---|---|---|
| Sistem utama | CSV 30 record, input menu, file CSV load | Parse/validasi → klasifikasi status → skor indikator → agregasi E/P/R → S → ranking → search → riwayat → save/load | Daftar record, status, skor, ranking, hasil cari, CSV, log |
| M1-Ekonomi | Pendapatan, tanggungan, rumah, aset, bantuan | Rubrik eksplisit; bobot 40/15/20/15/10 | E |
| M2-Prestasi | IPK, prestasi, kontribusi | IPK/4*100; rubrik eksplisit; bobot 40/40/20 | P |
| M2-Pemerataan | Wilayah, generasi pertama, riwayat beasiswa | Kuantil frekuensi wilayah; bobot 40/30/30 | R |
| Ranking | Record VALID beserta E/P/R/S | Selection Sort manual + tie-break | Daftar peringkat |

`docs/design.md` memuat enam flowchart Mermaid: alur utama, input/validasi, hitung skor, sorting/ranking, searching, dan save/load.

## 5. Struktur data dan pemetaan enam materi RPS

| Materi | File/fungsi utama | Bukti |
|---|---|---|
| Sorting manual | `src/ranking.cpp`: `selectionSortByFinalScore`, `morePriority` | `docs/algorithm_notes.md`, `docs/stage10_test_algorithms.log`, smoke ranking |
| Searching manual | `src/search.cpp`: `linearSearchById`, `linearSearchByWilayah` | `docs/algorithm_notes.md`, uji ID ada/tidak ada dan wilayah |
| Pointer | `src/linked_list.cpp`: `Node* next`, `head_`, pengecekan `nullptr` | `docs/linked_list.md`, uji list kosong/delete semua posisi + ASan |
| Linked List manual | `src/linked_list.cpp`: insert, update, remove, traverse, count, clear | `docs/stage04_test.log`, `docs/stage10_test_linked_list.log` |
| Stack LIFO manual | `src/history_stack.cpp`: push/pop/peek/isEmpty | `docs/stack_filehandling.md`, uji urutan LIFO dan undo |
| Call Stack | `src/main.cpp` → `src/menu.cpp` → `src/scoring.cpp` → `src/m1.cpp`/`src/m2.cpp`/`src/ranking.cpp` | `docs/algorithm_notes.md`, `docs/integration_menu.md`, smoke menu |

## 6. Generator dan dataset

- Source: `tools/generate_data.cpp`, C++17, `std::mt19937`, seed default 42.
- Output: `data/dataset_synthetic.csv`, 1 header + 30 record.
- Metadata: `data_origin=SYNTHETIC`, `seed=42` pada setiap record.
- Semua nama dan wilayah adalah label fiktif.
- Reproducibility: seed sama + algoritma sama menghasilkan file identik; bukti di `docs/stage03_reproducibility.log`.
- Distribusi, hubungan yang dibangun, dan keterbatasan ada di `docs/data_dictionary.md`.

## 7. Formula, status, dan normalisasi

### Bonus dan agregasi

```text
E = 0.40*pendapatan + 0.15*tanggungan + 0.20*rumah + 0.15*aset + 0.10*bantuan
P = 0.40*ipk + 0.40*prestasi + 0.20*kontribusi
R = 0.40*wilayah + 0.30*generasi + 0.30*belum_pernah
S = 0.50*E + 0.30*P + 0.20*R
```

Total bobot tiap modul dan bobot akhir berjumlah 100% dan dijaga dengan `static_assert` pada source.

### Status

- `VALID`: semua field sah; dihitung dan masuk ranking.
- `DATA_INCOMPLETE`: field kosong atau `TIDAK_DIKETAHUI`; skor bukan 0 dan tidak masuk ranking.
- `INVALID`: nilai di luar rentang, format salah, kategori tak dikenal, ID duplikat, atau data bukan `SYNTHETIC`; mengalahkan `DATA_INCOMPLETE`.

### Normalisasi

- Rubrik eksplisit dipakai lebih dulu; tidak ada normalisasi min–maks diam-diam.
- Fungsi generik benefit/cost/urgency tersedia; `max == min` → 50; `max < min` atau input nonfinite → NaN.
- Kuantil wilayah dihitung ulang dari dataset aktif; wilayah dengan frekuensi sama mendapat skor sama.
- Presisi internal `double`; tampilan dua desimal.

Detail: `docs/m1_method.md`, `docs/m2_method.md`, `docs/validation_report.md`.

## 8. Implementasi dan pengujian

### Build/test final tahap 12

Perintah dan exit code aktual ada di `docs/stage12_final_tests.log`.

| Pemeriksaan | Hasil |
|---|---|
| Build aplikasi C++17 | **PASS** — exit 0, tanpa warning/error. |
| Build test integrasi normal | **PASS** — exit 0. |
| Build test integrasi ASan/UBSan | **PASS** — exit 0. |
| Smoke aplikasi | **PASS** — 30 record dimuat, `VALID=30`, exit 0. |
| Test integrasi normal | **PASS** — `79 PASS, 0 FAIL`. |
| Test integrasi ASan/UBSan + leak detection | **PASS** — `79 PASS, 0 FAIL`, tanpa leak/UB terlapor. |
| Validator tahap 11 | **PASS** — 29/29 pemeriksaan. |
| Test paritas C++ vs web | **PASS** — `cmp` exit 0. |
| `node --check` file JS | **PASS** — exit 0. |
| Sync `web/` vs `docs/` | **PASS** — empat file identik. |
| Jumlah baris dataset | **31** — 1 header + 30 record. |

### Cakupan pengujian

- M1/M2, formula akhir, batas rubrik, status, pengecualian ranking, tie ID 11/12.
- CRUD dan undo, save/load transaksional, input salah, EOF, list kosong.
- Validator data: struktur, tipe, rentang, kategori, metadata, outlier, normalisasi, sensitivitas WHAT-IF.
- Paritas 10 vektor numerik/status dan kuantil wilayah; detail di `TEST_PARITY.md`.

## 9. Demo web dan paritas

- Sumber: `web/index.html`, `web/style.css`, `web/app.js`, `web/dataset.js`.
- Pages copy: `docs/index.html`, `docs/style.css`, `docs/app.js`, `docs/dataset.js`.
- Fitur: lihat 30 record, hitung skor, ranking, pencarian ID/wilayah, tambah record contoh, status lengkap/tidak dikenal, reset.
- Batasan: HTML/CSS/JavaScript statis; bukan C++17 runtime dan bukan backend.
- Paritas: 10 vektor C++ dan web menghasilkan status serta skor dua desimal yang identik; lihat `TEST_PARITY.md`.

## 10. Validasi, statistik, sensitivitas

Ringkasan dari `docs/validation_report.md`:

- 30 record `VALID`, 0 `DATA_INCOMPLETE`, 0 `INVALID`.
- Pendapatan min/max/mean: 400000 / 4000001 / 1481666.833333.
- IPK min/max/mean: 0 / 4 / 2.949333.
- E/P/R/S mean: 54.50 / 54.493333 / 37.666667 / 51.131333.
- Outlier IQR: pendapatan 2 tinggi; IPK 1 rendah; E/P/R/S 0.
- Skenario bobot WHAT-IF tidak mengubah bobot baseline; satu skenario mengubah urutan ID 13 dan 30.
- Semua angka adalah karakteristik dataset simulasi, bukan bukti empiris atau kausalitas.

## 11. Audit secret, privasi, dan free tier

- Audit pola token/API key/kunci privat nyata: 0 temuan; log ringkas di `docs/stage12_audit.log`.
- Audit pola assignment kredensial: 0 temuan.
- Nama file sensitif ter-track: 0 temuan.
- Dataset hanya berisi label fiktif `Calon-*` dan `REGION_*`, tanpa identitas pribadi.
- Tidak ada layanan berbayar, database berbayar, API berbayar, domain berbayar, atau dependency berbayar yang ditambahkan.
- `gh auth status` hanya diperiksa untuk status autentikasi; token tidak dicatat di file proyek atau output laporan.
- Tidak ada perubahan visibility, billing, permission organisasi, commit, push, PR, atau aktivasi Pages oleh agen.

## 12. Publikasi dan URL demo

- Remote repository: repository kelompok K01 seperti yang tercantum di `git remote -v`.
- Persetujuan eksplisit untuk publikasi: **tidak diberikan**.
- Commit/push: **NOT RUN** sesuai aturan tanpa persetujuan.
- GitHub Pages: **DEPLOY_BLOCKED / NOT VERIFIED**.
- URL demo: **tidak dibuat dan tidak dikarang**; status ditulis di `WEB_DEMO_URL.txt`.
- Jika dosen/pemilik memberikan persetujuan, langkah lanjutan: audit ulang, commit/push, aktifkan Pages dari branch/folder yang benar, tunggu deployment nyata, uji tanpa login, lalu isi URL aktif di `WEB_DEMO_URL.txt`.

## 13. Keterbatasan dan rekomendasi

### Keterbatasan

- Dataset 30 record sintetis dan satu seed; tidak dapat digeneralisasi.
- Demo web tidak menjalankan C++17.
- Publikasi belum terverifikasi sehingga dosen belum bisa membuka URL.
- Validator memakai modul yang sama dengan aplikasi; membuktikan konsistensi implementasi, bukan kebenaran kebijakan nyata.
- Asumsi rubrik pendapatan dan kuantil tetap tercatat sebagai simulasi; perubahan memerlukan persetujuan dan dokumentasi ulang.

### Rekomendasi

- Pertahankan bobot baseline dan perlakukan sensitivitas hanya sebagai WHAT-IF.
- Jalankan ulang validator bila dataset berubah.
- Sebelum publikasi, minta persetujuan eksplisit, audit secret/data pribadi ulang, lalu verifikasi URL tanpa login.
- Jangan menafsirkan hasil sebagai keputusan beasiswa nyata tanpa validasi data dan kebijakan terpisah.

## 14. Status akhir

- Implementasi C++17, dokumentasi, demo web, paritas, dan audit lokal: **PASS**.
- Publikasi GitHub Pages: **DEPLOY_BLOCKED / NOT VERIFIED**.
- Keseluruhan tahap 12: selesai secara lokal dengan batasan publikasi yang jujur; tidak diklaim selesai untuk publikasi.
