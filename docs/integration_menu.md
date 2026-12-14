# Integrasi M1/M2, Skor Akhir, dan Menu Konsol

Dokumen ini menjelaskan hasil Tahap 08 untuk K01. Seluruh nilai berasal dari
dataset sintetis fiktif (30 record, `data_origin=SYNTHETIC`, seed 42). Formula
dan bobot di sini adalah simulasi tugas, bukan kebijakan resmi, diagnosis,
rekomendasi, atau bukti empiris.

## 1. Integrasi modul

| Bagian | File | Peran |
|---|---|---|
| Model data | `src/candidate.h` | Field kandidat, status, dan skor E/P/R/S. |
| Linked list + CRUD | `src/linked_list.*` | `Node* next`, `head_`, insert/update/remove/traverse manual. |
| CSV | `src/csv_loader.*` | Save/load transaksional dengan parser kutip dan escaping. |
| M1-Ekonomi | `src/m1.*` | Konversi indikator E dan agregasi dengan bobot 40/15/20/15/10. |
| M2-Prestasi/Pemerataan | `src/m2.*` | Agregasi P (40/40/20) dan R (40/30/30), kuantil wilayah. |
| Sorting/searching | `src/ranking.*`, `src/search.*` | Selection Sort manual dan Linear Search manual. |
| Riwayat | `src/history_stack.*` | Stack LIFO manual untuk riwayat dan undo sederhana. |
| Integrasi skor | `src/scoring.*` | Klasifikasi status, agregasi E/P/R, dan skor akhir. |
| Menu | `src/menu.cpp`, `src/main.cpp` | Antarmuka konsol dan rantai pemanggilan fungsi. |

Rantai call stack nyata yang dipakai antara lain:
`main -> runApplication -> rankingMenu -> computeScores -> calculateM1/calculateP/calculateR`,
lalu `rankingMenu -> buildRanking -> selectionSortByFinalScore -> morePriority`.
Fungsi `displayExcluded` menampilkan alasan record yang tidak masuk ranking.

## 2. Skor akhir dan aturan status

Skor akhir memakai satu formula kelompok K01:

```
S = 0.50 * E + 0.30 * P + 0.20 * R
```

Presisi `double` disimpan tanpa pembulatan; tampilan memakai dua desimal.
Kuantil wilayah dihitung ulang dari dataset aktif setiap kali `computeScores`
dipanggil, memakai aturan deterministik di `docs/m2_method.md`.

Klasifikasi di `src/scoring.cpp`:

- `VALID`: semua field wajib sah; E, P, R, dan S dihitung; masuk ranking.
- `DATA_INCOMPLETE`: field wajib kosong atau bernilai `TIDAK_DIKETAHUI`,
  termasuk bantuan sosial, generasi pertama, riwayat beasiswa, dan asal data.
  Skor diisi `NaN`, bukan 0.
- `INVALID`: nilai di luar rentang, kategori tak dikenal, data bukan
  `SYNTHETIC`, ID tidak sah, atau ada pelanggaran format. `INVALID` mengalahkan
  `DATA_INCOMPLETE`.

Hanya record `VALID` yang dikumpulkan `buildRanking`. Urutan tie-break:
skor akhir menurun, lalu E menurun, lalu ID menaik, dengan toleransi `1e-9`.

## 3. Menu konsol

Menu yang tersedia: tampil semua record, tambah, ubah, hapus, hitung skor,
ranking, cari (ID/wilayah), riwayat/undo, simpan CSV, muat CSV, dan keluar.

Penanganan input:

- Nonangka dan string kosong ditolak dengan pesan, lalu pengguna diminta ulang.
- Pilihan di luar menu dan mode pencarian di luar menu ditolak tanpa crash.
- EOF menghentikan loop menu.
- List kosong menghasilkan pesan "List kosong", "Ranking kosong", atau ringkasan
  `total=0`, bukan exception.
- Load CSV yang gagal bersifat transaksional: data aktif tidak berubah.
- Undo hanya untuk aksi dengan snapshot (`TAMBAH`, `UBAH`, `HAPUS`).

## 4. Bukti pengujian aktual

Perintah dibangun ulang dari source dengan
`g++ -std=c++17 -Wall -Wextra -pedantic`. Log lengkap:

| Log | Hasil |
|---|---|
| `docs/stage08_build.log` | Build aplikasi `BUILD_EXIT=0`, tanpa warning/error. |
| `docs/stage08_test_build.log` | Build test integrasi `BUILD_EXIT=0`, tanpa warning/error. |
| `docs/stage08_test.log` | `79 PASS, 0 FAIL`, `TEST_EXIT=0`. |
| `docs/stage08_asan_build.log` | Build ASan/UBSan `ASAN_BUILD_EXIT=0`. |
| `docs/stage08_asan_test.log` | `79 PASS, 0 FAIL`, `ASAN_TEST_EXIT=0`; tanpa leak/UB terlapor. |
| `docs/stage08_app_smoke.log` | Aplikasi memuat 30 record, `VALID=30`; ranking 30 record; keluar bersih, `APP_SMOKE_EXIT=0`. |

Cakupan test integrasi mencakup formula dan bobot, klasifikasi status (termasuk
INVALID yang mengalahkan DATA_INCOMPLETE), 30 record dari CSV, konsistensi
`S = 0.50E + 0.30P + 0.20R`, idempotensi perhitungan, urutan Selection Sort,
pengecualian record non-VALID beserta alasannya, seluruh menu, CRUD/undo,
simpan/muat, input salah, EOF, dan list kosong.

Contoh tiga peringkat teratas dari smoke test:

| Peringkat | ID | E | P | R | S |
|---:|---:|---:|---:|---:|---:|
| 1 | 1 | 88.00 | 100.00 | 80.00 | 90.00 |
| 2 | 30 | 75.50 | 94.20 | 80.00 | 82.01 |
| 3 | 13 | 80.00 | 58.10 | 100.00 | 77.43 |

Pasangan tie ID 11 dan 12 tetap berurutan menurut ID (lihat log smoke test).
Tidak ada kategori tak dikenal yang diberi angka default diam-diam.

## 5. Batasan

- Riwayat memakai kapasitas tetap 100 entri; overflow ditolak dengan pesan.
- Undo hanya membatalkan satu aksi terakhir yang memiliki snapshot, bukan
  seluruh sesi.
- Pencarian wilayah memakai kecocokan teks persis, bukan normalisasi nama.
- Simulasi ini tidak dapat dipakai untuk keputusan beasiswa nyata tanpa
  validasi data, kebijakan, dan audit terpisah.
- Artefak build dibuat di `/tmp/opencode`; tidak ada binary baru yang
  ditambahkan ke repository pada tahap ini.
