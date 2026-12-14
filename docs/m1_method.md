# Metode M1 — Ekonomi (E) — Tahap 06

> **Kelompok:** K01 — Pengelolaan Data Penerima Beasiswa
> **Lingkup:** modul M1-Ekonomi saja. P (Prestasi), R (Pemerataan), formula akhir, klasifikasi status penuh, dan menu dikerjakan pada tahap 07–08.
> **Bukti:** build `PASS`, unit test `86 PASS / 0 FAIL`, ASan/UBSan+leak `PASS`.

## 1. File implementasi

| File | Isi |
|---|---|
| `src/m1.h` | `ScoreResult`, `M1Result`, konstanta bobot, deklarasi konversi |
| `src/m1.cpp` | konversi generik, fungsi skor per indikator, agregasi M1, penerapan status |
| `tools/test_m1.cpp` | unit test batas, kategori, `max==min`, kosong, status, contoh manual, dataset |

## 2. Rumus M1

```text
E = 0.40*skor_pendapatan
  + 0.15*skor_tanggungan
  + 0.20*skor_rumah
  + 0.15*skor_aset
  + 0.10*skor_bantuan
```

| Indikator | Bobot | Arah/metode | Skor 0–100 |
|---|---:|---|---|
| Pendapatan per kapita | 40% | COST, pita eksplisit | `<=500.000=100`; `>500.000–1.000.000=80`; `>1.000.000–1.500.000=60`; `>1.500.000–2.500.000=40`; `>2.500.000–4.000.000=20`; `>4.000.000=0` |
| Jumlah tanggungan | 15% | BENEFIT, pita eksplisit | `0–1=20`; `2–3=40`; `4–5=70`; `>=6=100` |
| Kondisi rumah | 20% | URGENCY, rubrik | `PERMANEN_LAYAK=20`; `SEDERHANA_SEMI_PERMANEN=60`; `TIDAK_LAYAK_DARURAT=100` |
| Aset produktif/non-esensial | 15% | COST, rubrik | `MEMADAI=0`; `TERBATAS=50`; `TIDAK_ADA=100` |
| Penerimaan bantuan sosial | 10% | CATEGORY, rubrik | `MENERIMA=100`; `TIDAK_MENERIMA=0`; `TIDAK_DIKETAHUI=DATA_INCOMPLETE` |

**Total bobot = 40+15+20+15+10 = 100%.** Nilai dijaga sebagai `double` tanpa pembulatan; pembulatan dua desimal hanya untuk tampilan (mis. `displayRanking`).

## 3. Konversi generik

Fungsi generik tersedia dan diuji, dipakai bila suatu indikator dinyatakan ternormalisasi:

```text
BENEFIT : score = 100 * (x - min) / (max - min)
COST    : score = 100 * (max - x) / (max - min)
URGENCY : diperlakukan seperti BENEFIT
max == min : score = 50 untuk semua record
```

- Input tidak finite atau `max < min` → `NaN`.
- Ordinal urgency level 0–4 → `0, 25, 50, 75, 100`.
- Ordinal cost level 0–4 → `100, 75, 50, 25, 0`.
- Level di luar 0–4 → `NaN`.

Baseline K01 memakai **rubrik eksplisit** untuk kelima indikator M1 (sesuai `PROJECT_SPEC.md` dan `docs/design.md`). Normalisasi min–maks tidak diterapkan pada indikator yang sudah memiliki pita/rubrik eksplisit.

## 4. Penanganan status

Setiap fungsi indikator mengembalikan `ScoreResult { status, score, alasan }`.

| Kasus | Status | Perlakuan |
|---|---|---|
| Pendapatan negatif | `INVALID` | tidak dihitung |
| Tanggungan negatif | `INVALID` | tidak dihitung |
| Kategori kondisi/aset/bantuan tak dikenal | `INVALID` | tidak dihitung |
| Field kategori kosong | `DATA_INCOMPLETE` | tidak dihitung |
| Bantuan `TIDAK_DIKETAHUI` | `DATA_INCOMPLETE` | tidak dihitung |

Aturan prioritas: **INVALID mengalahkan DATA_INCOMPLETE**. Bila M1 tidak valid, `skor_E` dan skor indikator diisi `NaN`, bukan `0`, agar tidak diam-diam dianggap nol. `applyM1`:

- mengembalikan `false` dan menulis `status`/`alasan_status` bila M1 `INVALID`/`DATA_INCOMPLETE`;
- mengembalikan `true` bila M1 `VALID`, tanpa menimpa status non-VALID yang berasal dari modul lain.

## 5. Contoh perhitungan manual

Record contoh: pendapatan `1.000.000`, tanggungan `2`, rumah `SEDERHANA_SEMI_PERMANEN`, aset `TERBATAS`, bantuan `MENERIMA`.

```text
skor_pendapatan = 80   (pita >500.000–1.000.000)
skor_tanggungan = 40   (2–3)
skor_rumah      = 60   (sederhana/semi permanen)
skor_aset       = 50   (terbatas)
skor_bantuan    = 100  (menerima)

E = 0.40*80 + 0.15*40 + 0.20*60 + 0.15*50 + 0.10*100
  = 32 + 6 + 12 + 7.5 + 10
  = 67.5
```

Kasus ekstrem yang diuji:

| Kombinasi | Skor indikator | E |
|---|---|---:|
| Minimum (pendapatan >4jt, tanggungan 0, rumah layak, aset memadai, tidak menerima bantuan) | 0, 20, 20, 0, 0 | **7.0** |
| Maksimum (pendapatan <=500rb, tanggungan >=6, rumah tidak layak, aset tidak ada, menerima bantuan) | 100, 100, 100, 100, 100 | **100.0** |

## 6. Asumsi

1. Pendapatan memakai **pita eksplisit** (asumsi #1 `PROJECT_SPEC.md`, masih menunggu persetujuan dosen). Normalisasi min–maks tidak dipakai untuk pendapatan.
2. IPK tidak termasuk M1; IPK dihitung pada modul P (tahap 07).
3. M1 hanya menilai field ekonomi. Klasifikasi penuh `VALID/DATA_INCOMPLETE/INVALID` yang juga mempertimbangkan P/R dan integrasi akhir dilakukan pada tahap 08.
4. Loader CSV tahap 04/09 belum menerima `TIDAK_DIKETAHUI` untuk bantuan/kategori; fixture status semantik akan ditangani saat klasifikasi status diimplementasikan (tahap 08). Unit test M1 menguji status melalui `Candidate` langsung.
5. Semua nilai adalah simulasi UAS; bukan kebijakan resmi, diagnosis, jaminan fairness, atau bukti empiris.

## 7. Keterbatasan

- Skor M1 bergantung pada rubrik yang disepakati; perubahan rubrik mengubah hasil.
- Belum ada integrasi ke menu, ranking final, atau formula `S`; itu tahap 07–08.
- Tidak ada pembulatan internal; perbandingan floating point memakai toleransi `1e-9` pada pengujian.
- Dataset sintetis 30 record tidak dapat dipakai untuk klaim empiris.

## 8. Bukti pengujian

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp tools/test_m1.cpp -o test_m1
./test_m1
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp tools/test_m1.cpp -o test_m1_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./test_m1_asan
```

| Pemeriksaan | Hasil aktual |
|---|---|
| Build normal | **PASS** (`BUILD_EXIT=0`, tanpa warning/error) |
| Unit test | **PASS** (`86 PASS, 0 FAIL`, `TEST_EXIT=0`) |
| Build ASan/UBSan | **PASS** (`ASAN_BUILD_EXIT=0`) |
| Test ASan/UBSan + leak | **PASS** (`86 PASS, 0 FAIL`, `ASAN_TEST_EXIT=0`, tanpa leak/UB) |
| Dataset 30 record | **PASS**: semua E valid, skor 0–100, agregasi konsisten |

Log: `docs/stage06_build.log`, `docs/stage06_test.log`, `docs/stage06_asan_build.log`, `docs/stage06_asan_test.log`.
