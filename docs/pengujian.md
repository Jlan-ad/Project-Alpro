## Pengujian dan dokumentasi
 
- **Nama Program :** Program Monitoring Screentime Gadget
- **Deskripsi program :** [usulanMasalah.md](usulanMasalah.md)
- **Tanggal pengujian :** 09-Desember-2026
 
---
 
## Tabel Pengujian
 
| No. | Skenario / Input | Hasil Diharapkan | Hasil Aktual | Status | Catatan |
|:---:|---|---|---|:---:|---|
| 1 | **Tes alur normal dari awal:** Isi nama `Budi`, 2 gadget (`HP`, `Laptop`), lalu menu 1 (Input) pilih tanggal manual `01 12 26`, HP `3 0`, Laptop `2 30`, lanjut menu 2 (Tampilkan) pilih 1. | Tanggal diterima, total harian dan mingguan terhitung `5 jam 30 menit`, dan analisis mingguan muncul di akhir. | Muncul `Tanggal 01-12-2026 diterima (minggu ke-1)`, `Total hari ini: 5 jam 30 menit`, serta analisis: gadget terbanyak `HP (54.5%)` dan kesimpulan `SEDANG`. | Berhasil | Semua fitur utama jalan sesuai rencana, termasuk catatan `baru 1/7 hari`. |
| 2 | **Tes pas data masih kosong (`jumlah == 0`):** Setelah isi nama dan gadget, langsung buka menu 2 pilih 1, lalu menu 2 pilih 2. | Program ngasih info kalau belum ada data, tanpa error. | Muncul `Belum ada tanggal.` untuk mode 1 dan `Belum ada data.` untuk mode sort. | Berhasil | Program aman dari *crash* karena sudah ada pengecekan `jumlah` dan `n == 0`. |
| 3 | **Cari tanggal yang ada (*Linear Search*):** Input tanggal `05 12 26` (HP `4 0`), lalu menu 3 ketik `05 12 26`. | Muncul posisi minggu dan hari, beserta rincian gadget. | Muncul `Tanggal 05-12-2026 ada di Minggu ke-1 (hari ke-1)`, `HP: 4 jam 0 menit`, `Total hari ini: 4 jam 0 menit`. | Berhasil | Fungsi `cariTanggal()` membandingkan lewat `nomorHari()`, jadi akurat. |
| 4 | **Cari tanggal yang belum diinput:** Menu 3, ketik `09 12 26`. | Program ngasih tahu kalau tanggalnya tidak ada. | Muncul `Tanggal 09-12-2026 tidak ditemukan.` | Berhasil | Program kembali ke menu utama tanpa error. |
| 5 | **Input tanggal dobel:** Input `05 12 26`, lalu input lagi `05 12 26`. | Tanggal kedua ditolak. | Muncul `Tanggal ini sudah diisi.` dan tidak lanjut minta jam penggunaan. | Berhasil | Pengecekan `cek() == 1` di `tambahTanggal()` bekerja. |
| 6 | **Tanggal ngawur:** Di input manual ketik `31 02 26`, lalu `05 12 25`, lalu `05 12 26`. | Dua input pertama ditolak dan diminta ulang, yang ketiga diterima. | Muncul `Tanggal tidak valid, ulangi.` dua kali, lalu `Tanggal 05-12-2026 diterima (minggu ke-1)`. | Berhasil | `tanggalValid()` menolak 31 Februari dan tahun di bawah 2026. |
| 7 | **Input waktu tidak valid:** Saat diminta lama penggunaan, ketik `25 0`, lalu `10 60`, lalu `abc`, lalu `2 15`. | Tiga input pertama ditolak, yang terakhir diterima. | Muncul `Input tidak valid (jam 0-24, menit 0-59), ulangi:` sebanyak tiga kali, lalu input `2 15` diterima. | Berhasil | `bersih()` membuang sisa input sehingga huruf tidak bikin *infinite loop*. |
| 8 | **Iseng masukin huruf & angka ngawur di menu:** Ketik `abc`, lalu `9` di menu utama. | Program menolak keduanya dan balik ke menu. | Muncul `Menu tidak ada.` untuk `abc` dan juga untuk `9`, lalu balik ke menu. | Berhasil | Validasi `scanf("%d", ...) != 1` ampuh menahan input huruf. |
| 9 | **Isi 1 minggu penuh (7 hari):** Input tanggal `01` sampai `07 12 26` dengan 2 gadget. | Setelah hari ke-7 muncul pesan minggu lengkap dan analisis otomatis. | Muncul `Minggu ke-1 sudah lengkap!`, rata-rata `5 jam 30 menit`, tertinggi `03-12-2026 (10 jam)`, terendah `07-12-2026 (2 jam)`, `HP 77.9%`, kesimpulan `SEDANG`. | Berhasil | Catatan `belum lengkap` tidak muncul karena data sudah 7/7 hari. |
| 10 | **Data tersimpan permanen:** Keluar dengan menu 0, lalu jalankan program lagi. | Data lama dimuat dan tidak diminta input nama lagi. | Muncul `Data lama dimuat. Halo, Budi!` dan seluruh data minggu ke-1 masih ada. | Berhasil | `simpan()` dan `muat()` konsisten dengan format `data.txt`. |
| 11 | **Tanggal di luar rentang minggu pertama:** Setelah minggu ke-1 penuh, input `08 12 26`, lalu `20 12 26`. | `08 12 26` masuk minggu ke-2, `20 12 26` masuk minggu ke-3. | Muncul `diterima (minggu ke-2)` untuk tanggal 08 dan `diterima (minggu ke-3)` untuk tanggal 20. | Berhasil | Pembagian minggu otomatis lewat `cek()` dan rentang 7 hari. |
| 12 | **Urutkan screentime harian terbesar:** Menu 2 pilih 5. | Hari diurutkan dari total terbesar ke terkecil. | Urutan: `10 jam`, `8 jam`, `7 jam`, `5 jam`, `4 jam`, `2 jam 30 menit`, `2 jam`, `1 jam`. | Berhasil | *Bubble Sort* menukar satu paket `struct Ref` dengan benar, lintas minggu. |
| 13 | **Urutkan screentime mingguan terbesar:** Menu 2 pilih 7. | Minggu diurutkan dari total terbesar, masing-masing dengan analisisnya. | Urutan: Minggu ke-1 (`38 jam 30 menit`), Minggu ke-3 (`2 jam`), Minggu ke-2 (`1 jam`), dan tiap minggu diakhiri analisis. | Berhasil | Minggu ke-3 menampilkan `RENDAH` dan catatan `baru 1/7 hari`. |
