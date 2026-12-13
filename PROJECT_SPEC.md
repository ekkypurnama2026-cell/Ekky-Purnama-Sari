# PROJECT_SPEC — K01 Pengelolaan Data Penerima Beasiswa

> **Tahap:** 01 — Analisis kebutuhan dan spesifikasi
> **Status:** Selesai untuk tahap analisis; **belum ada source code aplikasi** (sesuai batasan tahap 01).
> **Sumber utama:** `01_analisis_spesifikasi (1).md` dan `00_README (3).md`.
> **Catatan sumber:** Tidak ditemukan dokumen pembagian kelompok atau workbook data dictionary terpisah di workspace/repository. Spesifikasi K01 yang tertanam pada file Prompt 01 dijadikan sumber kebenaran. Bila dosen menyediakan workbook resmi, isi spesifikasi ini harus dicocokkan ulang sebelum tahap implementasi.

---

## 1. Ringkasan

Aplikasi console **C++17** untuk mengelola data calon penerima beasiswa sintetis, menghitung skor kelayakan berdasarkan komponen **Ekonomi (E), Prestasi (P), dan Pemerataan (R)**, lalu menampilkan ranking. Program wajib mendemonstrasikan enam materi RPS secara nyata: **Sorting manual, Searching manual, Pointer, Linked List manual, Stack LIFO manual, dan Call Stack**.

Semua data bersifat **fiktif**, tepat **30 record**, dengan **seed default 42**. Skor indikator disimpan presisi internal dan hanya ditampilkan **2 desimal**. Hanya record berstatus **VALID** yang boleh dihitung skor akhirnya dan masuk ranking.

---

## 2. Masalah

Pengelolaan data penerima beasiswa membutuhkan cara yang konsisten, dapat diaudit, dan dapat direproduksi untuk:

- Menyimpan dan mengubah data kandidat (CRUD) secara terstruktur.
- Menghitung skor multi-kriteria dengan bobot dan rubrik yang eksplisit.
- Menangani data yang kosong, tidak diketahui, atau di luar rentang tanpa menyamarkannya sebagai nilai nol.
- Menghasilkan ranking yang transparan, termasuk alasan record tidak masuk ranking.
- Menunjukkan bahwa algoritma dasar (sorting, searching, pointer, linked list, stack, call stack) dipahami dan diimplementasikan manual, bukan sekadar memanggil STL.

---

## 3. Tujuan

1. Menyediakan aplikasi console kecil, modular, dapat dikompilasi dengan `g++ -std=c++17`, dijalankan, diuji, dan didemonstrasikan.
2. Menyimpan tepat 30 record calon penerima beasiswa sintetis yang reproducible (seed 42).
3. Menghitung skor indikator, skor modul E/P/R, dan skor akhir `S = 0.50E + 0.30P + 0.20R` secara benar sesuai rubrik.
4. Menghasilkan ranking yang hanya memuat record VALID, dengan tie-break yang terdefinisi.
5. Menyediakan bukti implementasi dan pengujian untuk enam materi RPS.
6. Menjaga agar seluruh pekerjaan berjalan **online, gratis, dan tanpa secret** sesuai `00_README`.

---

## 4. Aktor

| Aktor | Peran |
|---|---|
| Petugas pengelola beasiswa (operator) | Menjalankan menu, melakukan CRUD, menghitung skor, melihat ranking, mencari, menyimpan/memuat data, melihat riwayat aktivitas. |
| Dosen / penilai / auditor | Memeriksa source C++17, dokumentasi, bukti pengujian, dan demo; memverifikasi bobot, formula, serta pemetaan enam materi RPS. |
| Sistem (aplikasi console) | Memvalidasi input, mengklasifikasikan status record, menghitung skor, mengurutkan, mencari, menyimpan/memuat, dan menampilkan hasil. |
| Dosen/koordinator (keputusan) | Menyetujui asumsi yang belum terdefinisi, termasuk aturan tie kuantil wilayah dan penafsiran label modul. |

---

## 5. Ruang Lingkup

**Termasuk:**
- Dataset sintetis tepat 30 record, `data_origin=SYNTHETIC`, `seed=42`.
- CRUD record pada singly linked list manual.
- Validasi status record (`VALID`, `DATA_INCOMPLETE`, `INVALID`).
- Perhitungan indikator E/P/R dengan bobot tetap.
- Perhitungan skor akhir dan ranking dengan Selection Sort manual.
- Pencarian manual berdasarkan ID dan satu atribut domain.
- Riwayat aktivitas/undo sederhana dengan Stack LIFO manual.
- Save/load CSV.
- Dokumentasi tahapan, desain, metode skor, pengujian, validasi, dan demo.
- Demo web statis sebagai antarmuka uji (bukan pengganti implementasi C++17).

**Tidak termasuk:**
- Koneksi database, backend server, autentikasi pengguna, atau layanan berbayar.
- Penggunaan data nyata mahasiswa/warga/pasien/pelanggan.
- Klaim kebijakan resmi, diagnosis, standar keselamatan, atau validitas empiris.
- Penggantian algoritma manual dengan `std::sort`, `std::find`, `std::list`, atau `std::stack`.

---

## 6. Fitur Inti

1. Tampil dan kelola 30 data kandidat melalui linked list.
2. Tambah, ubah, hapus, dan cari record.
3. Hitung skor indikator, modul E/P/R, dan skor akhir.
4. Tampilkan ranking hanya untuk record VALID.
5. Tampilkan status dan alasan record tidak masuk ranking.
6. Simpan/muat CSV secara transactional.
7. Riwayat aktivitas/undo dengan Stack LIFO.
8. Menu console dengan validasi input dan penanganan error.
9. Bukti runtime Call Stack melalui rantai pemanggilan fungsi bertingkat.

---

## 7. Non-Fitur

- Tidak ada antarmuka grafis desktop, database, API jaringan, atau cloud berbayar.
- Tidak ada machine learning, prediksi, atau rekomendasi kebijakan.
- Tidak ada multiuser, login, atau manajemen hak akses.
- Tidak ada pengganti STL untuk struktur/algoritma wajib.
- Web demo bukan penyimpanan data utama dan bukan penilaian algoritma utama.

---

## 8. Kebutuhan Fungsional

| ID | Kebutuhan |
|---|---|
| FR-01 | Program memuat tepat 30 record sintetis dari `data/dataset_synthetic.csv` dengan validasi per baris. |
| FR-02 | Program menyediakan menu tambah, tampil, ubah, hapus, hitung skor, ranking, cari, riwayat, simpan, muat, keluar. |
| FR-03 | CRUD dilakukan pada singly linked list manual dengan `head` dan `next`, termasuk delete awal/tengah/akhir. |
| FR-04 | Setiap record diklasifikasikan `VALID`, `DATA_INCOMPLETE`, atau `INVALID` sebelum dihitung. |
| FR-05 | Hanya record `VALID` yang dihitung skor akhirnya dan dimasukkan ke ranking. |
| FR-06 | Skor indikator dihitung sesuai arah BENEFIT/COST/URGENCY/CATEGORY dan rubrik kelompok. |
| FR-07 | Skor modul dihitung `M = Σ((bobot/100) × skor_indikator)`; total bobot tiap modul tepat 100%. |
| FR-08 | Skor akhir dihitung `S = 0.50E + 0.30P + 0.20R`. |
| FR-09 | Ranking diurutkan menurun berdasarkan skor akhir dengan tie-break: skor akhir menurun, lalu M1 menurun, lalu ID menaik. |
| FR-10 | Pencarian manual tersedia untuk ID dan satu atribut domain (mis. wilayah). |
| FR-11 | Riwayat aktivitas/undo menggunakan Stack LIFO manual (`push`, `pop`, `peek`, `isEmpty`). |
| FR-12 | Save/load CSV dilakukan transactional; data aktif hanya diganti bila seluruh data valid. |
| FR-13 | Program menampilkan skor komponen, skor akhir, urutan, status, dan alasan pengecualian ranking. |
| FR-14 | Program menangani input nonangka, pilihan menu di luar rentang, string kosong, EOF, dan list kosong tanpa crash/infinite loop. |
| FR-15 | Program menyimpan presisi internal dan menampilkan skor 2 desimal. |

---

## 9. Kebutuhan Nonfungsional

| ID | Kebutuhan |
|---|---|
| NFR-01 | Implementasi utama C++17, compiler `g++`, standard library; tanpa Python sebagai implementasi/generator/validator utama. |
| NFR-02 | Build bersih dengan `g++ -std=c++17 -Wall -Wextra -pedantic` (tanpa error; warning ditinjau). |
| NFR-03 | Modular dan mudah diuji; setiap indikator memiliki fungsi konversi terpisah. |
| NFR-04 | Tidak memakai `std::sort`, `std::find`, `std::list`, atau `std::stack` untuk menggantikan implementasi manual. |
| NFR-05 | Reproducible: seed sama + algoritma sama menghasilkan dataset yang sama. |
| NFR-06 | Tidak ada token, password, API key, secret, atau data pribadi di repository. |
| NFR-07 | Full online dan full gratis; hanya Big Pickle/OpenCode dan kuota gratis Codespaces/GitHub Pages. |
| NFR-08 | Dokumentasi dan hasil uji mencatat `PASS`, `FAIL`, atau `NOT RUN` berdasarkan bukti aktual. |
| NFR-09 | Kode dan output tidak mengklaim validitas empiris, fairness, diagnosis, atau standar profesional. |
| NFR-10 | Pesan error jelas dan tidak menampilkan record parsial sebagai data valid. |

---

## 10. Input — Proses — Output

| Tahap | Uraian |
|---|---|
| **Input** | Dataset CSV 30 record sintetis; input menu dan field dari operator; file CSV untuk load; parameter seed 42 pada generator. |
| **Proses** | Parse dan validasi baris → klasifikasi status → hitung skor indikator → agregasi E/P/R → skor akhir → sorting/ranking → searching → pencatatan riwayat Stack → save/load. |
| **Output** | Daftar record, status dan alasan, skor indikator/modul/akhir (2 desimal), ranking VALID, hasil pencarian, riwayat aktivitas, file CSV tersimpan, log pengujian. |

---

## 11. Definisi Indikator, Bobot, dan Rubrik (disalin dari spesifikasi K01)

**Modul:** M1-Ekonomi (E), M2-Prestasi (P), M2-Pemerataan (R)
**Formula skor akhir:** `S = 0.50E + 0.30P + 0.20R`

| Modul | Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---|---:|---|---|---|
| E | Pendapatan per kapita | 40% | Rp/orang/bulan | COST | <=500.000=100; >500.000–1.000.000=80; >1.000.000–1.500.000=60; >1.500.000–2.500.000=40; >2.500.000–4.000.000=20; >4.000.000=0 |
| E | Jumlah tanggungan selain calon penerima | 15% | orang | BENEFIT | 0–1=20; 2–3=40; 4–5=70; >=6=100 |
| E | Kondisi rumah | 20% | kategori | URGENCY | Permanen/layak=20; sederhana/semi permanen=60; tidak layak/darurat=100 |
| E | Aset produktif/non-esensial | 15% | kategori | COST | Memadai=0; terbatas=50; tidak ada aset relevan=100 |
| E | Penerimaan bantuan sosial | 10% | kategori | CATEGORY | Menerima=100; tidak menerima=0; tidak diketahui=DATA_INCOMPLETE |
| P | IPK | 40% | IPK 0–4 | BENEFIT | IPK/4*100 |
| P | Prestasi nonakademik | 40% | tingkat | BENEFIT | Tidak ada=0; institusi/prodi=25; universitas/kabupaten=50; provinsi=75; nasional/internasional=100 |
| P | Kontribusi/kegiatan | 20% | tingkat | BENEFIT | Rendah/tidak ada=0; sedang=50; tinggi=100 |
| R | Representasi wilayah | 40% | frekuensi wilayah | URGENCY | Frekuensi relatif terendah=100; sedang=50; tertinggi=0; kuantil ditetapkan sebelum pengujian |
| R | Mahasiswa generasi pertama | 30% | boolean | BENEFIT | Ya=100; tidak=0; tidak diketahui=DATA_INCOMPLETE |
| R | Belum pernah menerima beasiswa | 30% | boolean | BENEFIT | Belum pernah=100; pernah=0; tidak diketahui=DATA_INCOMPLETE |

**Verifikasi total bobot:**

| Modul | Perhitungan | Total |
|---|---|---:|
| E | 40 + 15 + 20 + 15 + 10 | 100% |
| P | 40 + 40 + 20 | 100% |
| R | 40 + 30 + 30 | 100% |

**Catatan domain khusus K01 (disalin):** K01 memakai tiga komponen akhir E, P, R. Representasi wilayah dihitung dari frekuensi wilayah dalam dataset sintetis 30 kandidat, bukan representasi geografis Indonesia. Tetapkan kuantil: kelompok frekuensi terendah 100, tengah 50, tertinggi 0; jika frekuensi sama/ukuran kelompok tidak terbagi rata, dokumentasikan aturan tie. Semua data kandidat fiktif.

**Agregasi:** untuk setiap modul, `M = Σ((bobot indikator/100) × skor indikator 0–100)`. Jumlah bobot indikator per modul harus tepat 100%. Formula akhir kelompok diterapkan setelah modul valid.

---

## 12. Aturan Konversi Skor (disalin)

- **BENEFIT:** `score = 100 * (x - min) / (max - min)`.
- **COST:** `score = 100 * (max - x) / (max - min)`.
- **URGENCY:** perlakukan seperti BENEFIT untuk tingkat urgensi (nilai lebih besar = prioritas lebih tinggi).
- Jika `max == min`, tetapkan skor 50 untuk seluruh record indikator tersebut dan jelaskan.
- Ordinal urgency level 0–4: 0, 25, 50, 75, 100. Ordinal cost level 0–4: 100, 75, 50, 25, 0.
- Normalisasi min–maks dilakukan di antara 30 record dalam satu dataset dan satu skenario yang sama. Jangan bandingkan skor lintas kelompok seolah-olah skala mentahnya identik.
- Kategori gunakan rubrik eksplisit per kelompok. Kategori yang belum didefinisikan harus dilaporkan sebagai asumsi yang disetujui sebelum simulasi, bukan diberi angka diam-diam.

---

## 13. Status Record

| Status | Definisi | Perlakuan |
|---|---|---|
| **VALID** | Semua field wajib ada, dapat diparse, berada pada rentang/kategori sah, dan nilai turunan konsisten. | Dihitung skor indikator, skor modul, skor akhir; masuk ranking. |
| **DATA_INCOMPLETE** | Ada field wajib yang kosong atau bernilai "tidak diketahui" (mis. bantuan sosial, generasi pertama, belum pernah menerima beasiswa), sehingga skor tidak dapat ditentukan. | **Tidak** diberi skor 0; **tidak** dihitung; **tidak** masuk ranking. Alasan dicatat. |
| **INVALID** | Nilai di luar rentang sah, tipe/format salah, kategori tidak dikenal, ID duplikat, atau nilai turunan tidak konsisten (mis. IPK < 0 atau > 4, pendapatan negatif, tanggungan negatif). | **Tidak** dihitung; **tidak** masuk ranking. Baris/nomor dan alasan dilaporkan. |

**Aturan prioritas klasifikasi:** bila satu record memiliki pelanggaran INVALID sekaligus field tidak diketahui, status akhirnya **INVALID** (INVALID mengalahkan DATA_INCOMPLETE). Bila tidak ada pelanggaran INVALID tetapi ada field tidak diketahui/kosong, statusnya **DATA_INCOMPLETE**. Selain itu **VALID**.

**Aturan data kosong:** data kosong/tidak diketahui **bukan** nol. Record tidak boleh dimasukkan ke ranking dengan skor 0 hanya karena data hilang.

---

## 14. Pemetaan Enam Materi RPS ke Fungsi Aplikasi

> Tahap 01 belum menulis source code. Nama fungsi di bawah adalah **target fungsi** yang akan diimplementasikan dan diverifikasi pada tahap 02–09 serta dibuktikan pada tahap 10–12.

| # | Materi RPS | Target fungsi / lokasi | Bukti yang direncanakan |
|---|---|---|---|
| 1 | Sorting manual | `selectionSortByFinalScore()` — Selection Sort manual, menukar seluruh record, `O(n²)` | Trace urutan sebelum/sesudah, uji urutan terbalik dan tie. |
| 2 | Searching manual | `linearSearchById()` dan `linearSearchByRegion()` — Linear Search manual, `O(n)` | Uji target ditemukan/tidak ditemukan, ID duplikat/tidak ada. |
| 3 | Pointer | `Candidate*`, `Node* next`, `head`, pemeriksaan `nullptr` sebelum dereference di linked list | Dokumentasi pointer/alamat konseptual, uji list kosong dan delete semua posisi. |
| 4 | Linked List manual | `insertNode()`, `deleteNode()` (awal/tengah/akhir), `traverseList()`, `updateNode()`, `countNodes()`, `clearList()` | Uji 0/1/banyak node, traversal, count, clear, tanpa leak/double free. |
| 5 | Stack LIFO manual | `pushHistory()`, `popHistory()`, `peekHistory()`, `isEmptyHistory()` pada stack array/node manual | Uji urutan LIFO nyata pada riwayat/undo; bedakan dari Call Stack runtime. |
| 6 | Call Stack | Rantai nyata `mainMenu() -> showRanking() -> buildRanking() -> calculateScores()` (dan fungsi bertingkat lain) | Dokumentasi masuk/keluar fungsi sebagai Call Stack runtime; tidak memakai struktur `CallStack` palsu. |

---

## 15. Asumsi yang Perlu Disetujui Sebelum Implementasi

Asumsi berikut dicatat terbuka agar tidak menjadi angka diam-diam. Tahap 01 **tidak** memutuskan implementasi final.

1. **Penilaian pendapatan:** spesifikasi memberi rubrik pita skor eksplisit (COST) sekaligus aturan umum min–maks COST. Usulan: gunakan **rubrik pita eksplisit** untuk pendapatan karena nilainya sudah ditetapkan per rentang; min–maks tidak diterapkan pada indikator yang rubriknya eksplisit. Perlu persetujuan dosen.
2. **IPK:** gunakan formula eksplisit `IPK/4*100` (bukan min–maks), sesuai tabel.
3. **Label modul:** dokumen menulis `M1-Ekonomi (E), M2-Prestasi (P), M2-Pemerataan (R)` (dua label M2). Usulan: perlakukan sebagai tiga blok skor E/P/R; prompt 06 mengerjakan E, prompt 07 mengerjakan P dan R. Perlu konfirmasi agar R tidak terlewat.
4. **Tie kuantil wilayah:** hitung frekuensi tiap wilayah; kelompokkan wilayah berdasarkan nilai frekuensi unik yang diurutkan menaik; bagi tingkat frekuensi menjadi tiga kelompok sedapat mungkin seimbang (terendah = 100, tengah = 50, tertinggi = 0); bila jumlah tingkat frekuensi tidak habis dibagi tiga, sisa dimasukkan ke kelompok tengah; bila hanya ada 1 tingkat frekuensi, semua wilayah = 50 (kasus `max == min`); bila hanya ada 2 tingkat, terendah = 100 dan tertinggi = 0; wilayah dengan frekuensi sama selalu memperoleh skor sama. Rincian di `docs/design.md` Bagian 3.3. Aturan final ditetapkan sebelum pengujian.
5. **Batas pita pendapatan:** interval ditafsirkan setengah terbuka: `<=500.000`, `(500.000, 1.000.000]`, `(1.000.000, 1.500.000]`, `(1.500.000, 2.500.000]`, `(2.500.000, 4.000.000]`, `>4.000.000`.
6. **Tie ranking:** skor akhir menurun, lalu M1/E menurun, lalu ID menaik (default tahap 05), kecuali dosen menetapkan lain.
7. **Pembandingan floating point:** toleransi tie harus ditetapkan pada tahap implementasi (mis. epsilon) agar tie-break konsisten.

---

## 16. Risiko

| Risiko | Dampak | Mitigasi |
|---|---|---|
| Ambiguitas metode skor pendapatan (rubrik vs min–maks) | Skor/ranking berbeda | Catat sebagai asumsi #1 dan minta persetujuan sebelum tahap 06. |
| Label modul ganda "M2" | Komponen R bisa terlewat | Perlakukan E/P/R eksplisit; verifikasi di tahap 06–08. |
| Aturan tie kuantil wilayah tidak jelas | Ranking tidak reproducible | Tetapkan aturan deterministik sebelum pengujian (#4). |
| Normalisasi min–maks bergantung dataset | Skor berubah bila data berubah | Dokumentasikan cakupan normalisasi per dataset; jangan bandingkan lintas kelompok. |
| Data hilang diperlakukan sebagai nol | Ranking menyesatkan | Terapkan status DATA_INCOMPLETE/INVALID secara ketat. |
| Floating point dan pembulatan | Tie-break tidak konsisten | Simpan presisi internal, tampilkan 2 desimal, gunakan toleransi eksplisit. |
| Implementasi tidak sengaja memakai STL terlarang | Melanggar ketentuan RPS | Audit source pada tahap 05 dan 12. |
| Kuota gratis Codespaces/Big Pickle habis | Pekerjaan berhenti | FULL STOP, simpan progres, laporkan; tanpa retry/upgrade. |
| Publikasi tanpa persetujuan | Pelanggaran privasi/ketentuan | Wajib persetujuan eksplisit sebelum push/Pages. |
| Data sintetis disalahartikan sebagai data nyata | Klaim keliru | Dokumentasikan `SYNTHETIC`, seed 42, batasan simulasi. |
| Secret tidak sengaja masuk repo | Kebocoran kredensial | Audit sebelum commit; jangan pernah menyalin secret ke output. |

---

## 17. Batasan

1. Implementasi utama **C++17**, compiler `g++`, standard library; console/menu teks.
2. **Dilarang** memakai `std::sort`, `std::find`, `std::list`, `std::stack` sebagai pengganti algoritma/struktur manual.
3. Dataset **tepat 30 record** sintetis, seluruhnya fiktif, seed default **42**.
4. **Bobot tidak boleh diubah.** Total bobot per modul harus 100%.
5. Skor indikator disimpan tanpa pembulatan; tampilan 2 desimal.
6. Data kosong/tidak diketahui = `DATA_INCOMPLETE`, bukan 0. Nilai di luar rentang = `INVALID`.
7. Hanya `VALID` yang dihitung dan diranking.
8. Full online, full gratis. Hanya **Big Pickle via OpenCode**; tanpa provider/model cadangan.
9. Tanpa token/password/API key/secret di source, konfigurasi, README, commit, atau repository.
10. Tidak ada klaim kebijakan resmi, diagnosis, fairness, atau validitas empiris dari data simulasi.
11. Satu prompt per tahap; baca file sebelum mengubah; jangan menimpa pekerjaan yang ada tanpa pemeriksaan.
12. Reproducibility dan hasil uji harus berdasarkan eksekusi nyata: `PASS`/`FAIL`/`NOT RUN`.

---

## 18. Acceptance Criteria

### 18.1 Acceptance criteria tahap 01

- [x] `PROJECT_SPEC.md` memuat masalah, tujuan, aktor, ruang lingkup, fitur inti, non-fitur, kebutuhan fungsional/nonfungsional, input-proses-output, status data, risiko, batasan, dan acceptance criteria.
- [x] Definisi indikator, satuan, bobot, arah skor, formula, dan catatan khusus K01 disalin tanpa mengubah bobot.
- [x] Tabel pemetaan enam materi RPS ke fungsi aplikasi tersedia.
- [x] Status `VALID`, `DATA_INCOMPLETE`, `INVALID` terdefinisi dan hanya `VALID` dapat dihitung/diranking.
- [x] `AGENTS.md` dan `PROGRESS.md` (12 tahap) dibuat.
- [x] Tidak ada source code fitur aplikasi pada tahap ini.
- [ ] Persetujuan dosen atas asumsi terbuka (Bagian 15) — **menunggu keputusan**, belum diuji.

### 18.2 Acceptance criteria proyek (untuk diverifikasi bertahap)

- [ ] Build bersih `g++ -std=c++17 -Wall -Wextra -pedantic` dan program berjalan.
- [ ] Tepat 30 record sintetis, ID unik, tanpa identitas nyata.
- [ ] Enam materi RPS tampak pada source dan bukti demonstrasi.
- [ ] Bobot E/P/R tetap dan total 100% per modul.
- [ ] Skor indikator presisi internal, tampilan 2 desimal.
- [ ] Hanya record VALID masuk ranking; DATA_INCOMPLETE/INVALID dilaporkan dengan alasan.
- [ ] Ranking memakai Selection Sort manual dan tie-break yang ditetapkan.
- [ ] Searching manual ID dan satu atribut domain berfungsi.
- [ ] Stack LIFO manual berfungsi untuk riwayat/undo; Call Stack runtime terdokumentasi.
- [ ] Save/load CSV transactional dan tahan file rusak/kosong/duplikat.
- [ ] `TEST_PARITY.md` memuat minimal 5 test vector pembanding dengan hasil aktual.
- [ ] `PROGRESS.md` diperbarui; tidak ada klaim selesai bila acceptance gagal.
- [ ] Tidak ada token/password/API key/secret di repository.
- [ ] Persetujuan publikasi diperoleh sebelum push/Pages; `WEB_DEMO_URL.txt` hanya berisi URL yang benar-benar diuji tanpa login.
- [ ] Dokumentasi, laporan teknis, dan panduan demo tersedia.

---

*Dokumen ini adalah hasil Tahap 01. Implementasi, pengujian, dan klaim `PASS` baru boleh dicatat pada tahap berikutnya setelah benar-benar dijalankan.*
