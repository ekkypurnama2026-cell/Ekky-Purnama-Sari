# TEST_PARITY — C++17 vs Demo Web

> **Tahap:** 12 — audit final.
> **Tujuan:** membuktikan bahwa logika dan rumus pada demo web statis mencerminkan implementasi C++17 untuk vektor uji yang sama.
> **Batasan:** demo web adalah HTML/CSS/JavaScript statis, bukan eksekusi binary C++17, bukan backend C++, dan bukan bukti empiris atau kebijakan nyata.

## 1. Cara uji dijalankan

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp tools/test_parity_vectors.cpp -o /tmp/opencode/stage12_parity_vectors
/tmp/opencode/stage12_parity_vectors > /tmp/opencode/stage12_cpp_vectors.txt
node tools/test_web_parity.js > /tmp/opencode/stage12_js_vectors.txt
cmp /tmp/opencode/stage12_cpp_vectors.txt /tmp/opencode/stage12_js_vectors.txt
node --check web/app.js
node --check web/dataset.js
node --check tools/test_web_parity.js
```

Perintah di atas juga tercatat dengan exit code aktual di `docs/stage12_final_tests.log`.

| Pemeriksaan | Hasil aktual |
|---|---|
| Build C++ test vector dengan `-Wall -Wextra -pedantic` | **PASS** — exit 0, tanpa warning/error. |
| Jalankan C++ test vector | **PASS** — exit 0. |
| `node --check` untuk `web/app.js`, `web/dataset.js`, dan test runner | **PASS** — exit 0. |
| Jalankan test runner web | **PASS** — exit 0; dataset JS identik dengan CSV C++. |
| `cmp` keluaran C++ vs web | **PASS** — exit 0, seluruh baris identik. |
| Salinan `docs/` vs `web/` | **PASS** — `index.html`, `style.css`, `app.js`, `dataset.js` identik. |

## 2. Vektor uji

Semua vektor memakai basis: `pendapatan=500001`, `tanggungan=2`, `rumah=SEDERHANA_SEMI_PERMANEN`, `aset=TERBATAS`, `bantuan=TIDAK_MENERIMA`, `IPK=3.50`, `prestasi=PROVINSI`, `kontribusi=SEDANG`, `generasi=TIDAK`, `belum=PERNAH`, `data_origin=SYNTHETIC`, `seed=42`. Tabel frekuensi wilayah untuk tiap vektor dibangun dari satu record sehingga `REGION_04` memperoleh skor 50 (`max == min`).

| # | ID | Perubahan dari basis | Status | E | P | R | S |
|---:|---:|---|---|---:|---:|---:|---:|
| 1 | 101 | Tidak ada | VALID | 57.50 | 75.00 | 20.00 | 55.25 |
| 2 | 102 | `bantuan_sosial=TIDAK_DIKETAHUI` | DATA_INCOMPLETE | - | - | - | - |
| 3 | 103 | `ipk=4.50` | INVALID | - | - | - | - |
| 4 | 104 | `prestasi=KABUPATEN_TIDAK_DIKENAL` | INVALID | - | - | - | - |
| 5 | 105 | `pendapatan=-1` dan bantuan tidak diketahui | INVALID | - | - | - | - |
| 6 | 106 | Semua indikator ekstrem menguntungkan | VALID | 100.00 | 100.00 | 80.00 | 96.00 |
| 7 | 107 | `ipk=0`, prestasi/kontribusi terendah | VALID | 57.50 | 0.00 | 20.00 | 32.75 |
| 8 | 108 | `pendapatan=4000001` | VALID | 25.50 | 75.00 | 20.00 | 39.25 |
| 9 | 109 | Rumah/aset memadai, prestasi institusi | VALID | 42.00 | 55.00 | 20.00 | 41.50 |
| 10 | 110 | `pendapatan=0`, `ipk=1`, `tanggungan=0` | VALID | 62.50 | 50.00 | 20.00 | 50.25 |

Perbandingan tambahan untuk kuantil frekuensi wilayah:

| Jumlah tingkat | Indeks yang diuji | Skor C++ | Skor web |
|---:|---|---|---|
| 1 | 0 | 50 | 50 |
| 2 | 0, 1 | 100, 0 | 100, 0 |
| 3 | 0, 1, 2 | 100, 50, 0 | 100, 50, 0 |
| 6 | 0, 2, 5 | 100, 50, 0 | 100, 50, 0 |

## 3. Baseline dataset 30 record

Test runner web juga memeriksa:

- `web/dataset.js` identik dengan `data/dataset_synthetic.csv` setelah `trimEnd`.
- Jumlah record tepat 30.
- `summary.valid == 30`, `summary.incomplete == 0`, `summary.invalid == 0`.
- Ranking memuat 30 record dan tiga teratas berturut-turut ID `1`, `30`, `13`.

Hasil: **PASS**.

## 4. Yang tidak diuji

- Eksekusi binary C++17 di browser: **NOT APPLICABLE** — GitHub Pages hanya menyajikan file statis.
- Deployment GitHub Pages dan URL publik: **NOT VERIFIED / DEPLOY_BLOCKED** — tidak ada persetujuan publikasi eksplisit sehingga tidak ada push, perubahan visibility, atau aktivasi Pages.
- Klaim empiris, fairness, diagnosis, atau rekomendasi kebijakan: **NOT APPLICABLE** — seluruh data bersifat sintetis dan fiktif.
