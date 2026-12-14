# Validation Report — Tahap 11

> **Kelompok:** K01 — Pengelolaan Data Penerima Beasiswa
> **Lingkup:** validasi data, statistik deskriptif, dan sensitivitas bobot sebagai skenario WHAT-IF.
> **Dataset:** `data/dataset_synthetic.csv` — 30 record fiktif, `data_origin=SYNTHETIC`, seed 42.
> **Status implementasi:** `PASS` — 29/29 pemeriksaan lolos pada build normal dan build ASan/UBSan.
> **Batasan penting:** seluruh angka berasal dari simulasi UAS. Bukan validitas empiris, bukan bukti fairness, bukan diagnosis, bukan rekomendasi kebijakan, bukan standar keselamatan atau profesional.

## 1. File yang dibuat

| File | Isi |
|---|---|
| `tools/validate_stage11.cpp` | Validator C++17, statistik deskriptif, pengecekan normalisasi/outlier/unit, dan skenario sensitivitas WHAT-IF. |
| `docs/stage11_validate.log` | Log ringkas build/run normal dan seluruh hasil pemeriksaan. |
| `docs/stage11_asan_validate.log` | Log ringkas build/run ASan/UBSan dengan leak detection. |
| `docs/validation_report.md` | Laporan hasil aktual, temuan, keterbatasan, dan rekomendasi. |

Tidak ada bobot baseline yang diubah. Bobot baseline tetap E/P/R = `0.50/0.30/0.20`, E = `40/15/20/15/10`, P = `40/40/20`, R = `40/30/30`.

## 2. Perintah dan hasil aktual

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp tools/validate_stage11.cpp -o validate_stage11
./validate_stage11 > docs/stage11_validate.log 2>&1
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Isrc src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp src/ranking.cpp src/scoring.cpp tools/validate_stage11.cpp -o validate_stage11_asan
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=print_stacktrace=1 ./validate_stage11_asan > docs/stage11_asan_validate.log 2>&1
```

| Pemeriksaan | Hasil aktual |
|---|---|
| Build normal `-Wall -Wextra -pedantic` | **PASS** — exit 0, tanpa warning/error. |
| Validator normal | **PASS** — `SUMMARY checks=29 pass=29 fail=0`, exit 0. |
| Build ASan/UBSan | **PASS** — exit 0. |
| Validator ASan/UBSan + leak detection | **PASS** — `SUMMARY checks=29 pass=29 fail=0`, exit 0, tanpa leak/UB terdeteksi. |

## 3. Hasil validasi data

Semua 30 record berhasil dimuat oleh loader CSV; linked list memiliki 30 node; klasifikasi `computeScores` menghasilkan 30 `VALID`, 0 `DATA_INCOMPLETE`, dan 0 `INVALID`.

| ID | Pemeriksaan | Hasil |
|---:|---|---|
| V11-01 | CSV loader menerima dataset | PASS |
| V11-02 | Tepat 30 record | PASS |
| V11-03 | Jumlah node linked list 30 | PASS |
| V11-04 | Status 30 VALID / 0 incomplete / 0 invalid | PASS |
| V11-05 | ID unik | PASS |
| V11-06 | Metadata `SYNTHETIC`, seed 42, field wajib hadir | PASS |
| V11-07 | Tipe dan rentang numerik sah | PASS |
| V11-08 | Kategori sah; tidak ada angka default diam-diam | PASS |
| V11-09 | Distribusi kategori sesuai data dictionary | PASS |
| V11-10 | Pita pendapatan, tanggungan, batas IPK sesuai data dictionary | PASS |

Kategori tak dikenal tidak diberi angka diam-diam; `classifyCandidate` tetap dipakai sebagai pemeriksa status. Dataset utama tidak mengandung `TIDAK_DIKETAHUI`, sehingga status `DATA_INCOMPLETE` hanya diuji pada fixture tahap sebelumnya, bukan pada file baseline ini.

## 4. Statistik deskriptif

Ringkasan berikut dih validator dari 30 record. Kuartil memakai interpolasi linear; outlier memakai aturan IQR `Q1 - 1.5*IQR` dan `Q3 + 1.5*IQR`.

### 4.1 Data mentah

| Variabel | Min | Max | Mean | Median | Q1 | Q3 | Outlier rendah | Outlier tinggi |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Pendapatan (Rp/orang/bulan) | 400.000 | 4.000.001 | 1.481.666,83 | 1.150.000 | 900.000 | 1.875.000 | 0 | 2 |
| Tanggungan (orang) | 0 | 7 | 3,00 | 3 | 1 | 4 | 0 | 0 |
| IPK (0–4) | 0,00 | 4,00 | 2,9493 | 3,055 | 2,585 | 3,500 | 1 | 0 |

Dua outlier pendapatan tinggi dan satu outlier IPK rendah adalah karakteristik dataset yang sengaja dibangun: batas pita pendapatan diwakili oleh ID 1–10, dan nilai IPK 0,00 serta 4,00 sengaja diwakili untuk menguji batas rubrik. Ini bukan anomali data nyata dan bukan bukti empiris.

### 4.2 Skor modul dan akhir

| Skor | Min | Max | Mean | Median | Q1 | Q3 | Outlier IQR |
|---|---:|---:|---:|---:|---:|---:|---:|
| E | 23,00 | 88,00 | 54,50 | 52,75 | 43,50 | 67,25 | 0 |
| P | 20,00 | 100,00 | 54,4933 | 55,70 | 34,95 | 73,125 | 0 |
| R | 0,00 | 100,00 | 37,6667 | 35,00 | 0,00 | 60,00 | 0 |
| S | 29,00 | 90,00 | 51,1313 | 45,805 | 36,125 | 62,2825 | 0 |

Seluruh skor modul dan akhir berada pada rentang 0–100 dan finite. Nilai ditampilkan lebih dari dua desimal hanya pada laporan statistik audit; tampilan aplikasi tetap 2 desimal dan tidak membulatkan skor indikator sebelum agregasi.

### 4.3 Frekuensi kategori

| Kolom | Distribusi aktual |
|---|---|
| Wilayah | REGION_01=9, REGION_02=7, REGION_03=5, REGION_04=4, REGION_05=3, REGION_06=2 |
| Pita pendapatan | BAND_1=3, BAND_2=8, BAND_3=8, BAND_4=7, BAND_5=3, BAND_6=1 |
| Kondisi rumah | PERMANEN_LAYAK=12, SEDERHANA_SEMI_PERMANEN=11, TIDAK_LAYAK_DARURAT=7 |
| Aset | MEMADAI=10, TERBATAS=9, TIDAK_ADA=11 |
| Bantuan sosial | MENERIMA=14, TIDAK_MENERIMA=16 |
| Prestasi | TIDAK_ADA=11, INSTITUSI_PRODI=4, UNIVERSITAS_KABUPATEN=7, PROVINSI=3, NASIONAL_INTERNASIONAL=5 |
| Kontribusi | RENDAH=10, SEDANG=12, TINGGI=8 |
| Generasi pertama | YA=13, TIDAK=17 |
| Belum pernah beasiswa | BELUM_PERNAH=12, PERNAH=18 |

Skor wilayah berkisar 0–100 dengan mean 31,6667 dan median 0. Enam tingkat frekuensi unik (2,3,4,5,7,9) dibagi aturan kuantil menjadi 2 tingkat terendah → 100, 2 tengah → 50, 2 tertinggi → 0. Wilayah dengan frekuensi sama memperoleh skor sama; ini adalah aturan simulasi, bukan representasi geografis nyata.

## 5. Normalisasi, pembagian nol, dan konsistensi unit

| ID | Pemeriksaan | Hasil |
|---:|---|---|
| V11-11 | Seluruh skor finite, bukan NaN/INF | PASS |
| V11-12 | Skor modul dan akhir berada pada 0–100 | PASS |
| V11-13 | Agregasi E/P/R sesuai bobot modul | PASS |
| V11-14 | Formula akhir `0.50E + 0.30P + 0.20R` konsisten | PASS |
| V11-15 | Skor turunan cocok dengan perhitungan ulang | PASS |
| V11-16 | Rubrik indikator eksplisit konsisten | PASS |
| V11-17 | Batas pita pendapatan 500000/500001/4000000/4000001 benar | PASS |
| V11-18 | `max == min` menghasilkan 50 untuk benefit/cost/urgency | PASS |
| V11-19 | `max < min` menghasilkan NaN, bukan 0 | PASS |
| V11-20 | Pasangan tie ID 11/12 identik dan skor sama | PASS |
| V11-21 | Enam wilayah dengan total 30 record | PASS |
| V11-22 | Ranking hanya memuat 30 record VALID | PASS |
| V11-23 | Urutan ranking deterministik sesuai tie-break | PASS |

Catatan normalisasi:

- Indikator dengan rubrik eksplisit (pendapatan, tanggungan, kondisi rumah, aset, bantuan sosial, prestasi, kontribusi, generasi pertama, riwayat beasiswa) tidak dinormalisasi min–maks diam-diam.
- IPK memakai pembagi tetap 4 sesuai spesifikasi, bukan min–maks antar-30 record.
- `normalizeBenefit`, `normalizeCost`, dan `normalizeUrgency` tersedia generik; `max == min` menghasilkan 50, sedangkan `max < min` atau input nonfinite menghasilkan NaN.
- Pemeriksaan unit: pendapatan dalam Rp/orang/bulan, tanggungan dalam orang, IPK 0–4, semua skor indikator/modul 0–100, dan skor akhir merupakan kombinasi bobot E/P/R. Tidak ada pencampuran unit yang tersirat.

## 6. Hubungan variabel yang sengaja dibangun

Pemeriksaan terhadap `docs/data_dictionary.md` menunjukkan pola yang memang dirancang oleh generator, bukan hubungan kausal:

1. Wilayah memiliki kuota berbeda (9/7/5/4/3/2) agar kuantil representasi dapat diuji.
2. ID 1–10 memakai nilai batas pita pendapatan persis untuk menguji rubrik COST; karena itu pendapatan pada sepuluh record awal tidak sepenuhnya mengikuti pola pendapatan dasar wilayah.
3. ID 11 dan ID 12 memiliki seluruh field indikator identik; keduanya menghasilkan E/P/R/S identik dan menguji tie-break ID menaik. Pemeriksaan V11-20 lolos.
4. Pita pendapatan dan kategori lain terdistribusi sesuai data dictionary (V11-09, V11-10).
5. Skor E/P/R tidak menunjukkan outlier IQR, meskipun data mentah pendapatan/IPK memiliki outlier yang memang disengaja.

Hubunganhi ini hanya karakteristik generator seed 42. Tidak boleh ditafsirkan sebagai kausalitas, validitas empiris, fairness, atau rekomendasi kebijakan.

## 7. Sensitivitas bobot — skenario WHAT-IF terpisah

Skenario berikut hanya mengubah bobot secara hipotetik untuk mengamati perubahan peringkat. Source dan bobot baseline tidak diubah. Urutan ranking dihitung dengan Selection Sort manual dan tie-break yang sama seperti aplikasi.

| Skenario | E | P | R | Top 3 (ID) | Catatan |
|---|---:|---:|---:|---|---|
| BASELINE | 0,50 | 0,30 | 0,20 | 1, 30, 13 | Konfigurasi resmi proyek. |
| E60-P25-R15 | 0,60 | 0,25 | 0,15 | 1, 30, 13 | Top 3 tidak berubah. |
| E40-P35-R25 | 0,40 | 0,35 | 0,25 | 1, 30, 13 | Top 3 tidak berubah. |
| E40-P20-R40 | 0,40 | 0,20 | 0,40 | 1, 13, 30 | Posisi ID 13 dan 30 bertukar. |
| EQUAL | 1/3 | 1/3 | 1/3 | 1, 30, 13 | Top 3 tidak berubah. |

Interpretasi terbatas: pada dataset simulasi ini, ID 1 tetap berada di posisi pertama pada semua skenario. Peningkatan bobot R cukup mengubah urutan dua kandidat berikutnya. Ini adalah sensitivitas aritmetik terhadap bobot, bukan bukti bahwa bobot tertentu lebih adil, lebih akurat, atau lebih layak secara kebijakan.

## 8. Temuan dan keterbatasan

### Temuan

- Dataset baseline memenuhi semua pemeriksaan struktur, tipe, rentang, kategori, metadata, dan status yang diterapkan.
- Formula modul dan formula akhir konsisten dengan bobot yang ditetapkan; tidak ada pembulatan internal sebelum agregasi.
- Rubrik eksplisit dan normalisasi generik terpisah; kasus `max == min` dan `max < min` ditangani eksplisit.
- Outlier pada data mentah sesuai dengan edge case yang memang dibangun di generator.
- Pasangan tie ID 11/12 terverifikasi menghasilkan skor identik.
- Sensitivitas WHAT-IF menunjukkan perubahan urutan kecil pada satu skenario, tanpa mengubah baseline.

### Keterbatasan

- Hanya 30 record sintetis dengan seed 42; tidak dapat digeneralisasi.
- Seed sama + algoritma sama diperlukan untuk reproducibility; perubahan generator dapat mengubah distributions dan hasil.
- Normalisasi/kuantil bergantung pada dataset aktif; menambah atau menghapus record mengharuskan perhitungan ulang.
- Skenario sensitivitas hanya mengubah bobot akhir E/P/R, bukan rubrik indikator atau aturan kuantil.
- Validator memakai modul yang sama dengan aplikasi; ini menguji konsistensi implementasi, bukan validitas kebijakan.
- Tidak ada klaim empiris, kausal, fairness, diagnosis, keamanan, atau standar profesional.

## 9. Rekomendasi

1. Pertahankan bobot baseline dan perlakukan kelima skenario di atas hanya sebagai lampiran analisis WHAT-IF.
2. Simpan log `docs/stage11_validate.log` dan `docs/stage11_asan_validate.log` sebagai bukti tahap 11.
3. Jika dataset diubah, jalankan ulang validator sebelum memperbarui laporan atau demo.
4. Jika asumsi rubrik/kuantil ditinjau dosen, ubah dokumentasi dan minta persetujuan lebih dulu; jangan mengubah angka diam-diam.
5. Pemisahan antara data simulasi dan keputusan nyata harus tetap ditegaskan pada dokumentasi akhir dan demo.

## 10. Status tahap

**PASS** — validator C++17 dibuat, dijalankan, dan diverifikasi dua kali (normal + ASan/UBSan). Semua 29 pemeriksaan lolos pada kedua konfigurasi. Tahap 12 belum dikerjakan pada laporan ini.
