# Laporan Penggunaan AI
 
Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah penjelasan sintaks `fprintf` dan `fscanf` untuk menyimpan dan memuat data, perbaikan galat kompilasi pada kode saya, perancangan penyimpanan data lebih dari satu minggu, penjelasan dan contoh fungsi pengurutan serta pencarian tanggal, dan pembuatan draf diagram alur (*flowchart*); bagian yang terpengaruh adalah fungsi `simpan()`, `muat()`, `tambahTanggal()`, `menuTampil()`, fungsi pengurutan, dan `cariTanggal()` pada `Project.c`.
 
**Kontribusi saya adalah** merumuskan kebutuhan program analisis *screen time* (mencatat durasi pemakaian tiap gadget dengan batas rentang 7 hari per minggu), menulis kerangka awal kode (`nomorHari()` dan `cek()`), serta menguji program secara mandiri; dan cara saya memeriksa hasilnya adalah dengan mengompilasi program menggunakan GCC dan menjalankannya di terminal sambil mencoba berbagai skenario input, serta memperbaiki error pada code dan memberikan saran.
 
## Sumber Belajar Lain yang Digunakan
* Website W3Schools saya gunakan pada saat mencari informasi terkain library <time.h>
 
## 3 Interaksi Paling Berpengaruh dengan AI
*1.* Membuat dan merancang function `simpan()` dan `muat()`
* **Pertanyaan / Perintah (*Prompt*):**
 "coba buatin syntax fprintf dan fscanf"
* **Ringkasan singkat**
AI menjelaskan bentuk dasar `fprintf` dan `fscanf`, lalu menyarankan variabel penghitung (`jumlah`) yang dihitung saat membaca file. Pada tahap berikutnya AI membuat fungsi `simpan()` dan `muat()` yang membaca data ke variabel sementara terlebih dahulu agar data di memori tetap aman jika isi file rusak.
* **Bagian yang Diterima / Diubah / Ditolak:**
 Bantuan yang saya peroleh adalah pemahaman sintaks `fprintf` dan `fscanf` serta ide variabel penghitung; bagian yang terpengaruh adalah fungsi `simpan()` dan `muat()` pada `Project.c`; kontribusi saya adalah menyesuaikan format `data.txt` dengan struktur data saya (nama, banyak gadget, nama gadget, serta data tiap hari), dan menolak penggunaan alokasi memori dinamis (`malloc` dan `realloc`) karena belum sesuai tingkat pembelajaran saya.
* **Cara Memeriksa Hasilnya:**
  Mengisi beberapa data, menutup program, lalu menjalankan ulang untuk memastikan data termuat kembali dan isi `data.txt` sesuai dengan yang diinput.

*2.* Perbaikan Kode yang Mengalami *Error*
* **Pertanyaan / Perintah (*Prompt*):**
  "benerin coba" (disertai kode program saya yang sedang galat dan tidak bisa dikompilasi).
* **Ringkasan Keluaran:**
  AI memeriksa kode saya dan menunjukkan sumber galat beserta penjelasannya, yaitu tanda titik koma yang nyasar di akhir kondisi `jam <= 24;` sehingga baris `&& menit ...` berdiri sendiri, fungsi `bersih()` dipakai sebelum dideklarasikan, `namaGadged` bertipe `int` padahal berisi teks, ukuran `scanf` (`%29`) tidak cocok dengan ukuran array `char` (50), dan `banyakGadged` hanya satu variabel padahal dipakai per hari. AI lalu memberikan versi kode yang sudah diperbaiki dan daftar perubahan yang dilakukan.
* **Bagian yang Diterima / Diubah / Ditolak:**
  Bantuan yang saya peroleh adalah penjelasan penyebab setiap galat dan cara memperbaikinya; bagian yang terpengaruh adalah fungsi `inputWaktuPenggunaan()`, `inputNamaGadged()`, deklarasi `struct Data`, dan fungsi `bersih()` pada `Project.c`; kontribusi saya adalah menerima perbaikan galat tersebut, tetapi menolak hasil tambahan dari AI yang tidak saya minta, yaitu penggunaan `#define` untuk konstanta, sehingga saya meminta AI memperbaiki ulang dengan angka langsung .
* **Cara Memeriksa Hasilnya:**
  Mengompilasi ulang kode dengan GCC (`gcc Project.c -o Project`) sampai tidak ada pesan galat, lalu menjalankan program dan mencoba input yang valid maupun tidak valid untuk memastikan alurnya sesuai dengan yang saya rancang.

*3.* Pemahaman Penggunaan Pustaka `time.h` untuk Menampilkan Tanggal dan Waktu
* **Pertanyaan / Perintah (*Prompt*):**
  "Bagaimana cara penggunaan library time.h ketika gw pengen menginput tanggal secara manual, namun ketika inputnya ngawur maka akan terdapat notif masukan tanggal yang valid"
* **Ringkasan Keluaran:**
  AI menjelaskan bahwa `time.h` menyediakan fungsi `time()` untuk mengambil waktu saat ini dalam bentuk `time_t`, fungsi `localtime()` untuk mengubahnya menjadi `struct tm` (berisi hari, bulan, tahun, jam, menit, dan detik), serta contoh penulisan format tampilan menggunakan `printf()` atau `strftime()`. AI juga mengingatkan bahwa nilai `tm_mon` dimulai dari 0 dan `tm_year` dihitung sejak tahun 1900.
* **Bagian yang Diterima / Diubah / Ditolak:**
  Bantuan yang saya peroleh adalah pemahaman mengenai fungsi-fungsi dasar pada `time.h` dan struktur `struct tm`; bagian yang terpengaruh adalah penambahan `#include <time.h>` di bagian atas dan blok kode penampil waktu pada `src/main.c` [sesuaikan: nama fungsi/menu yang terpengaruh]; kontribusi saya adalah menyesuaikan format tampilan tanggal agar sesuai dengan antarmuka program **Sistem Analisis Screentime**, menambahkan koreksi `tm_mon + 1` dan `tm_year + 1900`, serta menolak saran penggunaan `strftime()` yang lebih kompleks agar kode tetap sederhana dan sesuai materi yang saya pelajari.
* **Cara Memeriksa Hasilnya:**
  Mengompilasi program dengan GCC, menjalankannya di terminal, lalu mencocokkan tanggal dan jam yang tampil dengan waktu pada perangkat saya untuk memastikan bulan dan tahun sudah benar.
