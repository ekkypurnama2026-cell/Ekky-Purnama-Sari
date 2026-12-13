# Desain Sistem — K01 Pengelolaan Data Penerima Beasiswa

> **Tahap:** 02 — IPO, pseudocode, flowchart, struktur data, dan kompleksitas
> **Status:** Dokumen desain selesai; **belum ada source code aplikasi** (sesuai batasan tahap 02).
> **Rujukan:** `PROJECT_SPEC.md`, `AGENTS.md`, `01_analisis_spesifikasi (1).md`, `02_desain_ipo_flowchart (1).md`.
> **Catatan:** Pseudocode dan rancangan `struct` di dokumen ini adalah desain, bukan file program yang dapat dikompilasi.

---

## 1. Keputusan Desain Utama

1. **Tiga blok skor:** spesifikasi menulis `M1-Ekonomi (E)`, `M2-Prestasi (P)`, `M2-Pemerataan (R)`. Untuk kejelasan, desain ini menyebut tiga blok **E**, **P**, dan **R**. Prompt 06 mengimplementasikan E; prompt 07 mengimplementasikan P dan R. Label ganda "M2" tetap dicatat sebagai asumsi terbuka di `PROJECT_SPEC.md`.
2. **Formula akhir:** `S = 0.50E + 0.30P + 0.20R`. Bobot tidak boleh diubah.
3. **Status record:** `VALID`, `DATA_INCOMPLETE`, `INVALID`. Hanya `VALID` yang dihitung dan diranking. `INVALID` mengalahkan `DATA_INCOMPLETE`.
4. **Rubrik eksplisit lebih dulu:** indikator yang sudah memiliki rubrik/pita skor eksplisit memakai rubrik tersebut. Normalisasi min–maks hanya dipakai bila suatu indikator dinyatakan sebagai indikator numerik ternormalisasi. Untuk baseline K01, metode per indikator ditetapkan pada Bagian 3.3 dan asumsi #1–#2 `PROJECT_SPEC.md` tetap perlu persetujuan.
5. **Frekuensi wilayah** dihitung dari dataset aktif (semua record dengan `wilayah` tidak kosong), bukan dari data geografis nyata. Skor wilayah dihitung ulang setiap kali skor dihitung, sehingga perubahan data melalui CRUD tercermin. Baseline parity memakai 30 record.
6. **Tie wilayah** memakai pengelompokan tingkat frekuensi agar wilayah dengan frekuensi sama selalu memperoleh skor sama. Aturan lengkap ada di Bagian 3.3 dan Bagian 8.
7. **Sorting manual:** Selection Sort pada array salinan record `VALID`, menukar **seluruh record**. Linked list tetap menjadi struktur penyimpanan utama.
8. **Tanpa STL terlarang:** tidak memakai `std::sort`, `std::find`, `std::list`, atau `std::stack` untuk menggantikan implementasi manual.

---

## 2. IPO Keseluruhan

| Komponen | Uraian |
|---|---|
| **Input** | Dataset CSV sintetis tepat 30 record (`data_origin=SYNTHETIC`, `seed=42`); input menu dan field dari operator; file CSV untuk load; seed 42 untuk generator; data riwayat dalam stack. |
| **Proses** | Parse dan validasi CSV/input → klasifikasi status → hitung frekuensi wilayah → hitung 11 skor indikator → agregasi E/P/R → skor akhir S → Selection Sort/ranking → Linear Search → catat riwayat Stack → save/load. |
| **Output** | Daftar record dan status; skor indikator, E, P, R, dan S (tampil 2 desimal); ranking hanya VALID; hasil pencarian; riwayat aktivitas/undo; file CSV tersimpan; pesan error yang jelas; log pengujian. |

---

## 3. IPO per Blok Skor

### 3.1 M1 — Ekonomi (E)

| Komponen | Uraian |
|---|---|
| **Input** | `pendapatan_per_kapita`, `tanggungan`, `kondisi_rumah`, `aset`, `bantuan_sosial` dari record `VALID`. |
| **Proses** | Konversi tiap indikator ke skor 0–100 sesuai rubrik; kalikan bobot; jumlahkan. |
| **Rumus** | `E = 0.40*skor_pendapatan + 0.15*skor_tanggungan + 0.20*skor_rumah + 0.15*skor_aset + 0.10*skor_bantuan` |
| **Output** | `skor_E` presisi internal (0–100). |

### 3.2 M2 — Prestasi (P)

| Komponen | Uraian |
|---|---|
| **Input** | `ipk`, `prestasi`, `kontribusi` dari record `VALID`. |
| **Proses** | Konversi tiap indikator ke skor 0–100 sesuai rubrik; kalikan bobot; jumlahkan. |
| **Rumus** | `P = 0.40*skor_ipk + 0.40*skor_prestasi + 0.20*skor_kontribusi` |
| **Output** | `skor_P` presisi internal (0–100). |

### 3.3 M2 — Pemerataan (R)

| Komponen | Uraian |
|---|---|
| **Input** | `wilayah` seluruh dataset aktif, `generasi_pertama`, `belum_pernah_beasiswa` dari record `VALID`. |
| **Proses** | Hitung frekuensi tiap wilayah; kelompokkan wilayah berdasarkan tingkat frekuensi; beri skor kuantil; konversi boolean; kalikan bobot; jumlahkan. |
| **Rumus** | `R = 0.40*skor_wilayah + 0.30*skor_generasi + 0.30*skor_belum_pernah` |
| **Output** | `skor_R` presisi internal (0–100). |

**Aturan kuantil wilayah (ditetapkan sebelum pengujian):**

1. Hitung frekuensi setiap nilai `wilayah` yang tidak kosong pada dataset aktif.
2. Kelompokkan wilayah berdasarkan **nilai frekuensi unik**, urutkan menaik.
3. Bagi tingkat frekuensi menjadi tiga kelompok sedapat mungkin seimbang:
   - tingkat frekuensi terendah → skor `100`;
   - tingkat frekuensi tengah → skor `50`;
   - tingkat frekuensi tertinggi → skor `0`.
4. Bila jumlah tingkat frekuensi tidak habis dibagi tiga, sisa dimasukkan ke kelompok tengah.
5. Bila hanya ada 1 tingkat frekuensi, semua wilayah mendapat `50` (kasus `max == min`).
6. Bila hanya ada 2 tingkat frekuensi, tingkat terendah `100` dan tertinggi `0`.
7. Wilayah dengan frekuensi sama **selalu** memperoleh skor sama; nama wilayah dipakai hanya untuk membuat urutan deterministik saat diperlukan.
8. Aturan ini menggantikan proposal awal pada `PROJECT_SPEC.md` asumsi #4 dan tetap perlu persetujuan dosen sebelum simulasi.

### 3.4 Formula Akhir

| Komponen | Rumus | Output |
|---|---|---|
| Skor akhir | `S = 0.50*E + 0.30*P + 0.20*R` | `skor_akhir` presisi internal (0–100), tampil 2 desimal. |

### 3.5 Metode Konversi per Indikator (Baseline)

| Kode | Field | Bobot | Metode baseline | Kasus batas |
|---|---|---:|---|---|
| E1 | `pendapatan_per_kapita` | 40% | Pita COST eksplisit: `<=500.000=100`; `>500.000–1.000.000=80`; `>1.000.000–1.500.000=60`; `>1.500.000–2.500.000=40`; `>2.500.000–4.000.000=20`; `>4.000.000=0` | Nilai negatif/tidak finite = INVALID |
| E2 | `tanggungan` | 15% | Pita BENEFIT: `0–1=20`; `2–3=40`; `4–5=70`; `>=6=100` | Negatif = INVALID |
| E3 | `kondisi_rumah` | 20% | Rubrik URGENCY: `PERMANEN_LAYAK=20`; `SEDERHANA_SEMI_PERMANEN=60`; `TIDAK_LAYAK_DARURAT=100` | Kategori tak dikenal = INVALID |
| E4 | `aset` | 15% | Rubrik COST: `MEMADAI=0`; `TERBATAS=50`; `TIDAK_ADA=100` | Kategori tak dikenal = INVALID |
| E5 | `bantuan_sosial` | 10% | Rubrik CATEGORY: `MENERIMA=100`; `TIDAK_MENERIMA=0` | `TIDAK_DIKETAHUI` = DATA_INCOMPLETE |
| P1 | `ipk` | 40% | `IPK/4*100` | `<0` atau `>4` = INVALID |
| P2 | `prestasi` | 40% | Rubrik BENEFIT: `TIDAK_ADA=0`; `INSTITUSI_PRODI=25`; `UNIVERSITAS_KABUPATEN=50`; `PROVINSI=75`; `NASIONAL_INTERNASIONAL=100` | Kategori tak dikenal = INVALID |
| P3 | `kontribusi` | 20% | Rubrik BENEFIT: `RENDAH=0`; `SEDANG=50`; `TINGGI=100` | Kategori tak dikenal = INVALID |
| R1 | `wilayah` | 40% | Kuantil frekuensi wilayah (Bagian 3.3) | Wilayah kosong = DATA_INCOMPLETE |
| R2 | `generasi_pertama` | 30% | `YA=100`; `TIDAK=0` | `TIDAK_DIKETAHUI` = DATA_INCOMPLETE |
| R3 | `belum_pernah_beasiswa` | 30% | `BELUM_PERNAH=100`; `PERNAH=0` | `TIDAK_DIKETAHUI` = DATA_INCOMPLETE |

**Catatan:** kaidah umum BENEFIT/COST/URGENCY, ordinal 0–4, dan `max == min → 50` tetap diimplementasikan sebagai fungsi konversi generik. Kaidah tersebut dipakai bila suatu indikator di masa depan dinyatakan ternormalisasi; baseline K01 memakai rubrik eksplisit di atas.

---

## 4. Struktur Data

### 4.1 `Candidate`

Rancangan field (bukan file source):

```text
struct Candidate:
    int id
    string nama
    string wilayah

    double pendapatan_per_kapita
    int tanggungan
    string kondisi_rumah
    string aset
    string bantuan_sosial

    double ipk
    string prestasi
    string kontribusi

    string generasi_pertama
    string belum_pernah_beasiswa

    double skor_pendapatan, skor_tanggungan, skor_rumah, skor_aset, skor_bantuan
    double skor_ipk, skor_prestasi, skor_kontribusi
    double skor_wilayah, skor_generasi, skor_belum_pernah

    double skor_E, skor_P, skor_R, skor_akhir
    int frekuensi_wilayah          // derivat, diisi saat skor dihitung

    Status status                   // VALID, DATA_INCOMPLETE, INVALID
    string alasan_status
    string data_origin              // harus SYNTHETIC
    int seed                         // 42
```

**Nilai kanonik kategori** (disimpan sebagai string terkontrol, bukan teks bebas):

| Field | Nilai sah |
|---|---|
| `kondisi_rumah` | `PERMANEN_LAYAK`, `SEDERHANA_SEMI_PERMANEN`, `TIDAK_LAYAK_DARURAT` |
| `aset` | `MEMADAI`, `TERBATAS`, `TIDAK_ADA` |
| `bantuan_sosial` | `MENERIMA`, `TIDAK_MENERIMA`, `TIDAK_DIKETAHUI` |
| `prestasi` | `TIDAK_ADA`, `INSTITUSI_PRODI`, `UNIVERSITAS_KABUPATEN`, `PROVINSI`, `NASIONAL_INTERNASIONAL` |
| `kontribusi` | `RENDAH`, `SEDANG`, `TINGGI` |
| `generasi_pertama` | `YA`, `TIDAK`, `TIDAK_DIKETAHUI` |
| `belum_pernah_beasiswa` | `BELUM_PERNAH`, `PERNAH`, `TIDAK_DIKETAHUI` |

### 4.2 `Node` dan Linked List

```text
struct Node:
    Candidate data
    Node* next

struct LinkedList:
    Node* head
    int count
```

**Penggunaan pointer dan invariant:**

- `head` menunjuk node pertama atau `nullptr` bila list kosong.
- `next` menunjuk node berikutnya atau `nullptr` di akhir list.
- Setiap akses dereference didahului pemeriksaan `curr != nullptr`.
- `count` dipelihara pada setiap insert/delete sehingga jumlah node dapat dibaca O(1); traversal tetap O(n).
- Operasi: insert (awal/tengah/akhir), traverse/display, cari node, update, delete awal/tengah/akhir, count, dan `clear`/destructor untuk mencegah memory leak.
- Tidak ada pointer dangling: node yang dihapus dilepas setelah `next` disimpan, lalu `delete`; `head`/`prev->next` diperbarui.

### 4.3 Stack Riwayat dan `HistoryEntry`

```text
struct HistoryEntry:
    string aksi
    string detail
    bool punya_snapshot
    Candidate snapshot

struct StackNode:
    HistoryEntry data
    StackNode* top_next

struct Stack:
    StackNode* top
    int count
```

**Desain:** stack berbasis node dengan pointer `top`; `push`, `pop`, dan `peek` O(1). Stack menyimpan riwayat aktivitas dan snapshot record untuk undo sederhana. Struktur ini adalah **Stack data aplikasi**, berbeda dari **Call Stack runtime** yang dibentuk oleh pemanggilan fungsi bertingkat.

### 4.4 `Dataset`

```text
struct Dataset:
    LinkedList candidates
    Stack riwayat
    string data_origin      // SYNTHETIC
    int seed                // 42
```

---

## 5. Menu Aplikasi

| No | Menu | Aksi | Struktur/Algoritma |
|---:|---|---|---|
| 1 | Tampil semua record | Traverse dan tampilkan tabel record, status, dan alasan | Linked list traversal |
| 2 | Tambah record | Input field, validasi, insert ke list | Linked list insert, validasi |
| 3 | Ubah record | Cari ID, input field baru, validasi, update | Linear Search + update |
| 4 | Hapus record | Cari ID, konfirmasi, delete node | Linear Search + delete |
| 5 | Hitung skor | Klasifikasi, hitung E/P/R/S | Fungsi konversi per indikator |
| 6 | Ranking | Selection Sort record VALID, tampil ranking | Selection Sort manual |
| 7 | Cari | Cari berdasarkan ID atau wilayah | Linear Search manual |
| 8 | Riwayat/undo | Lihat riwayat, undo aksi terakhir | Stack LIFO manual |
| 9 | Simpan CSV | Simpan dataset ke file | File handling |
| 10 | Muat CSV | Load transactional dari file | File handling + validasi |
| 11 | Keluar | Bersihkan memori dan keluar | Destructor/clear |

Menu harus menangani input nonangka, pilihan di luar rentang, string kosong, EOF, dan list kosong tanpa crash/infinite loop.

---

## 6. Pseudocode

### 6.1 Alur Utama

```text
procedure main():
    Dataset dataset
    inisialisasi list kosong dan stack kosong
    ulangi:
        tampilkan menu
        baca pilihan
        jika pilihan tidak valid:
            tampilkan error
            lanjut
        jika pilihan == TAMPIL:
            traverse dan tampilkan semua record
        selain itu jika pilihan == TAMBAH:
            inputCandidateBaru(dataset)
        selain itu jika pilihan == UBAH:
            ubahCandidate(dataset)
        selain itu jika pilihan == HAPUS:
            hapusCandidate(dataset)
        selain itu jika pilihan == HITUNG:
            calculateScores(dataset)
        selain itu jika pilihan == RANKING:
            showRanking(dataset)
        selain itu jika pilihan == CARI:
            searchMenu(dataset)
        selain itu jika pilihan == RIWAYAT:
            riwayatMenu(dataset)
        selain itu jika pilihan == SIMPAN:
            saveCsv(dataset, path)
        selain itu jika pilihan == MUAT:
            loadCsvTransactional(dataset, path)
        selain itu jika pilihan == KELUAR:
            clearList(dataset.candidates)
            clearStack(dataset.riwayat)
            berhenti
    sampai pengguna keluar atau EOF
```

### 6.2 Load CSV Transactional

```text
function loadCsvTransactional(dataset, path):
    buka file(path)
    jika file tidak ada/tidak dapat dibaca: laporkan error; return gagal
    baca header; validasi jumlah dan nama kolom yang wajib
    LinkedList temp = kosong
    nomorBaris = 1
    selama ada baris:
        nomorBaris = nomorBaris + 1
        pecah baris menjadi field dengan aturan CSV escaping
        jika jumlah field salah:
            laporkan nomorBaris; clearList(temp); return gagal
        parse field numerik
        jika parse gagal:
            laporkan nomorBaris; clearList(temp); return gagal
        jika ID duplikat di temp:
            laporkan nomorBaris; clearList(temp); return gagal
        Candidate c = field yang sudah diparse
        c.status, c.alasan_status = classify(c)
        append c ke temp
    jika jumlah record bukan 30 dan mode baseline:
        laporkan; clearList(temp); return gagal
    clearList(dataset.candidates)
    dataset.candidates = temp
    push riwayat "LOAD <path>"
    return berhasil
```

**Catatan:** kegagalan struktural membatalkan seluruh load. Record dengan status semantik `DATA_INCOMPLETE`/`INVALID` boleh dimuat untuk inspeksi, tetapi tidak pernah dihitung/diranking. Dataset baseline harus 30 record `VALID`.

### 6.3 Klasifikasi Status

```text
function classify(c):
    alasan_invalid = ""
    alasan_incomplete = ""

    jika c.id <= 0: alasan_invalid = "ID tidak sah"
    jika c.nama kosong: alasan_incomplete = "Nama kosong"
    jika c.wilayah kosong: alasan_incomplete = "Wilayah kosong"

    jika c.pendapatan tidak dapat diparse: alasan_incomplete = "Pendapatan kosong"
    selain itu jika c.pendapatan < 0 atau tidak finite: alasan_invalid = "Pendapatan negatif/tidak finite"

    jika c.tanggungan tidak dapat diparse: alasan_incomplete = "Tanggungan kosong"
    selain itu jika c.tanggungan < 0: alasan_invalid = "Tanggungan negatif"

    jika c.kondisi_rumah kosong: alasan_incomplete = "Kondisi rumah kosong"
    selain itu jika bukan nilai kanonik: alasan_invalid = "Kategori kondisi rumah tidak dikenal"

    jika c.aset kosong: alasan_incomplete = "Aset kosong"
    selain itu jika bukan nilai kanonik: alasan_invalid = "Kategori aset tidak dikenal"

    jika c.bantuan_sosial == "TIDAK_DIKETAHUI": alasan_incomplete = "Bantuan sosial tidak diketahui"
    selain itu jika bukan "MENERIMA"/"TIDAK_MENERIMA": alasan_invalid = "Kategori bantuan tidak dikenal"

    jika c.ipk tidak dapat diparse: alasan_incomplete = "IPK kosong"
    selain itu jika c.ipk < 0 atau c.ipk > 4: alasan_invalid = "IPK di luar 0..4"

    jika c.prestasi kosong: alasan_incomplete = "Prestasi kosong"
    selain itu jika bukan nilai kanonik: alasan_invalid = "Kategori prestasi tidak dikenal"

    jika c.kontribusi kosong: alasan_incomplete = "Kontribusi kosong"
    selain itu jika bukan nilai kanonik: alasan_invalid = "Kategori kontribusi tidak dikenal"

    jika c.generasi_pertama == "TIDAK_DIKETAHUI": alasan_incomplete = "Generasi pertama tidak diketahui"
    selain itu jika bukan "YA"/"TIDAK": alasan_invalid = "Nilai generasi pertama tidak dikenal"

    jika c.belum_pernah_beasiswa == "TIDAK_DIKETAHUI": alasan_incomplete = "Status beasiswa tidak diketahui"
    selain itu jika bukan "BELUM_PERNAH"/"PERNAH": alasan_invalid = "Nilai status beasiswa tidak dikenal"

    jika c.data_origin != "SYNTHETIC": alasan_invalid = "Data bukan SYNTHETIC"

    jika alasan_invalid != "":
        return INVALID, alasan_invalid
    selain itu jika alasan_incomplete != "":
        return DATA_INCOMPLETE, alasan_incomplete
    selain itu:
        return VALID, ""
```

**Prioritas:** semua pelanggaran INVALID dicek lebih dulu; INVALID mengalahkan DATA_INCOMPLETE.

### 6.4 Hitung Skor

```text
function calculateScores(dataset):
    untuk setiap node: node.data.status, node.data.alasan_status = classify(node.data)

    hitung frekuensi wilayah dari semua node dengan wilayah tidak kosong
    kelompokkan tingkat frekuensi dan tetapkan skor wilayah 100/50/0

    untuk setiap node:
        jika node.data.status != VALID: lanjut
        hitung skor_pendapatan, skor_tanggungan, skor_rumah, skor_aset, skor_bantuan
        hitung E = 0.40*skor_pendapatan + 0.15*skor_tanggungan
                    + 0.20*skor_rumah + 0.15*skor_aset + 0.10*skor_bantuan
        hitung skor_ipk, skor_prestasi, skor_kontribusi
        hitung P = 0.40*skor_ipk + 0.40*skor_prestasi + 0.20*skor_kontribusi
        hitung skor_wilayah, skor_generasi, skor_belum_pernah
        hitung R = 0.40*skor_wilayah + 0.30*skor_generasi + 0.30*skor_belum_pernah
        hitung skor_akhir = 0.50*E + 0.30*P + 0.20*R
        simpan semua skor tanpa pembulatan
```

### 6.5 Selection Sort dan Ranking

```text
function showRanking(dataset):
    daftar = kumpulan seluruh Candidate VALID dari linked list
    n = ukuran daftar
    untuk i dari 0 sampai n-2:
        minIndex = i
        untuk j dari i+1 sampai n-1:
            jika lebihPrioritas(daftar[j], daftar[minIndex]):
                minIndex = j
        jika minIndex != i:
            tukar seluruh objek daftar[i] dan daftar[minIndex]
    tampilkan daftar dengan urutan, E, P, R, dan S (2 desimal)

function lebihPrioritas(a, b):   // true bila a harus di atas b
    jika |a.skor_akhir - b.skor_akhir| > EPSILON:
        return a.skor_akhir > b.skor_akhir
    jika |a.skor_E - b.skor_E| > EPSILON:
        return a.skor_E > b.skor_E
    return a.id < b.id

EPSILON = 1e-9
```

### 6.6 Linear Search

```text
function linearSearchById(dataset, targetId):
    curr = dataset.candidates.head
    hasil = kosong
    selama curr != nullptr:
        jika curr.data.id == targetId: tambahkan curr.data ke hasil
        curr = curr.next
    return hasil

function linearSearchByWilayah(dataset, targetWilayah):
    curr = dataset.candidates.head
    hasil = kosong
    selama curr != nullptr:
        jika curr.data.wilayah == targetWilayah: tambahkan curr.data ke hasil
        curr = curr.next
    return hasil
```

### 6.7 Linked List Manual

```text
procedure insertNode(list, candidate, posisi):
    Node* baru = alokasi Node(candidate, nullptr)
    jika list.head == nullptr:
        list.head = baru
    selain itu jika posisi == AWAL:
        baru.next = list.head
        list.head = baru
    selain itu:
        prev = nullptr
        curr = list.head
        selama curr != nullptr dan belum mencapai posisi:
            prev = curr
            curr = curr.next
        baru.next = curr
        jika prev == nullptr: list.head = baru
        selain itu: prev.next = baru
    list.count = list.count + 1

procedure deleteNodeById(list, id):
    prev = nullptr
    curr = list.head
    selama curr != nullptr dan curr.data.id != id:
        prev = curr
        curr = curr.next
    jika curr == nullptr: return TIDAK_DITEMUKAN
    jika prev == nullptr: list.head = curr.next
    selain itu: prev.next = curr.next
    hapus curr
    list.count = list.count - 1
    return BERHASIL

procedure clearList(list):
    curr = list.head
    selama curr != nullptr:
        berikutnya = curr.next
        hapus curr
        curr = berikutnya
    list.head = nullptr
    list.count = 0
```

Traversal, update, dan pencarian node memakai pola `curr = head; while curr != nullptr; curr = curr->next`.

### 6.8 Stack LIFO Manual

```text
procedure push(stack, entry):
    Node* baru = alokasi StackNode(entry, stack.top)
    stack.top = baru
    stack.count = stack.count + 1

function pop(stack):
    jika stack.top == nullptr: return KOSONG
    Node* lama = stack.top
    entry = lama.data
    stack.top = lama.top_next
    hapus lama
    stack.count = stack.count - 1
    return entry

function peek(stack):
    jika stack.top == nullptr: return KOSONG
    return stack.top.data

function isEmpty(stack):
    return stack.top == nullptr
```

### 6.9 Simpan CSV

```text
function saveCsv(dataset, path):
    buka file(path) untuk menulis
    jika gagal: laporkan error; return gagal
    tulis header CSV
    curr = dataset.candidates.head
    selama curr != nullptr:
        tulis satu baris CSV dengan escaping untuk koma, kutip, dan newline
        curr = curr.next
    jika gagal menulis: laporkan error; return gagal
    tutup file
    push riwayat "SAVE <path>"
    return berhasil
```

---

## 7. Validasi dan Error Handling

| Kondisi | Perlakuan |
|---|---|
| Input menu nonangka | Tampilkan pesan, ulangi menu; tidak crash |
| Pilihan menu di luar rentang | Tampilkan pesan, ulangi menu |
| String kosong pada field wajib | `DATA_INCOMPLETE` atau minta ulang; tidak menjadi 0 |
| EOF saat menu | Keluar dengan bersih |
| EOF saat input field | Batalkan operasi, kembali ke menu |
| List kosong saat tampil/ranking/cari | Tampilkan pesan informatif, kembali ke menu |
| ID duplikat saat tambah/ubah/load | Tolak; laporkan ID dan konteks |
| ID tidak ditemukan saat ubah/hapus/cari | Laporkan tidak ditemukan |
| Field CSV kurang/berlebih | Abort load, laporkan nomor baris |
| Angka gagal diparse | Abort load (CSV) atau minta ulang (input); laporkan |
| Nilai di luar rentang (`IPK`, `pendapatan`, `tanggungan`) | `INVALID` |
| Kategori tidak dikenal | `INVALID`; tidak diberi angka default |
| `TIDAK_DIKETAHUI` pada field yang diizinkan | `DATA_INCOMPLETE`; bukan 0 |
| `max == min` pada indikator ternormalisasi | Skor `50` untuk semua record indikator itu |
| File tidak ditemukan/kosong/rusak | Laporkan; data aktif tidak berubah |
| Gagal menulis file | Laporkan; data aktif tidak berubah |
| Load CSV | Transactional: parse ke list sementara, ganti data aktif hanya bila validasi struktural lolos |
| Alokasi memori gagal | Laporkan error, bersihkan sumber daya, kembali ke menu |
| Delete/clear | Perbarui `head`/`prev->next`, `delete` node, hindari double free dan dangling pointer |

---

## 8. Aturan Ranking dan Tie-Break

1. Hanya record `VALID` yang dihitung dan masuk ranking.
2. Ranking diurutkan **menurun** berdasarkan `skor_akhir`.
3. Jika `skor_akhir` sama (selisih `<= 1e-9`), urutkan **menurun** berdasarkan `skor_E` (M1).
4. Jika masih sama, urutkan **menaik** berdasarkan `id`.
5. Perbandingan memakai toleransi `EPSILON = 1e-9` agar tie floating point konsisten.
6. Selection Sort menukar **seluruh record**, bukan hanya pointer atau satu field.
7. Tampilkan `E`, `P`, `R`, dan `S` dengan 2 desimal; perhitungan internal tidak dibulatkan.
8. Record `DATA_INCOMPLETE`/`INVALID` tidak masuk ranking dan alasannya ditampilkan pada daftar terpisah.
9. Urutan hasil deterministik: input sama → ranking sama.

---

## 9. Flowchart Mermaid

### 9.1 Alur Utama

```mermaid
flowchart TD
    A(["Mulai"]) --> B["Inisialisasi linked list kosong<br/>dan stack riwayat"]
    B --> C["Tampilkan menu utama"]
    C --> D{"Pilihan menu valid?"}
    D -->|Tidak| E["Tampilkan pesan error<br/>dan ulangi menu"]
    E --> C
    D -->|Ya| F{"Pilihan"}
    F -->|1 Tampil| G["Traverse linked list<br/>tampilkan semua record"]
    F -->|2 Tambah| H["Input record baru"]
    F -->|3 Ubah| I["Input ID dan field yang diubah"]
    F -->|4 Hapus| J["Input ID yang dihapus"]
    F -->|5 Hitung skor| K["Klasifikasi status<br/>hitung E, P, R, dan S"]
    F -->|6 Ranking| L["Selection Sort manual<br/>tampilkan ranking VALID"]
    F -->|7 Cari| M["Linear Search manual<br/>berdasarkan ID atau wilayah"]
    F -->|8 Riwayat| N["Push/Pop/Peek stack LIFO<br/>riwayat atau undo"]
    F -->|9 Simpan| O["Save CSV"]
    F -->|10 Muat| P["Load CSV transactional"]
    F -->|11 Keluar| Q(["Selesai"])
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> C
    M --> C
    N --> C
    O --> C
    P --> C
```

### 9.2 Input dan Validasi

```mermaid
flowchart TD
    A(["Baca baris input atau CSV"]) --> B{"Kosong atau EOF?"}
    B -->|Ya, menu| C(["Keluar atau batal"])
    B -->|Ya, field| D["Tandai DATA_INCOMPLETE<br/>atau batalkan operasi"]
    B -->|Tidak| E{"Jumlah field lengkap?"}
    E -->|Tidak| F["INVALID: field kurang"]
    E -->|Ya| G{"Format numerik valid?"}
    G -->|Tidak| H["INVALID: format angka"]
    G -->|Ya| I{"ID positif dan unik?"}
    I -->|Tidak| J["INVALID: ID tidak sah atau duplikat"]
    I -->|Ya| K{"Rentang nilai valid?"}
    K -->|Tidak| L["INVALID: di luar rentang"]
    K -->|Ya| M{"Kategori dikenal?"}
    M -->|Tidak| N["INVALID: kategori tidak dikenal"]
    M -->|Ya| O{"Ada field wajib kosong<br/>atau tidak diketahui?"}
    O -->|Ya| P["DATA_INCOMPLETE"]
    O -->|Tidak| Q["VALID"]
    F --> R["Catat status dan alasan"]
    H --> R
    J --> R
    L --> R
    N --> R
    P --> R
    Q --> R
    D --> R
    R --> S(["Selesai validasi"])
    C --> S
```

### 9.3 Hitung Skor

```mermaid
flowchart TD
    A(["Mulai hitung skor"]) --> B["Klasifikasikan semua record<br/>VALID, DATA_INCOMPLETE, INVALID"]
    B --> C{"Ada record VALID?"}
    C -->|Tidak| D["Tampilkan pesan tidak ada record valid"]
    D --> Z(["Selesai"])
    C -->|Ya| E["Hitung frekuensi wilayah<br/>dari dataset aktif"]
    E --> F["Urutkan tingkat frekuensi<br/>dan tetapkan kuantil 100/50/0"]
    F --> G["Ambil record VALID berikutnya"]
    G --> H["Hitung 5 skor indikator E"]
    H --> I["E = 0.40*pendapatan + 0.15*tanggungan<br/>+ 0.20*rumah + 0.15*aset + 0.10*bantuan"]
    I --> J["Hitung 3 skor indikator P"]
    J --> K["P = 0.40*IPK + 0.40*prestasi + 0.20*kontribusi"]
    K --> L["Hitung 3 skor indikator R"]
    L --> M["R = 0.40*wilayah + 0.30*generasi<br/>+ 0.30*belum_pernah"]
    M --> N["S = 0.50*E + 0.30*P + 0.20*R"]
    N --> O["Simpan skor presisi internal<br/>tanpa pembulatan"]
    O --> P{"Masih ada record VALID?"}
    P -->|Ya| G
    P -->|Tidak| Z
```

### 9.4 Sorting dan Ranking

```mermaid
flowchart TD
    A(["Mulai ranking"]) --> B["Ambil hanya record VALID<br/>yang sudah dihitung"]
    B --> C{"Jumlah record <= 1?"}
    C -->|Ya| D["Ranking siap ditampilkan"]
    C -->|Tidak| E["Salin record VALID ke array<br/>untuk Selection Sort"]
    E --> F["i = 0"]
    F --> G{"i < n - 1?"}
    G -->|Tidak| D
    G -->|Ya| H["Cari indeks minimum dari i sampai n-1<br/>bandingkan skor akhir, lalu E, lalu ID"]
    H --> I["Tukar seluruh record<br/>posisi i dan indeks minimum"]
    I --> J["i = i + 1"]
    J --> G
    D --> K["Tampilkan urutan, E, P, R, dan S<br/>dengan 2 desimal"]
    K --> L(["Selesai"])
```

### 9.5 Searching

```mermaid
flowchart TD
    A(["Mulai pencarian"]) --> B{"Pilih kriteria"}
    B -->|ID| C["Input ID target"]
    B -->|Wilayah| D["Input wilayah target"]
    C --> E["curr = head"]
    D --> E
    E --> F{"curr != nullptr?"}
    F -->|Tidak| G["Tampilkan pesan tidak ditemukan"]
    G --> L(["Selesai"])
    F -->|Ya| H{"Data curr cocok?"}
    H -->|Ya| I["Tampilkan record curr"]
    H -->|Tidak| J["curr = curr->next"]
    I --> J
    J --> F
```

### 9.6 Penyimpanan dan Pemuatan

```mermaid
flowchart TD
    A(["Mulai operasi file"]) --> B{"Pilih operasi"}
    B -->|Simpan| C["Buka file tujuan"]
    C --> D{"File dapat ditulis?"}
    D -->|Tidak| E["Tampilkan error tulis<br/>data aktif tidak berubah"]
    D -->|Ya| F["Tulis header CSV"]
    F --> G["curr = head"]
    G --> H{"curr != nullptr?"}
    H -->|Tidak| I["Tutup file<br/>catat riwayat"]
    H -->|Ya| J["Tulis satu baris CSV<br/>dengan escaping"]
    J --> K["curr = curr->next"]
    K --> H
    B -->|Muat| L["Buka file sumber"]
    L --> M{"File ada, tidak kosong,<br/>dan dapat dibaca?"}
    M -->|Tidak| N["Tampilkan error baca<br/>data aktif tidak berubah"]
    M -->|Ya| O["Validasi header"]
    O --> P["Parse semua baris ke<br/>linked list sementara"]
    P --> Q{"Semua baris lolos<br/>validasi struktural?"}
    Q -->|Tidak| R["Batalkan load<br/>laporkan nomor baris"]
    Q -->|Ya| S["Ganti data aktif<br/>dengan list sementara"]
    S --> T["Hitung ulang frekuensi wilayah<br/>saat skor berikutnya"]
    T --> U["Catat riwayat"]
    E --> V(["Selesai"])
    I --> V
    N --> V
    R --> V
    U --> V
```

---

## 10. Analisis Kompleksitas

| Operasi | Kompleksitas | Alasan |
|---|---|---|
| Selection Sort ranking | `O(n²)` untuk semua kasus | Dua loop bersarang; selalu `n(n-1)/2` perbandingan; swap `O(n)` |
| Linear Search ID/wilayah | `O(n)` worst/average, `O(1)` best | Menelusuri node satu per satu; best bila target di head |
| Traversal linked list | `O(n)` | Mengunjungi setiap node sekali |
| Insert di head | `O(1)` | Hanya mengubah `head` dan `next` |
| Insert di tengah/akhir | `O(n)` | Perlu traversal sampai posisi |
| Delete/cari/update by ID | `O(n)` | Perlu traversal; delete head `O(1)` |
| Count node | `O(1)` dengan `count` terpelihara; `O(n)` bila traversal | Desain memelihara `count` |
| Stack push/pop/peek | `O(1)` | Operasi hanya pada `top` |
| Hitung skor indikator per record | `O(1)` per indikator | Rubrik/peta kategori langsung |
| Hitung semua skor | `O(n)` setelah frekuensi wilayah | Satu lintasan per record VALID |
| Frekuensi wilayah | `O(n log k)` dengan `std::map` atau `O(n·k)` manual; `k` = wilayah unik | Menghitung dan mencari frekuensi |
| Urutkan tingkat frekuensi wilayah | `O(k²)` dengan Selection Sort manual | Tidak memakai `std::sort`; `k` kecil |
| Save CSV | `O(n)` | Satu traversal dan satu penulisan per record |
| Load CSV transactional | `O(n)` untuk parse/validasi + biaya struktur sementara | Satu lintasan; deteksi duplikat ID dengan struktur bantu |
| Loop menu | `O(1)` per iterasi; total `O(a)` untuk `a` aksi | Dispatch menu langsung |
| Call Stack runtime | Kedalaman fungsi `mainMenu -> showRanking -> buildRanking -> calculateScores` | Rantai pemanggilan nyata, bukan struktur stack buatan |

**Catatan:** `n` adalah jumlah record aktif (baseline 30); `k` jumlah wilayah unik (≤30). Untuk baseline, semua kompleksitas di atas kecil dan dapat didemonstrasikan.

---

## 11. Pemetaan ke Enam Materi RPS

| Materi | Rancangan di dokumen ini | Target implementasi |
|---|---|---|
| Sorting manual | Bagian 6.5 dan 9.4; Selection Sort menukar seluruh record | `selectionSortByFinalScore()` |
| Searching manual | Bagian 6.6 dan 9.5; Linear Search ID/wilayah | `linearSearchById()`, `linearSearchByWilayah()` |
| Pointer | Bagian 4.2; `head`, `next`, `nullptr`, update `prev->next` | Operasi linked list |
| Linked List manual | Bagian 4.2 dan 6.7; insert/traverse/update/delete/clear | `insertNode()`, `deleteNodeById()`, `traverseList()`, `clearList()` |
| Stack LIFO manual | Bagian 4.3 dan 6.8; `top`, push/pop/peek/isEmpty | `pushHistory()`, `popHistory()`, `peekHistory()` |
| Call Stack | Bagian 10; rantai `mainMenu -> showRanking -> buildRanking -> calculateScores` | Fungsi bertingkat nyata |

---

## 12. Acceptance Criteria Tahap 02

- [x] `docs/design.md` memuat IPO keseluruhan dan IPO per blok E/P/R.
- [x] Pseudocode tersedia untuk alur utama, validasi, skor, ranking, searching, linked list, stack, save/load.
- [x] Struktur `Candidate`, `Node`, linked list, stack, dan dataset ditetapkan; pointer dijelaskan.
- [x] Menu aplikasi, validasi, error handling, dan aturan ranking ditetapkan.
- [x] Flowchart Mermaid tersedia untuk alur utama, input/validasi, hitung skor, sorting/ranking, searching, dan penyimpanan.
- [x] Kompleksitas dianalisis: Selection Sort `O(n²)`, Linear Search `O(n)`, traversal `O(n)`, stack `O(1)`.
- [x] Tidak ada source code aplikasi yang ditulis pada tahap ini.
- [ ] Persetujuan dosen atas asumsi terbuka (metode pendapatan, label modul, tie wilayah, toleransi floating point) — **menunggu keputusan**.

---

*Dokumen ini adalah hasil Tahap 02. Implementasi dan klaim `PASS` baru dicatat pada tahap berikutnya setelah benar-benar dijalankan.*
