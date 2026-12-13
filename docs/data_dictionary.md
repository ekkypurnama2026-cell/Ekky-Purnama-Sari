# Data Dictionary — Dataset Sintetis K01

> **Kelompok:** K01 — Pengelolaan Data Penerima Beasiswa
> **Tahap:** 03 — Generator 30 data sintetis C++17
> **Sumber data:** `tools/generate_data.cpp`
> **File data:** `data/dataset_synthetic.csv`
> **Jumlah record:** tepat 30
> **Seed default:** `42`
> **Data origin:** `SYNTHETIC`
> **Sifat:** seluruh record fiktif; bukan data mahasiswa, warga, pasien, atau pelanggan nyata.

---

## 1. Metadata Dataset

| Item | Nilai |
|---|---|
| Nama dataset | `dataset_synthetic.csv` |
| Tema | Calon penerima beasiswa |
| Bahasa generator | C++17 |
| Compiler | `g++` |
| Perintah build | `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data` |
| Perintah jalan | `./generate_data` (seed default 42, output `data/dataset_synthetic.csv`) |
| Seed | 42 (default); dapat diubah melalui argumen pertama |
| Output | `data/dataset_synthetic.csv` |
| Baris | 1 header + 30 record = 31 baris |
| Kolom | 15 |
| Reproducible | Ya; seed sama + algoritma sama → file identik |

---

## 2. Definisi Kolom

| No | Kolom | Tipe | Satuan | Rentang / nilai sah | Keterangan |
|---:|---|---|---|---|---|
| 1 | `id` | integer | — | `1..30`, unik | ID record sintetis |
| 2 | `nama` | string | — | `Calon-01`..`Calon-30` | Label fiktif, bukan nama orang nyata |
| 3 | `wilayah` | string | kode | `REGION_01`..`REGION_06` | Kode wilayah sintetis; bukan wilayah geografis nyata |
| 4 | `pendapatan_per_kapita` | integer | Rp/orang/bulan | `>= 0`; dataset aktual `400000..4000001` | Pendapatan per kapita calon |
| 5 | `tanggungan` | integer | orang | `0..7` pada dataset aktual | Jumlah tanggungan selain calon penerima |
| 6 | `kondisi_rumah` | kategori | — | `PERMANEN_LAYAK`, `SEDERHANA_SEMI_PERMANEN`, `TIDAK_LAYAK_DARURAT` | Kondisi rumah |
| 7 | `aset` | kategori | — | `MEMADAI`, `TERBATAS`, `TIDAK_ADA` | Aset produktif/non-esensial |
| 8 | `bantuan_sosial` | kategori | — | `MENERIMA`, `TIDAK_MENERIMA` | Penerimaan bantuan sosial |
| 9 | `ipk` | desimal 2 angka | IPK 0–4 | `0.00..4.00` | Indeks prestasi kumulatif |
| 10 | `prestasi` | kategori | tingkat | `TIDAK_ADA`, `INSTITUSI_PRODI`, `UNIVERSITAS_KABUPATEN`, `PROVINSI`, `NASIONAL_INTERNASIONAL` | Prestasi nonakademik |
| 11 | `kontribusi` | kategori | tingkat | `RENDAH`, `SEDANG`, `TINGGI` | Kontribusi/kegiatan |
| 12 | `generasi_pertama` | kategori | boolean | `YA`, `TIDAK` | Mahasiswa generasi pertama |
| 13 | `belum_pernah_beasiswa` | kategori | boolean | `BELUM_PERNAH`, `PERNAH` | Status riwayat penerimaan beasiswa |
| 14 | `data_origin` | string | — | `SYNTHETIC` | Penanda data sintetis |
| 15 | `seed` | integer | — | `42` pada run baseline | Seed generator |

**Catatan:** pada dataset utama tidak ada nilai `TIDAK_DIKETAHUI` dan tidak ada field kosong. Dataset utama dirancang agar seluruh 30 record berstatus `VALID` menurut aturan `PROJECT_SPEC.md`. Record `DATA_INCOMPLETE`/`INVALID` tidak disamarkan sebagai nol; fixture terpisah untuk pengujian status akan dibuat pada tahap pengujian.

---

## 3. Distribusi Aktual

### 3.1 Frekuensi Wilayah

| Wilayah | Frekuensi |
|---|---:|
| `REGION_01` | 9 |
| `REGION_02` | 7 |
| `REGION_03` | 5 |
| `REGION_04` | 4 |
| `REGION_05` | 3 |
| `REGION_06` | 2 |

Frekuensi ini sengaja berbeda agar aturan kuantil representasi wilayah dapat diuji. Dengan aturan `docs/design.md` Bagian 3.3, tingkat frekuensi `2` dan `3` (terendah) → skor 100; `4` dan `5` (tengah) → skor 50; `7` dan `9` (tertinggi) → skor 0. Pemetaan ini adalah bagian simulasi, bukan representasi geografis Indonesia.

### 3.2 Pita Pendapatan

| Pita | Jumlah |
|---|---:|
| `<= 500.000` | 3 |
| `500.001–1.000.000` | 8 |
| `1.000.001–1.500.000` | 8 |
| `1.500.001–2.500.000` | 7 |
| `2.500.001–4.000.000` | 3 |
| `> 4.000.000` | 1 |

Record ID 1–10 memakai nilai batas persis: `500000`, `500001`, `1000000`, `1000001`, `1500000`, `1500001`, `2500000`, `2500001`, `4000000`, `4000001`.

### 3.3 Kategori

| Kolom | Distribusi aktual |
|---|---|
| `kondisi_rumah` | `PERMANEN_LAYAK` 12; `SEDERHANA_SEMI_PERMANEN` 11; `TIDAK_LAYAK_DARURAT` 7 |
| `aset` | `MEMADAI` 10; `TERBATAS` 9; `TIDAK_ADA` 11 |
| `bantuan_sosial` | `MENERIMA` 14; `TIDAK_MENERIMA` 16 |
| `prestasi` | `TIDAK_ADA` 11; `INSTITUSI_PRODI` 4; `UNIVERSITAS_KABUPATEN` 7; `PROVINSI` 3; `NASIONAL_INTERNASIONAL` 5 |
| `kontribusi` | `RENDAH` 10; `SEDANG` 12; `TINGGI` 8 |
| `generasi_pertama` | `YA` 13; `TIDAK` 17 |
| `belum_pernah_beasiswa` | `BELUM_PERNAH` 12; `PERNAH` 18 |

### 3.4 Tanggungan dan IPK

| Nilai tanggungan | Jumlah |
|---:|---:|
| 0 | 4 |
| 1 | 5 |
| 2 | 4 |
| 3 | 3 |
| 4 | 8 |
| 5 | 1 |
| 6 | 4 |
| 7 | 1 |

IPK aktual berada pada `0.00..4.00`. Nilai `0.00` dan `4.00` sengaja diwakili untuk menguji batas minimum/maksimum.

---

## 4. Hubungan Antarvariabel yang Dibangun

Hubungan berikut adalah **skenario sintetis** untuk membuat data bervariasi dan masuk akal secara cerita. Hubungan ini **bukan bukti kausalitas, bukan kebijakan resmi, dan bukan hasil empiris**.

1. **Wilayah → pendapatan dasar.** Setiap kode wilayah memiliki pendapatan dasar sintetis; pendapatan record diberi variasi acak di sekitar nilai dasar. `REGION_05` memiliki dasar terendah dan `REGION_06` tertinggi. **Pengecualian disengaja:** record ID 1–10 memakai nilai batas pita pendapatan persis untuk menguji rubrik, sehingga pendapatannya tidak mengikuti pola dasar wilayah.
2. **Tingkat pendapatan → tanggungan.** Pendapatan rendah cenderung memiliki tanggungan lebih banyak; pendapatan tinggi cenderung lebih sedikit.
3. **Tingkat pendapatan → kondisi rumah dan aset.** Pendapatan rendah lebih sering berpasangan dengan rumah kurang layak dan aset terbatas/tidak ada; pendapatan tinggi lebih sering layak dan memadai.
4. **Tingkat pendapatan → bantuan sosial dan generasi pertama.** Pendapatan rendah lebih sering menerima bantuan sosial dan lebih sering generasi pertama.
5. **IPK → prestasi → kontribusi.** IPK yang lebih tinggi cenderung berpasangan dengan prestasi lebih tinggi; prestasi yang lebih tinggi cenderung berpasangan dengan kontribusi lebih tinggi. Tetap ada variasi acak agar tidak deterministik sempurna.
6. **Generasi pertama → riwayat beasiswa.** Generasi pertama sedikit lebih sering berstatus belum pernah menerima beasiswa.
7. **Pasangan tie yang disengaja.** Record ID 11 dan ID 12 memiliki seluruh field indikator dan wilayah yang identik; hanya `id` dan `nama` berbeda. Pasangan ini disengaja untuk menguji tie-break ranking (skor akhir sama → E sama → ID menaik).

---

## 5. Alur Generator

1. Inisialisasi `std::mt19937` dengan seed (default 42).
2. Bangun kuota wilayah sintetis: 9, 7, 5, 4, 3, 2 untuk `REGION_01`..`REGION_06`.
3. Acak urutan kuota dengan `std::shuffle`.
4. Hasilkan record ID 1–10 dengan nilai batas pendapatan dan siklus kategori/IPK untuk cakupan edge case.
5. Hasilkan record ID 11 dan ID 13–30 secara probabilistik dengan distribusi bersyarat berdasarkan tingkat pendapatan, IPK, prestasi, dan generasi pertama.
6. Buat ID 12 sebagai salinan indikator ID 11 (pasangan tie) dengan wilayah yang sama.
7. Validasi internal: 30 record, ID unik, nilai non-negatif, IPK 0–4, kategori dikenal, `data_origin=SYNTHETIC`, seed konsisten, semua pita pendapatan dan kategori terwakili, pasangan tie identik.
8. Tulis CSV dengan header lengkap.

Randomisasi memakai seed sehingga hasil reproducible. Pola tidak sepenuhnya deterministik karena record ID 11–30 memakai distribusi probabilistik dan variasi pendapatan; namun seluruh variabel tidak dibangkitkan secara independen.

---

## 6. Asumsi

1. Dataset utama adalah **30 record VALID** untuk baseline; tidak ada `DATA_INCOMPLETE`/`INVALID` di file utama. Pengujian status tidak valid akan memakai fixture terpisah.
2. Kode wilayah (`REGION_01`..`REGION_06`) adalah label sintetis, bukan wilayah administratif/geografis nyata.
3. Nama `Calon-01`..`Calon-30` adalah label fiktif, bukan identitas orang.
4. Rubrik pendapatan mengikuti pita eksplisit pada `PROJECT_SPEC.md` (asumsi #1 masih menunggu persetujuan dosen).
5. Nilai `pendapatan_per_kapita` tidak memiliki batas atas resmi pada spesifikasi; generator membatasi variasi pada kisaran sintetis yang wajar dan rubrik tetap memberi skor 0 untuk nilai `> 4.000.000`.
6. `tanggungan` dibatasi `0..7` pada dataset ini; rubrik tetap memberi skor 100 untuk `>= 6`.
7. Aturan kuantil wilayah mengikuti `docs/design.md` Bagian 3.3; frekuensi wilayah dihitung dari dataset aktif, bukan data geografis.
8. Semua record dibuat dengan `data_origin=SYNTHETIC` dan `seed=42` pada run baseline.
9. Tidak ada pembulatan skor indikator di generator; generator hanya membulatkan nilai IPK ke 2 desimal dan pendapatan ke kelipatan 50.000 untuk kerapian data mentah.

---

## 7. Keterbatasan

- Dataset ini **sintetis dan kecil** (30 record); tidak dapat dipakai untuk klaim validitas empiris, fairness, diagnosis, atau rekomendasi kebijakan.
- Hubungan antarvariabel adalah skenario yang dibangun, bukan kausalitas nyata.
- Frekuensi wilayah hanya berlaku untuk dataset ini; jika record ditambah/dihapus, frekuensi dan skor wilayah harus dihitung ulang.
- Seed 42 menjamin reproducibility untuk algoritma ini; perubahan algoritma/urutan pemanggilan random dapat mengubah hasil.
- Pasangan tie ID 11/12 hanya menguji jalur tie-break tertentu; skenario tie lain perlu diuji pada tahap pengujian.
- File CSV tidak memuat kolom status; status `VALID`/`DATA_INCOMPLETE`/`INVALID` ditentukan oleh aplikasi saat validasi.
- Generator memakai `std::filesystem` untuk membuat direktori output; compiler C++17 modern diperlukan.

---

## 8. Bukti Validasi Aktual

| Pemeriksaan | Perintah | Hasil |
|---|---|---|
| Build bersih | `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data` | **PASS** (`COMPILE_EXIT=0`, tanpa pesan warning/error) |
| Jalan generator | `./generate_data` | **PASS** (`RUN_EXIT=0`, `Validation: PASS`) |
| Jumlah baris | `wc -l data/dataset_synthetic.csv` | **31** (1 header + 30 record) |
| Jumlah record | `grep -cE '^[0-9]+,Calon-' data/dataset_synthetic.csv` | **30** |
| ID unik | `cut -d, -f1 ... \| sort -u \| wc -l` | **30** |
| Metadata | `grep -c ',SYNTHETIC,42$' data/dataset_synthetic.csv` | **30** |
| Nilai negatif | `grep -cE ',-' data/dataset_synthetic.csv` | **0** |
| Reproducibility | jalankan dua kali, lalu `cmp` | **PASS** (`REPRODUCIBLE_EXIT=0`) |
| Cakupan wilayah | ringkasan generator | 6 wilayah, frekuensi 9/7/5/4/3/2 |
| Cakupan pita pendapatan | ringkasan generator | 6/6 pita terwakili |
| Cakupan kategori | ringkasan generator | semua kategori terwakili |
| Pasangan tie | ringkasan generator | ID 11 dan ID 12 identik indikator |

**Log ringkas:** `docs/stage03_build.log`, `docs/stage03_generator_run.log`, `docs/stage03_validation.log`, `docs/stage03_reproducibility.log`, `docs/stage03_distribution.log`.

---

*Dataset ini adalah data simulasi untuk UAS. Jangan menafsirkan hasilnya sebagai kebijakan resmi, diagnosis, jaminan fairness, atau bukti empiris.*
