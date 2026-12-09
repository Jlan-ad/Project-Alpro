# Laporan Tugas Akhir :Sistem Analisis ScreenTime

+ **Nama** :Muhammad Jilan Adly Mufid
+ **Kelas** :1A MKB
+ **Mata Kuliah** :Algortima dan Pemrograman
---

## 1. Latar Belakang & Bukti *Empathize*

Berdasarkan hasil observasi dan Wawancara singkat dengan beberapa Mahasiswa lainnya dilingkungan sekitar tempat saya tinggal, penggunaan gadget merupakan suatu hal yang tidak dapat dihindari saat ini. Namun banyak orang yang menggunakan gadget secara berlebihan hingga dapat mengganggu kehidupan sehari hari. Dikarenakan hal tersebut saya membuat sebuah sistem yang dapat mencatat dan menganalisis kebiasaan penggunaan gadget, sehingga penggunanya dapat membantu pengguna mengubah kebiasaannya dalam menggunakan gadgednya.

### Kondisi ketiadaan sistem analisis screentime
+ Lama tampilan screentime di gadget biasa hanya dapat menampung sekitar 7 hari yang lalu hingga ketika pengguna menggunakan gadget tersebut saat ini
+ lama penggunaan gadget terkadang membuat lupa waktu
+  Sulit Mengetahui Pola Penggunaan: Pengguna tidak tahu pada hari apa penggunaannya paling tinggi dan gadget mana yang paling banyak menyita waktunya, sehingga sulit menentukan apa yang perlu dikurangi.

### Adapun bukti Empathize dari seseorang yang mengalaminya :
narasymber yang saya wawancarai sadar penggunaannya berlebihan dan ingin mengubahnya, tetapi tidak bisa langsung membatasi karena gadget juga dipakai untuk kuliah, bekerja, dan berkomunikasi. Pembatasan langsung (misalnya mematikan ponsel atau memasang batas waktu) sering gagal karena mengganggu kebutuhan lain. Pengguna butuh cara yang lebih bertahap: mencatat dulu berapa lama sebenarnya ia memakai tiap gadget, lalu melihat polanya sebelum memutuskan apa yang dikurangi.

## 2. Solusi & batsan dalam Program
### A. Solusi
solusi dari masalah yang telah disebutkan tadi yaitu dengam mencatat screentime secara bertahap dari hari ke hari. untuk membantu pencatatan saya menciptakan Sistem Analisis Screentime. Yaitu sistem yang dibuat untuk mencatat screentime untuk digunakan sehari hari dan juga menganalisis tingkat penggunaan gadget.

### B. Fitur Utama Program
+ Melihat lama penggunaan gadget yang telah digunakan
+ Menganalisis tingkat penggunaan gadget
+ Menyimpan data lama penggunaan gadget
+ Mencari lama penggunaan gadget pada tanggal yang dibutuhkan
+ Mencari kapan penggunaan lama gadget tertinggi

### C. Batasan Sistem
+ data yang sudah diinput tidak bisa di edit
+ Hanya dapat digunakan oleh seorang individu per sistem
+ tidak bisa menambahkan banyak gadget yang digunakan

## 3. Rancangan Data, Algoritma, dan Fungsi
### A.Rancangan Data
```c
struct Tanggal {
    int d, m, y;
};
 
struct Data {
    int total;
    int totalHarian[7];
    int jumlah;
    char nama[100];
    int d[7], m[7], y[7];
    int banyakGadged;
    int lamaPenggunaanGadged[7][10];
    char namaGadged[10][50];
};
 
struct Ref {
    int w;
    int i;
    long kunci;
};
```
 2. Struktur Data (`struct Data`)
 
+ `total (int)` : Total seluruh lama penggunaan gadget dalam satu minggu, dalam satuan menit.
+ `totalHarian (int[7])` : Total lama penggunaan semua gadget untuk tiap hari, dalam satuan menit.
+ `jumlah (int)` : Banyak hari yang sudah terisi pada minggu tersebut (maksimal 7).
+ `nama (char[100])` : Nama pengguna.
+ `d, m, y (int[7])` : Tanggal, bulan, dan tahun dari tiap hari yang terisi.
+ `banyakGadged (int)` : Banyak gadget yang dipakai (1 sampai 10), sama untuk semua hari.
+ `lamaPenggunaanGadged (int[7][10])` : Lama penggunaan tiap gadget pada tiap hari, dalam satuan menit (`[hari][gadget ke-]`).
+ `namaGadged (char[10][50])` : Nama tiap gadget (maksimal 49 karakter), disimpan sekali karena nama gadget tidak berubah antar hari.
 
Contoh isi satu minggu (gadget: HP, Laptop, Tablet), durasi dalam menit :
 
| Indeks Hari | Tanggal | HP | Laptop | Tablet | Total Harian |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 0 | 08-12-2026 | 150 | 60 | 0 | 210 |
| 1 | 09-12-2026 | 120 | 90 | 30 | 240 |
| 2 | 10-12-2026 | 180 | 45 | 15 | 240 |
 
+ `struct Tanggal` : Menampung satu tanggal (`d`, `m`, `y`) dari input pengguna atau tanggal hari ini.
+ `struct Ref` : Array bantu untuk pengurutan. `w` adalah indeks minggu, `i` adalah indeks hari, dan `kunci` adalah nilai pembanding (nomor hari atau total menit). Dengan array ini urutan data asli dan isi file tidak ikut berubah.
 
| Aturan Logikanya | Keterangan Status |
| :--- | :--- |
| Tanggal sama dengan tanggal yang sudah ada (di minggu mana pun) | Ditolak (sudah diisi) |
| Selisih tanggal dengan data minggu tersebut masih dalam rentang 7 hari dan minggu belum penuh | Masuk ke minggu tersebut |
| Tidak cocok dengan minggu mana pun dan jumlah minggu masih kurang dari 3 | Membuka minggu baru |
| Tidak cocok dengan minggu mana pun dan 3 minggu sudah terpakai | Ditolak (penyimpanan penuh) |
 ### B. Algoritma, & Pemilihan Algoritma Sorting / Searching
### Alur sorting :
1. Kumpulkan data ke array `Ref` (`kumpulHari()` atau `kumpulMinggu()`)
2. Urutkan array `Ref` dengan `urut()`
3. Cetak data sesuai urutan array `Ref`

### Alur searching :
1. Pengguna memasukkan tanggal (`dd mm yy`) dan tanggal divalidasi
2. Tanggal diubah menjadi nomor hari
3. Program memeriksa semua hari di semua minggu
4. Jika cocok, tampil minggu ke berapa, hari ke berapa, rincian tiap gadget, dan total hari itu
5. Jika tidak ada yang cocok, tampil pesan `tidak ditemukan`

### B.Algoritma, & Pemilihan Algoritma Sorting / Searching
### B. Algoritma, & Pemilihan Algoritma Sorting / Searching
+ Awal program: Memanggil muat(); jika belum ada data, memanggil inputBanyakGadged() dan inputDataGadged(), lalu simpan().
+ Menu 1 (Input): Memanggil tanggalHariIni() atau inputTanggalManual(), lalu tambahTanggal() (memanggil nomorHari() dan cek()), inputWaktuPenggunaan(), dan simpan().
+ Menu 2 (Tampilkan): Memanggil menuTampil() (memanggil tampil() atau fungsi sort, yang memanggil kumpulHari() atau kumpulMinggu(), urut(), dan cetakHariDetail() atau cetakMingguDetail()).
+ Menu 3 (Cari Tanggal): Memanggil cariTanggal() (memanggil inputTanggalManual() dan nomorHari()).
+ Menu 0 (Keluar): Memanggil simpan() lalu menghentikan program (main).

1. **Algoritma Sorting, Bubble Sort (di fungsi urut):** saya gunakan karena logikanya paling gampang dipahami dan kodenya pendek (program membandingkan nilai `kunci` dua elemen yang bersebelahan pada array bantu `struct Ref`, lalu menukarnya jika urutannya salah, diulang sampai semua elemen terurut). Parameter `naik` menentukan urutan dari kecil ke besar atau sebaliknya, jadi satu fungsi bisa dipakai untuk semua pilihan urutan. Karena yang diurutkan adalah array bantu, urutan data asli dan isi `data.txt` tidak berubah.
2. **Algoritma Searching, Linear Search (di fungsi cariTanggal):** dan ini juga saya gunakan karena untuk mencari tanggalnya tinggal mengecek satu per satu dari hari pertama di minggu pertama sampai ketemu, dengan membandingkan `nomorHari()` tiap tanggal. Data disimpan sesuai urutan input (tidak terurut), jadi *Binary Search* tidak bisa dipakai, dan jumlah datanya juga kecil.
