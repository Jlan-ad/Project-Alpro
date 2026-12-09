
## Judul : Sistem Analisis Screentime

## **A. Ringkasan Masalah**
penggunaan gadget merupakan hal yang tak bisa dihindari pada era globalisasi saat ini. Namun pada saat ini banyak orang yang menggunakan gadget secara berlebihan. Penggunaan gadget secara berlebihan juga dapat menimnulkan banya dampak buruk bagi penggunanya, seperti gangguan fokus, menurunnya ketajaman mata dan lainnya. Lalu pemantauan screentime memang sudah ada di tiap ponsel dan juga gadged lainnya, namun hal itu hanya dapat melacak penggunaan dengan jangka waktu yang terbatas, yaitu hanya sekitar seminggu yang lalu hingga pada saat gadget digunakan. sehingga kurang bagus untuk tracking kebiasaan penggunaan gadget.

## **B. Pengguna**
sistem Analisis screentime ini berfokus pada seorang individu yang ingin merubah kebiasaan penggunaan gadget secara berlebih dengan cara menginput screentime user setiap hari. user juga dapat mencari data yang sudah pernah diinput serta dapat menyortir penggunaan gadget terlama dan tercepat.

## **C.Bukti Konteks**
Saya mewawancarai salah satu teman saya yang berniat mengurangi penggunaan gadgetnya namun dia tidak bisa langsung melepas semuanya dikarenakan kebiasaan yang sudah terbentuk.

## **D. Solusi** ##

Solusi yang ditawarkan adalah sebuah program pencatatan dan analisis screentime yang datanya disimpan sendiri oleh pengguna, sehingga tidak bergantung pada batas riwayat bawaan ponsel. Program ini menyelesaikan masalah tersebut melalui beberapa cara:

1. **Pencatatan tanpa batas waktu.** Pengguna mencatat lama pemakaian tiap gadget setiap hari, lalu data disimpan ke dalam file sehingga tetap ada walaupun program ditutup dan dapat dilihat kembali kapan saja.
2. **Mendukung banyak gadget.** Pengguna dapat mencatat beberapa gadget sekaligus (misalnya ponsel, laptop, dan tablet), sehingga total screentime yang terhitung mencerminkan penggunaan yang sebenarnya.
3. **Rekap per minggu.** Data harian dikelompokkan otomatis ke dalam minggu, lengkap dengan total harian dan total mingguan.
4. **Analisis penggunaan.** Di akhir tiap minggu, program menampilkan rata-rata penggunaan harian, hari dengan penggunaan tertinggi dan terendah, gadget yang paling dominan beserta persentasenya, serta kesimpulan tingkat penggunaan (rendah, sedang, atau tinggi).
5. **Pencarian dan pengurutan data.** Pengguna dapat mencari tanggal tertentu dan mengurutkan data berdasarkan tanggal maupun besar screentime, sehingga pola penggunaan lebih mudah dibandingkan.
6. **Validasi input.** Tanggal dan lama penggunaan yang salah ditolak, dan tanggal yang sudah diisi tidak dapat dicatat dua kali, sehingga data tetap akurat.

Dengan solusi ini, pengguna dapat memantau kebiasaan penggunaan gadgetnya dalam jangka waktu yang lebih panjang, menyadari pola penggunaan yang berlebihan, dan menjadikannya dasar untuk mengurangi penggunaan gadget.

## **E. Batasan**
Pada program ini terdapat beberapa batasan :
1. Jumlah minggu                    | data yang dapat disimpan maksimal 3 minggu
2. Hari per minggu                  | satu minggu maksimal berisi 7 hari
3. Jumlah gadget                    | gadget yang dapat dicatat minimal 1 dan maksimal 10
4. Lama penggunaan                  | diinput dalam jam (0-24) dan menit (0-59), maksimal 24 jam per gadget per hari
5. Rentang tahun                    | tanggal yang dapat diinput hanya tahun 2026 sampai 2099
6. Tanggal                          | satu tanggal hanya dapat diisi satu kali
7. Panjang nama                     | nama pengguna maksimal 99 karakter dan nama gadget maksimal 49 karakter
8. Penyimpanan                      | data disimpan dalam file teks (data.txt), bukan database
9. Pengguna                         | program hanya untuk satu pengguna dan berjalan di terminal tanpa internet

## **F. Rancangan Data**
Pada Rancangan data saya akan menggunakan :
1. nama **char**                      | penggunaan untuk menyimpan nama pengguna (misal : Budi)
2. banyakGadged **int**               | penggunaan untuk menyimpan jumlah gadget yang dipakai (misal : 2)
3. namaGadged **char**                | penggunaan untuk menyimpan nama tiap gadget (misal : HP, Laptop)
4. d, m, y **int**                    | penggunaan untuk menyimpan tanggal pencatatan (misal : 1 12 2026)
5. lamaPenggunaanGadged **int**       | penggunaan untuk menyimpan lama pemakaian tiap gadget per hari dalam menit (misal : HP --> '180')
6. totalHarian **int**                | penggunaan untuk menyimpan total pemakaian semua gadget dalam satu hari
7. total **int**                      | penggunaan untuk menyimpan total pemakaian dalam satu minggu
8. jumlah **int**                     | penggunaan untuk menghitung banyak hari yang sudah terisi dalam satu minggu (maksimal 7)

## **H. Rancangan Sorting**
Pada program ini sorting menggunakan **Bubble Sort** (fungsi `urut()`) dengan membandingkan dua data yang bersebelahan, lalu menukarnya jika urutannya belum sesuai.

1. Struct `Ref`      | penggunaan sebagai penunjuk ke satu hari atau satu minggu, sehingga data asli tidak ikut berpindah (berisi indeks minggu `w`, indeks hari `i`, dan `kunci`)
2. `kunci` **long**  | penggunaan sebagai nilai pembanding (nomor hari untuk sort tanggal, total menit untuk sort screentime)
3. `naik` **int**    | penggunaan sebagai penentu arah urutan (1 = terkecil ke terbesar, 0 = terbesar ke terkecil)

Mode sorting yang tersedia :
1. Tanggal terlama ke terbaru
2. Tanggal terbaru ke terlama
3. Screentime harian terkecil ke terbesar
4. Screentime harian terbesar ke terkecil
5. Screentime mingguan terkecil ke terbesar
6. Screentime mingguan terbesar ke terkecil

Alur sorting :
1. Kumpulkan data ke array `Ref` (`kumpulHari()` atau `kumpulMinggu()`)
2. Urutkan array `Ref` dengan `urut()`
3. Cetak data sesuai urutan array `Ref`

Kapasitas array `Ref` : 140 untuk data harian (20 minggu x 7 hari) dan 20 untuk data mingguan.


## **I. Rancangan Searching**
Pada program ini searching menggunakan **Linear Search**, yaitu memeriksa data satu per satu dari minggu pertama sampai ditemukan.

1. `cariTanggal()`   | penggunaan untuk mencari tanggal yang diketik pengguna di seluruh minggu dan hari
2. `nomorHari()`     | penggunaan untuk mengubah tanggal menjadi satu angka agar mudah dibandingkan
3. `cek()`           | penggunaan untuk memeriksa apakah tanggal sudah ada atau masih dalam rentang satu minggu (juga untuk mencegah tanggal dobel)

Alur searching :
1. Pengguna memasukkan tanggal (`dd mm yy`) dan tanggal divalidasi
2. Tanggal diubah menjadi nomor hari
3. Program memeriksa semua hari di semua minggu
4. Jika cocok, tampil minggu ke berapa, hari ke berapa, rincian tiap gadget, dan total hari itu
5. Jika tidak ada yang cocok, tampil pesan `tidak ditemukan`
