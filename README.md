# README — K01 Pengelolaan Data Penerima Beasiswa

> Kelompok K01 — tugas UAS. Implementasi utama adalah aplikasi console **C++17**; `web/` dan `docs/` berisi demo statis untuk diakses dosen melalui browser. Semua data adalah **30 record sintetis fiktif**, `data_origin=SYNTHETIC`, seed default `42`.

## 1. Tujuan

Aplikasi ini mengelola data calon penerima beasiswa simulasi, menghitung skor Ekonomi (E), Prestasi (P), Pemerataan (R), dan skor akhir `S = 0.50E + 0.30P + 0.20R`, lalu menampilkan ranking yang hanya memuat record `VALID`. Program juga mendemonstrasikan enam materi RPS secara manual: Sorting, Searching, Pointer, Linked List, Stack LIFO, dan Call Stack.

Formula dan rubric adalah rancangan simulasi UAS. Bukan kebijakan resmi, bukan bukti empiris, bukan jaminan fairness, bukan diagnosis, dan bukan rekomendasi kebijakan nyata.

## 2. Fitur

### Aplikasi console C++17

- Memuat `data/dataset_synthetic.csv`: tepat 30 record, ID unik, seed 42.
- Menu: tampil semua record, tambah, ubah, hapus, hitung skor, ranking, cari ID/wilayah, riwayat/undo, simpan CSV, muat CSV, keluar.
- Klasifikasi `VALID`, `DATA_INCOMPLETE`, dan `INVALID`; hanya `VALID` yang dihitung dan diranking.
- Selection Sort manual dengan tie-break: S menurun, E menurun, ID menaik.
- Linear Search manual berdasarkan ID atau wilayah.
- Singly linked list manual dengan `Node* next` dan `head`.
- Stack LIFO manual untuk riwayat dan undo aksi tersnapshot.
- Save/load CSV transaksional; data aktif hanya berubah jika seluruh data valid.
- Presisi internal `double`; tampilan skor dua desimal.

### Demo web statis

- `web/index.html`, `web/style.css`, `web/app.js`, `web/dataset.js`.
- Salinan untuk GitHub Pages di `docs/` dengan isi yang sama.
- Menampilkan 30 data sintetis, status, skor E/P/R/S, ranking, pencarian manual, dan status `DATA_INCOMPLETE`/`INVALID`.
- Dapat menambah satu record contoh untuk melihat bagaimana data tidak lengkap/tidak dikenal ditandai tanpa skor 0.
- **Batasan jujur:** browser menjalankan HTML/CSS/JavaScript statis. Demo tidak mengeksekusi binary C++17 dan bukan backend C++.

## 3. Kebutuhan dan build di GitHub Codespaces

Kebutuhan:

- Compiler `g++` dengan dukungan C++17.
- Standard library C++17.
- Node.js hanya untuk menjalankan test runner paritas web; bukan implementasi utama dan bukan dependency berbayar.
- Tidak ada database, API berbayar, hosting pihak ketiga, atau layanan berlangganan.

Dari root repository:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp \
  src/ranking.cpp src/scoring.cpp src/history_stack.cpp src/search.cpp \
  src/menu.cpp src/main.cpp -o k01
./k01
```

Program otomatis memuat `data/dataset_synthetic.csv` saat startup.

Build generator data:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data
./generate_data
```

Build test utama contoh:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp \
  src/ranking.cpp src/scoring.cpp src/history_stack.cpp src/search.cpp \
  src/menu.cpp tools/test_integration.cpp -o test_integration
./test_integration
```

Bukti build/test aktual tahap 12 ada di `docs/stage12_final_tests.log`.

## 4. Struktur folder

| Path | Isi |
|---|---|
| `src/` | Source C++17: model data, linked list, CSV, M1, M2, scoring, ranking, search, stack, menu. |
| `tools/` | Generator, driver test, validator tahap 11, dan test vektor paritas. |
| `data/dataset_synthetic.csv` | Dataset sintetis tepat 30 record. |
| `data/fixtures/` | Fixture CSV untuk uji baris malformed dan ID duplikat. |
| `docs/` | Dokumen teknis, log, dan salinan demo statis untuk GitHub Pages. |
| `web/` | Sumber demo web statis. |
| `AGENTS.md`, `PROJECT_SPEC.md`, `PROGRESS.md` | Aturan kerja, spesifikasi, dan progres tahapan. |
| `TEST_PARITY.md` | Bukti perbandingan vektor C++17 vs demo web. |
| `WEB_DEMO_URL.txt` | Status URL demo; hanya berisi URL aktif jika benar-benar terverifikasi tanpa login. |

## 5. Cara memakai dataset

- File utama: `data/dataset_synthetic.csv`, header 15 kolom, 1 baris header + 30 record.
- Seluruh record memakai `data_origin=SYNTHETIC` dan `seed=42`.
- Nama `Calon-01` sampai `Calon-30` dan kode `REGION_01` sampai `REGION_06` adalah label fiktif.
- Seed sama + algoritma generator sama menghasilkan file yang sama.
- Jangan memasukkan data pribadi atau identitas nyata ke dataset.
- Detail kolom, distribusi, dan hubungan yang sengaja dibangun ada di `docs/data_dictionary.md`.
- Hasil validasi/statistik ada di `docs/validation_report.md`.

## 6. Panduan singkat demo

1. Jalankan `./k01`.
2. Pilih `5` untuk menghitung skor; perhatikan ringkasan `VALID=30`.
3. Pilih `6` untuk ranking; tiga teratas: ID 1, 30, 13.
4. Pilih `7` lalu `1` untuk cari ID `11`, atau `2` untuk cari wilayah `REGION_01`.
5. Pilih `2` untuk menambah record, lalu `8` untuk melihat riwayat/undo.
6. Pilih `9` untuk menyimpan CSV dan `10` untuk memuat kembali.
7. Tutup dengan `11`.

Panduan 8–12 menit lengkap ada di `docs/demo_guide.md`.

## 7. Mengakses demo web untuk dosen

Dosen cukup membuka URL yang tercantum di `WEB_DEMO_URL.txt`. Jika file menyatakan `DEPLOY_BLOCKED` atau `NOT VERIFIED`, maka URL belum tersedia dan belum diuji; gunakan repository untuk menjalankan C++17 di Codespaces.

Fitur yang bisa dicoba di demo:

- Hitung ulang skor E/P/R/S.
- Tampilkan ranking hanya untuk record `VALID`.
- Cari berdasarkan ID atau wilayah.
- Tambah record contoh dengan `TIDAK_DIKETAHUI` untuk melihat status `DATA_INCOMPLETE`.
- Reset kembali ke 30 record seed 42.

Batasan demo:

- Tidak ada backend C++ dan tidak ada penyimpanan permanen.
- Perubahan di browser bersifat lokal pada sesi halaman dan hilang setelah reset/reload.
- Hasil simulasi tidak dapat dipakai untuk keputusan beasiswa nyata.

## 8. Troubleshooting

| Masalah | Penanganan |
|---|---|
| `g++: command not found` | Pasang/aktifkan toolchain C++17 di Codespaces; gunakan image/lingkungan yang menyediakan `g++`. |
| Program tidak menemukan CSV | Jalankan `./k01` dari root repository karena path dataset relatif terhadap root. |
| Warning/error compile | Gunakan perintah build persis seperti Bagian 3 dan pastikan semua file `src/*.cpp` disertakan. |
| Demo web kosong | Pastikan `dataset.js` dimuat sebelum `app.js`; buka `index.html` melalui server statis atau GitHub Pages. |
| Test parity gagal | Jalankan ulang build `tools/test_parity_vectors.cpp` dan `node tools/test_web_parity.js`; pastikan `web/dataset.js` identik dengan CSV. |
| Repository/URL belum publik | Ikuti `WEB_DEMO_URL.txt` dan `PROGRESS.md`; jangan mengaktifkan billing atau layanan berbayar. |

## 9. Audit dan publikasi

- Audit secret dan data pribadi dilakukan pada tahap 12; hasil ringkas di `docs/stage12_audit.log`.
- `git remote -v` mengarah ke repository kelompok K01.
- Status autentikasi GitHub diperiksa dengan `gh auth status`; token tidak pernah dicatat dalam file atau output proyek.
- Belum ada persetujuan eksplisit untuk publikasi repository/Pages, sehingga tidak ada commit, push, perubahan visibility, atau aktivasi Pages oleh agen pada tahap ini. Status: `PUBLISH_BLOCKED` / `DEPLOY_BLOCKED`.
