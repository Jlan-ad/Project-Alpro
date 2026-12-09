# Sistem Analisis Screentime
+ **Nama**  : Muhammad Jilan Adly Mufid
+ **Kelas** : 1A MKB
+ **Mata Kuliah** : Algoritma dan Pemrograman
+ **Program Studi** : Mekatronika & Kecerdasan Buatan

---

## Ringkasan masalah, calon pengguna, solusi, dan batasan

+ **Masalah :** Penggunaan gadget secara berlebihan sering kali tidak disadari dan dapat mengganggu fokus maupun aktivitas sehari-hari. Fitur pemantauan *screentime* bawaan pada ponsel atau gadget umumnya hanya menyimpan riwayat terbatas (sekitar 7 hari terakhir) dan terpisah antar perangkat, sehingga pengguna sulit melihat pola penggunaan secara menyeluruh dalam jangka panjang.
+ **Calon Pengguna :** Individu (seperti pelajar atau mahasiswa) yang ingin memantau, mencatat, dan mengubah kebiasaan penggunaan gadget yang berlebihan secara bertahap.
+ **Solusi :** Saya membuat program **Sistem Analisis Screentime** dalam bahasa C untuk mencatat lama penggunaan berbagai gadget setiap hari. Program ini menyimpan data secara permanen ke dalam file `data.txt`, mengelompokkan data otomatis per minggu (rentang 7 hari), menyediakan fitur pencarian tanggal serta pengurutan data, dan menampilkan analisis mingguan (rata-rata harian, hari tertinggi/terendah, gadget paling dominan, serta kesimpulan tingkat penggunaan).
+ **Batasan :** Program ini hanya dapat digunakan oleh satu pengguna per sistem (berjalan di terminal tanpa internet), data yang sudah diinput tidak dapat diedit maupun dihapus, daftar dan jumlah gadget tidak dapat diubah setelah inisialisasi awal, kapasitas maksimal 20 minggu (7 hari per minggu, maksimal 10 gadget), serta validasi tahun dibatasi pada rentang 2026–2099.

---

## Daftar fitur dan pemetaan konsep

Seluruh implementasi program berada di file utama (`Project.c`):

| Konsep / Fitur | Implementasi | Menu di Program | Lokasi di Kode |
| :--- | :--- | :--- | :--- |
| **Struct & Array** | `struct Tanggal`, `struct Data` (menyimpan nama, daftar gadget, tanggal, durasi harian/mingguan), dan `struct Ref` sebagai array bantu sorting dengan kapasitas `minggu[20]` | — *(Struktur Dasar)* | `struct Tanggal`, `struct Data`, `struct Ref`, & `main()` |
| **File Handling (Simpan & Muat)** | Membaca data lama dari `data.txt` saat program dimulai dan menyimpan seluruh data kembali ke `data.txt` | — *(Otomatis saat mulai, minggu penuh, & keluar)* | `muat()` & `simpan()` |
| **Input & Validasi Tanggal/Waktu** | Input tanggal otomatis (hari ini via `<time.h>`) atau manual (`dd mm yy`), validasi kalender (2026–2099), anti-duplikat tanggal, pengelompokan otomatis rentang 7 hari, serta validasi durasi (jam 0–24, menit 0–59) | **Menu 1:** `Input` (Submenu 1 & 2) | `tanggalHariIni()`, `inputTanggalManual()`, `tanggalValid()`, `nomorHari()`, `cek()`, `tambahTanggal()`, & `inputWaktuPenggunaan()` |
| **Pengolahan & Analisis Data** | Menghitung total harian dan mingguan, rata-rata per hari, hari tertinggi & terendah, gadget terbanyak beserta persentase, serta kesimpulan tingkat penggunaan (`TINGGI`, `SEDANG`, `RENDAH`) | **Menu 1** *(saat genap 7 hari)* & **Menu 2** | `analisisMinggu()` & `cetakSatuMinggu()` |
| **Tampilkan Data** | Menampilkan seluruh rincian penggunaan gadget per hari dan per minggu sesuai urutan input maupun hasil pengurutan | **Menu 2:** `Tampilkan` (Submenu 1–7) | `menuTampil()`, `tampil()`, `cetakHariDetail()`, & `cetakMingguDetail()` |
| **Sorting (*Bubble Sort*)** | Mengurutkan data melalui array bantu `struct Ref` berdasarkan tanggal (terlama/terbaru), *screentime* harian (terkecil/terbesar), dan *screentime* mingguan (terkecil/terbesar) tanpa mengubah data asli | **Menu 2:** `Tampilkan` (Submenu 2–7) | `urut()`, `kumpulHari()`, `kumpulMinggu()`, & fungsi `sort*()` |
| **Searching (*Linear Search*)** | Mencari data penggunaan gadget berdasarkan tanggal (`dd mm yy`) dengan membandingkan `nomorHari()` di seluruh minggu dan menampilkan rinciannya | **Menu 3:** `Cari tanggal` | `cariTanggal()` |
| **Validasi Input Buffer** | Membersihkan sisa karakter tidak valid dan *newline* (`\n`) di `stdin` agar input huruf/salah format tidak menyebabkan *infinite loop* | **Semua Menu (0–3)** | `bersih()` |

---

## Lingkungan Pengujian, Proses Kompilasi, dan Panduan Penggunaan

### 1. Spesifikasi Lingkungan & Kompilasi
Program **Sistem Analisis Screentime** dikompilasi dan diuji pada lingkungan pengembangan berikut:
+ **Perangkat & Editor:** Sistem Operasi Windows menggunakan editor **Visual Studio Code** (terminal) dengan compiler **MinGW GCC** (`gcc`).
+ **Lokasi File & Struktur Proyek:** Kode sumber utama disimpan pada file `Project.c` bersama file penyimpanan `data.txt`, berdampingan dengan dokumen pendukung proyek.
+ **Perintah Kompilasi:** Buka terminal di direktori proyek, lalu jalankan perintah kompilasi berikut: `gcc Project.c -o Project`
+ **Cara Menjalankan Aplikasi:** Setelah proses kompilasi menghasilkan file `Project.exe`, jalankan program di terminal menggunakan perintah `.\Project` (Windows) atau `./Project` (Linux/macOS).

### 2. Alur Penggunaan Program
Saat pertama kali dijalankan, program mengecek apakah file `data.txt` sudah tersedia. Jika ada, data lama langsung dimuat dan menyapa pengguna. Jika belum ada, pengguna diminta mengisi nama, jumlah gadget (1–10), dan nama tiap gadget. Setelah itu, menu utama ditampilkan:
1. **Input Data (`Pilih: 1`):** Memilih metode input tanggal, yaitu **tanggal hari ini** (otomatis dari sistem) atau **tanggal manual** (`dd mm yy`), lalu mengisi lama penggunaan (jam dan menit) untuk setiap gadget. Jika data dalam satu minggu sudah genap 7 hari, program otomatis menampilkan analisis mingguan dan menyimpan data.
2. **Tampilkan Data (`Pilih: 2`):** Memilih mode tampilan data dari 7 opsi yang tersedia:
   - `1.` Urutan input
   - `2.` Tanggal terlama ke terbaru
   - `3.` Tanggal terbaru ke terlama
   - `4.` *Screentime* harian terkecil ke terbesar
   - `5.` *Screentime* harian terbesar ke terkecil
   - `6.` *Screentime* mingguan terkecil ke terbesar
   - `7.` *Screentime* mingguan terbesar ke terkecil
3. **Cari Tanggal (`Pilih: 3`):** Memasukkan tanggal (`dd mm yy`) untuk melacak posisi minggu, hari, rincian penggunaan tiap gadget, dan total *screentime* pada tanggal tersebut menggunakan *Linear Search*.
4. **Keluar (`Pilih: 0`):** Menyimpan seluruh data ke `data.txt` dan mengakhiri program.

---

## Tautan Dokumen Repositori

+ [Usulan Masalah](docs/UsuslanMasalah.md)
+ [Rancangan Program](docs/rancangan.md)
+ [Laporan Projek](docs/laporan.md)
+ [Pengujian Program](/docs/pengujian.md)
+ [Alur/Catatan Proses Pengerjaan](docs/CatatanProses.md)
+ [Pernyataan Penggunaan AI](docs/penggunaanAI.md)

---

## Video Presentasi

+ Link Video : [YouTube Penjelasan](https://youtu.be/QKuIxFgKVsY?si=rlMCenkQFsbZxWzj)

---

## Keterbatasan program dan sumber pustaka/kode yang digunakan

+ **Keterbatasan :** Program ini masih memiliki beberapa keterbatasan dalam penggunaannya. Pertama, data *screentime* yang sudah terlanjur diinput pada suatu tanggal belum bisa diedit maupun dihapus. Kedua, jumlah dan nama gadget hanya diatur sekali di awal dan tidak bisa ditambah atau diubah setelahnya. Ketiga, program hanya diperuntukkan bagi satu pengguna per sistem dengan penyimpanan berupa file teks (`data.txt`), bukan *database*, serta kapasitas terbatas maksimal 20 minggu (maksimal 10 gadget) dengan rentang tahun 2026–2099.

+ **Sumber Pustaka :**
  - **`<stdio.h>`:** Digunakan untuk fungsi input/output terminal (`printf`, `scanf`) serta operasi penyimpanan dan pembacaan file (`fopen`, `fprintf`, `fscanf`, `fclose`).
  - **`<time.h>`:** Digunakan untuk mengambil tanggal sistem hari ini (`time`, `localtime`), memvalidasi keabsahan kalender, dan mengonversi tanggal menjadi nomor hari (`struct tm`, `mktime`).
