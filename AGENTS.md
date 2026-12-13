# AGENTS.md — Aturan Kerja OpenCode untuk Proyek K01

Dokumen ini mengikat semua pekerjaan AI/agent pada repository ini. Baca `00_README (3).md`, `PROJECT_SPEC.md`, dan prompt tahap yang sedang dikerjakan sebelum mengubah file apa pun.

## 1. Batas provider dan biaya (WAJIB)

- Gunakan **hanya Big Pickle melalui OpenCode**. Jangan memakai, mengonfigurasi, menawarkan, atau berpindah ke provider/model lain, termasuk fallback/auto-switch.
- Gunakan hanya selama akses **benar-benar gratis dan tersedia**; jangan menganggap kuota tak terbatas.
- **FULL STOP** bila Big Pickle mencapai limit/rate limit, tidak tersedia, meminta upgrade/pembayaran/API key berbayar, atau status gratis tidak pasti. Saat FULL STOP: jangan retry berulang, jangan ganti model, jangan buat akun/layanan, jangan aktifkan billing/kartu, jangan menimbulkan biaya.
- Kuota Codespaces/GitHub Pages hanya boleh digunakan dalam batas gratis. Jika habis atau berisiko biaya: hentikan sesi.
- Saat FULL STOP: simpan pekerjaan lokal, catat tahap terakhir dan alasan di `PROGRESS.md`, lalu laporkan bahwa pengguna harus memutuskan kapan melanjutkan.

## 2. Alur kerja per tahap

- Kerjakan **satu prompt per tahap**, berurutan dari 01 sampai 12. Jangan mengerjakan beberapa tahap sekaligus.
- Sebelum mengubah file, **baca** file terkait. Jangan menimpa pekerjaan yang sudah ada tanpa memeriksa.
- Akhiri setiap tahap dengan memperbarui `PROGRESS.md` berdasarkan bukti aktual.
- Jangan menulis source code fitur pada tahap 01. Mulai coding hanya pada tahap yang meminta.
- Laporkan: file yang dibuat/diubah, perintah yang dijalankan, hasil aktual, dan masalah yang belum selesai.

## 3. Standar teknis

- Bahasa implementasi utama **C++17** dengan compiler `g++` dan standard library.
- Jangan memakai Python sebagai implementasi, generator, atau validator utama.
- Build/uji dengan `g++ -std=c++17 -Wall -Wextra -pedantic`.
- **Dilarang** memakai `std::sort`, `std::find`, `std::list`, atau `std::stack` untuk menggantikan Sorting manual, Searching manual, Linked List manual, dan Stack LIFO manual.
- Gaya kode mengikuti file sekitar yang sudah ada; jangan menambah komentar yang tidak diminta.
- Simpan presisi internal; tampilkan skor 2 desimal. Jangan membulatkan skor indikator sebelum agregasi.

## 4. Data dan formula

- Dataset sintetis **tepat 30 record**, seluruhnya fiktif, `data_origin=SYNTHETIC`, seed default **42**.
- Reproducible: seed sama + algoritma sama → dataset sama.
- **Jangan mengubah bobot** indikator/modul. Total bobot per modul harus 100%.
- Formula akhir: `S = 0.50E + 0.30P + 0.20R`.
- Data kosong/tidak diketahui = `DATA_INCOMPLETE`, **bukan 0**. Nilai di luar rentang = `INVALID`.
- Hanya record `VALID` yang dihitung dan diranking. INVALID mengalahkan DATA_INCOMPLETE.
- Kategori tak dikenal tidak boleh diberi angka default diam-diam.
- Aturan tie dan normalisasi mengikuti `PROJECT_SPEC.md`; asumsi terbuka harus disetujui sebelum simulasi.

## 5. Kejujuran hasil

- Jangan mengklaim build/test berhasil jika belum benar-benar dijalankan. Catat `PASS`, `FAIL`, atau `NOT RUN` berdasarkan bukti.
- Simpan log ringkas ke file; jangan mencetak seluruh dataset/source ke percakapan.
- Jangan mengarang URL, status deployment, atau tautan repository.
- Jangan mengklaim validitas empiris, fairness, diagnosis, standar keselamatan, atau rekomendasi klinis/agronomi dari data simulasi.

## 6. Keamanan dan privasi

- Jangan pernah menaruh atau menyalin token, password, API key, secret, atau kredensial ke source, konfigurasi, README, commit, repository, atau output.
- Jangan membaca/menyalin secret ke output. Jika terdeteksi, hentikan dan minta pemilik menghapusnya.
- Dataset wajib sintetis; hapus data pribadi/identitas asli.
- Jangan mengubah visibility, permission, billing, atau pengaturan organisasi tanpa kewenangan.

## 7. Git dan publikasi

- **Jangan** `commit`, `push`, membuat PR, mengubah visibility, atau mengaktifkan Pages kecuali pengguna meminta secara eksplisit dan memberikan persetujuan publikasi.
- Sebelum commit/push: periksa `git status`, `git diff`, `git remote -v`, dan (bila tersedia) `gh auth status`. Audit tidak ada secret/data pribadi.
- Jangan force-push, jangan menghapus riwayat, jangan ubah remote tanpa izin.
- Jika autentikasi gagal, jangan meminta/menampilkan token; catat `AUTH_BLOCKED` dan berhenti.
- `WEB_DEMO_URL.txt` hanya diisi URL yang benar-benar aktif dan diuji tanpa login; selain itu tulis `NOT VERIFIED`/`DEPLOY_BLOCKED` beserta alasan.
- Jika publikasi tidak diizinkan, catat `PUBLISH_BLOCKED` di `PROGRESS.md`.

## 8. Efisiensi token

- Baca hanya dokumen/source yang relevan.
- Jangan mencetak seluruh dataset atau seluruh source code di percakapan.
- Gunakan file yang sudah ada; jangan membuat ulang semua file tanpa alasan.
- Ubah hanya file yang diperlukan untuk tahap yang sedang dikerjakan.

## 9. Perintah rujukan

```bash
# build (sesuaikan nama file saat source tersedia)
g++ -std=c++17 -Wall -Wextra -pedantic <source.cpp> -o <program>

# verifikasi jumlah record dataset (setelah tahap 03)
wc -l data/dataset_synthetic.csv   # 30 record + 1 header = 31 baris
```

Jangan menuliskan hasil perintah di dokumentasi sebagai `PASS` sebelum perintah itu benar-benar dijalankan.

## 10. FULL STOP — ringkasan pemicu

Hentikan pekerjaan dan laporkan bila: Big Pickle limit/tidak tersedia/meminta bayar; kuota gratis habis; autentikasi gagal; izin publikasi tidak ada; atau ada permintaan yang melanggar batas gratis/privasi. Jangan mencari jalan pintas berbayar.
