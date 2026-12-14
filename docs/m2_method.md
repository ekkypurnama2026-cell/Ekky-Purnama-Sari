# Metode Modul M2 — Prestasi (P) dan Pemerataan (R)

Dokumen ini menjelaskan implementasi `src/m2.cpp` untuk dataset sintetis K01
(30 kandidat fiktif). Seluruh nilai adalah simulasi, bukan kebijakan resmi,
bukan bukti empiris, dan bukan rekomendasi nyata.

## 1. Formula dan bobot

### M2-Prestasi (P)

```
P = 0.40 * skor_ipk + 0.40 * skor_prestasi + 0.20 * skor_kontribusi
```

| Indikator | Bobot | Satuan | Arah | Rubrik |
|---|---:|---|---|---|
| IPK | 40% | IPK 0–4 | BENEFIT | `skor = IPK / 4 * 100` |
| Prestasi nonakademik | 40% | tingkat | BENEFIT | Tidak ada=0; institusi/prodi=25; universitas/kabupaten=50; provinsi=75; nasional/internasional=100 |
| Kontribusi/kegiatan | 20% | tingkat | BENEFIT | Rendah/tidak ada=0; sedang=50; tinggi=100 |

Total bobot P = 100% (dijaga `static_assert`).

### M2-Pemerataan (R)

```
R = 0.40 * skor_wilayah + 0.30 * skor_generasi + 0.30 * skor_belum_pernah
```

| Indikator | Bobot | Satuan | Arah | Rubrik |
|---|---:|---|---|---|
| Representasi wilayah | 40% | frekuensi wilayah | URGENCY | Frekuensi relatif terendah=100; sedang=50; tertinggi=0 |
| Mahasiswa generasi pertama | 30% | boolean | BENEFIT | Ya=100; tidak=0; tidak diketahui=DATA_INCOMPLETE |
| Belum pernah menerima beasiswa | 30% | boolean | BENEFIT | Belum pernah=100; pernah=0; tidak diketahui=DATA_INCOMPLETE |

Total bobot R = 100% (dijaga `static_assert`).

## 2. Turunan indikator dan satuan

- `skor_ipk` dihitung dari `candidate.ipk` (0–4) dengan pembagi tetap 4.
- `skor_prestasi` dan `skor_kontribusi` memakai peta kategori eksplisit pada
  tabel di atas; tidak ada angka default untuk kategori tak dikenal.
- `skor_generasi` dan `skor_belum_pernah` memakai peta boolean eksplisit.
- `skor_wilayah` dihitung dari frekuensi `candidate.wilayah` di seluruh record
  dataset yang wilayahnya tidak kosong.

Tidak ada pembulatan internal. Nilai disimpan sebagai `double`; tampilan dua
desimal dilakukan pada lapisan ranking/keluaran.

## 3. Konversi dan normalisasi

- M2 tidak memiliki indikator numerik COST maupun ordinal 0–4. Normalisasi
  min–maks BENEFIT untuk IPK direduksi menjadi pembagi tetap 4 karena rentang
  IPK sudah baku 0–4.
- Kasus `max == min` tidak muncul pada M2 karena tidak ada normalisasi
  min–maks terhadap 30 record. Kasus tersebut tetap diimplementasikan dan
  diuji pada modul M1 sesuai standar umum.
- Kategori memakai rubrik eksplisit per kelompok. Kategori kosong atau
  `TIDAK_DIKETAHUI` menghasilkan `DATA_INCOMPLETE`; kategori tak dikenal atau
  nilai IPK di luar 0–4 menghasilkan `INVALID`.
- `INVALID` mengalahkan `DATA_INCOMPLETE` saat beberapa indikator digabung.

## 4. Kuantil frekuensi wilayah

Aturan yang dipakai (menggantikan asumsi #4 pada `PROJECT_SPEC.md`):

1. Hitung frekuensi setiap wilayah tidak kosong pada dataset aktif.
2. Kelompokkan wilayah berdasarkan nilai frekuensi unik, urutkan menaik.
3. Jika hanya satu tingkat frekuensi, semua wilayah mendapat skor 50.
4. Jika tepat dua tingkat, tingkat terendah mendapat 100 dan tertinggi 0.
5. Jika tiga tingkat atau lebih, bagi tingkat frekuensi menjadi tiga kelompok
   berurutan: `lowCount = k / 3` (pembagian bulat), `highCount = k / 3`, dan
   sisanya menjadi kelompok tengah. Sisa pembagian karena itu masuk ke
   kelompok tengah.
6. Tingkat terendah = 100, kelompok tengah = 50, tingkat tertinggi = 0.
7. Wilayah dengan frekuensi sama selalu mendapat skor sama. Nama wilayah hanya
   dipakai untuk pencarian; urutan kemunculan tidak mengubah skor.

Contoh pembagian tingkat frekuensi:

| Jumlah tingkat (`k`) | 100 | 50 | 0 |
|---:|---:|---:|---:|
| 1 | — | semua | — |
| 2 | 1 tingkat | — | 1 tingkat |
| 3 | 1 | 1 | 1 |
| 4 | 1 | 2 | 1 |
| 5 | 1 | 3 | 1 |
| 6 | 2 | 2 | 2 |
| 7 | 2 | 3 | 2 |

Untuk dataset sintetis saat ini, frekuensi wilayah adalah:

| Wilayah | Frekuensi | Skor |
|---|---:|---:|
| REGION_01 | 9 | 0 |
| REGION_02 | 7 | 0 |
| REGION_03 | 5 | 50 |
| REGION_04 | 4 | 50 |
| REGION_05 | 3 | 100 |
| REGION_06 | 2 | 100 |

Enam tingkat frekuensi menghasilkan pembagian 2/2/2. Skor ini dihitung dari
frekuensi dataset simulasi, bukan representasi geografis Indonesia.

## 5. Status dan penanganan data tidak lengkap

- IPK non-finite, negatif, atau > 4: `INVALID`.
- Prestasi/kontribusi kosong: `DATA_INCOMPLETE`; kategori tak dikenal: `INVALID`.
- Generasi/riwayat beasiswa kosong atau `TIDAK_DIKETAHUI`: `DATA_INCOMPLETE`;
  kategori tak dikenal: `INVALID`.
- Wilayah kosong: `DATA_INCOMPLETE`. Wilayah tidak kosong yang tidak ada pada
  tabel frekuensi dataset: `INVALID` (menandakan ketidaksesuaian data).
- Bila status modul bukan `VALID`, seluruh skor indikator dan skor modul diisi
  `NaN`, bukan 0. Record tersebut tidak boleh masuk ranking akhir.
- `applyP`/`applyR` tidak menaikkan status record menjadi `VALID` dan tidak
  menurunkan `INVALID` yang sudah ada menjadi `DATA_INCOMPLETE`.

## 6. Contoh perhitungan manual

Prestasi:

```
IPK 3.50            -> 3.50 / 4 * 100 = 87.5
Prestasi institusi  -> 25
Kontribusi sedang   -> 50
P = 0.40*87.5 + 0.40*25 + 0.20*50 = 35 + 10 + 10 = 55.00
```

Pemerataan (tabel contoh A=1, B=2, C=3; wilayah B mendapat 50):

```
Wilayah B (frekuensi 2) -> 50
Generasi pertama YA     -> 100
Belum pernah beasiswa   -> 100
R = 0.40*50 + 0.30*100 + 0.30*100 = 20 + 30 + 30 = 80.00
```

Nilai ekstrem yang diuji: P minimum 0 dan maksimum 100; R minimum 0 dan
maksimum 100.

## 7. Asumsi dan batasan

1. Dataset tetap 30 record sintetis, seed 42, dan tidak merepresentasikan
   populasi nyata.
2. Aturan kuantil dan tie mengikuti `docs/design.md` Bagian 3.4 serta
   `PROJECT_SPEC.md`. Perubahan aturan harus disetujui sebelum simulasi ulang.
3. Wilayah diperlakukan sebagai kode kategori dataset, bukan wilayah geografis.
4. M2 belum digabung dengan E dan belum membentuk skor akhir
   `S = 0.50E + 0.30P + 0.20R`; integrasi tersebut merupakan tahap berikutnya.
5. Loader CSV belum menerima seluruh nilai `TIDAK_DIKETAHUI`; penanganan status
   semantik penuh pada alur data menyusul pada tahap integrasi.
6. Hasil tidak boleh diklaim sebagai ukuran fairness, validitas empiris, atau
   dasar keputusan nyata.

## 8. Bukti pengujian

Perintah dan log ringkas tersimpan di `docs/stage07_build.log`,
`docs/stage07_test.log`, `docs/stage07_asan_build.log`, dan
`docs/stage07_asan_test.log`.

- Build `g++ -std=c++17 -Wall -Wextra -pedantic`: PASS, tanpa warning.
- Unit test: 140 PASS, 0 FAIL.
- Build dan test ASan/UBSan dengan leak detection: PASS, 140 PASS, 0 FAIL.
- Integrasi dataset: 30 record P dan R valid; agregasi P/R konsisten dengan
  bobot; seluruh skor berada pada 0–100.
