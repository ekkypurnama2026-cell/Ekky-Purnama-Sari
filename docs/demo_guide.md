# Panduan Demo 8–12 Menit — K01

> Demo ini menampilkan program console C++17 dan menjelaskan batasan demo web statis. Seluruh data fiktif dan bersifat simulasi UAS.

## 0. Menit 0–1: Konteks

Tunjukkan `README.md` dan sebutkan:

- Implementasi utama: C++17 console di `src/`.
- Dataset sintetis: tepat 30 record, fiktif, `data_origin=SYNTHETIC`, seed 42.
- Formula: `S = 0.50E + 0.30P + 0.20R`.
- Demo web di `web/` dan salinan `docs/` hanya antarmuka statis, bukan binary C++17.

## 1. Menit 1–2: Build

Dari root repository:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Isrc \
  src/linked_list.cpp src/csv_loader.cpp src/m1.cpp src/m2.cpp \
  src/ranking.cpp src/scoring.cpp src/history_stack.cpp src/search.cpp \
  src/menu.cpp src/main.cpp -o k01
```

Tunjukkan exit 0 tanpa warning/error. Jelaskan bahwa perintah memakai `-std=c++17 -Wall -Wextra -pedantic`.

## 2. Menit 2–3: Load 30 data

```bash
./k01
```

Tunjukkan baris awal: `Dataset awal dimuat: 30 record, VALID=30.` Jelaskan bahwa loader CSV menolak header salah, field salah, ID duplikat, dan nilai di luar rentang.

## 3. Menit 3–4: Hitung skor

Pilih menu `5`.

Tunjukkan ringkasan: `total=30, VALID=30, DATA_INCOMPLETE=0, INVALID=0`. Soroti satu baris dan jelaskan:

- E dari pendapatan, tanggungan, rumah, aset, bantuan.
- P dari IPK, prestasi, kontribusi.
- R dari frekuensi wilayah, generasi pertama, dan riwayat beasiswa.
- Presisi internal disimpan; tampilan dua desimal.

## 4. Menit 4–5: Ranking dan sorting manual

Pilih menu `6`.

Tunjukkan tiga teratas:

| Peringkat | ID | E | P | R | S |
|---:|---:|---:|---:|---:|---:|
| 1 | 1 | 88.00 | 100.00 | 80.00 | 90.00 |
| 2 | 30 | 75.50 | 94.20 | 80.00 | 82.01 |
| 3 | 13 | 80.00 | 58.10 | 100.00 | 77.43 |

Jelaskan `src/ranking.cpp`: `selectionSortByFinalScore()` adalah Selection Sort manual `O(n²)`, menukar seluruh `Candidate`, tie-break S menurun, E menurun, ID menaik.

## 5. Menit 5–6: Searching manual

Pilih menu `7`.

- Cari ID `11` → satu record.
- Cari wilayah `REGION_01` → sembilan record.
- Cari ID `999` → hasil kosong.

Jelaskan `src/search.cpp`: `linearSearchById()` dan `linearSearchByWilayah()` melakukan traversal linked list satu per satu dengan `Node*`, tanpa `std::find`.

## 6. Menit 6–8: CRUD, pointer, linked list, stack, call stack

1. Pilih `2` untuk tambah record ID `31` dengan data fiktif; gunakan nilai sah.
2. Pilih `5` lalu `6` untuk melihat bahwa dataset berubah dan ranking dihitung ulang.
3. Pilih `8` untuk melihat riwayat; jawab `y` saat diminta undo. Tunjukkan penambahan dibatalkan.
4. Jelaskan `src/linked_list.cpp`: `head_`, `Node* next`, insert/delete head-tengah-tail, update, traverse, count, clear.
5. Jelaskan `src/history_stack.cpp`: `push`, `pop`, `peek`, `isEmpty` LIFO manual, bukan `std::stack`.
6. Jelaskan rantai Call Stack runtime: `main -> runApplication -> rankingMenu -> computeScores -> calculateM1/calculateP/calculateR`, lalu `rankingMenu -> buildRanking -> selectionSortByFinalScore -> morePriority`.

## 7. Menit 8–9: Status data

Tambahkan record dengan `bantuan_sosial=TIDAK_DIKETAHUI` atau ubah field menjadi kategori tak dikenal lewat editor teks pada CSV fixture. Jelaskan:

- Kosong/tidak diketahui menjadi `DATA_INCOMPLETE`, bukan skor 0.
- Nilai di luar rentang/kategori tak dikenal menjadi `INVALID`.
- `INVALID` mengalahkan `DATA_INCOMPLETE`.
- Record bukan `VALID` tidak masuk ranking dan alasannya ditampilkan.

## 8. Menit 9–10: Save/load

1. Pilih `9`, simpan ke `/tmp/k01_demo.csv`. Tunjukkan jumlah record tersimpan.
2. Pilih `10`, muat `/tmp/k01_demo.csv`. Tunjukkan jumlah record dan VALID.
3. Coba memuat `data/fixtures/malformed_row.csv`; tunjukkan gagal dan data aktif tidak berubah (transaksional).

## 9. Menit 10–11: Demo web statis

Buka `web/index.html` melalui server statis lokal atau URL yang valid di `WEB_DEMO_URL.txt`.

Tunjukkan:

- Ringkasan `total=30 | VALID=30`.
- Tombol hitung skor dan ranking.
- Pencarian ID/wilayah.
- Ubah dropdown bantuan sosial menjadi `TIDAK_DIKETAHUI`, tambah record contoh, lalu lihat status `DATA_INCOMPLETE`.
- Reset dataset.

Ulangi batasan: JavaScript statis bukan C++17 runtime; paritas vektor ada di `TEST_PARITY.md`.

## 10. Menit 11–12: Bukti uji dan penutup

Tunjukkan ringkas:

| Bukti | Hasil |
|---|---|
| `docs/stage12_final_tests.log` | build normal dan ASan/UBSan PASS; integrasi 79 PASS/0 FAIL; validator 29/29. |
| `TEST_PARITY.md` | 10 vektor C++ vs web identik; kuantil wilayah identik. |
| `docs/validation_report.md` | statistik, outlier, sensitivitas WHAT-IF, keterbatasan. |
| `WEB_DEMO_URL.txt` | status URL sebenarnya; jangan diklaim aktif jika `DEPLOY_BLOCKED`. |

Tutup dengan pernyataan: hasil hanya simulasi fiktif, bukan kebijakan resmi, bukan bukti empiris, fairness, diagnosis, atau rekomendasi kebijakan.
