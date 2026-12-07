#include <stdio.h>
#include <time.h>

struct Tanggal {
    int d, m, y;
};

struct Data {
    int jumlah;
    char nama[100];
    int d[7], m[7], y[7];
};

void bersih() {
    scanf("%*[^\n]");
    scanf("%*c");
}

int tanggalValid(int d, int m, int y) {
    if (y < 2026 || y > 2099) return 0;      // setara tahun 26-99 di kodemu

    struct tm t = {0};
    t.tm_mday = d;
    t.tm_mon  = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12;
    mktime(&t);
    return t.tm_mday == d && t.tm_mon == m - 1 && t.tm_year == y - 1900;
}

struct Tanggal inputTanggalManual() {
    struct Tanggal a = {0};
    int yy, ok = 0;

    while (!ok) {
        printf("Tanggal (dd mm yy): ");
        ok = scanf("%02d %02d %02d", &a.d, &a.m, &yy) == 3;
        bersih();

        if (ok) {
            a.y = 2000 + yy;                
            ok = yy >= 0 && yy <= 99 && tanggalValid(a.d, a.m, a.y);
        }
        if (!ok) printf("Tanggal tidak valid, ulangi.\n");
    }
    return a;
}

struct Tanggal tanggalHariIni() {
    struct Tanggal a = {0};

    time_t sekarang = time(NULL);
    struct tm *t = localtime(&sekarang);

    a.d = t->tm_mday;
    a.m = t->tm_mon + 1;
    a.y = t->tm_year + 1900;

    return a;
}

long nomorHari(int d, int m, int y) {//fungsinya buat mengubah tanggal menjadi detik karena jika langsung pake tanggal pas bulannya beda akan sulit di fix//
    struct tm t = {0};//bisa saja menggunakan tanggal dengan mengubah bulan menjadi 30 hari, tergantung bulan apa, namung kodenya akan panjang karena harus menyamakan tiap bulan dengan jumlah harinya, belum lagi jika kabisat pada februari//
    t.tm_mday = d;
    t.tm_mon  = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12;
    return (long)(mktime(&t) / 86400);
}

int cek(const struct Data *p, long x) {//menggunakan const karena hanya melihat dan mencari data yang terdouble dan membandingkan tanggal terbaru dan terlama agar tidak lebih dari 7 hari//
    long low = nomorHari(p->d[0], p->m[0], p->y[0]);
    long high = low;//mengubah nilai high dan low menjadi tanggal saat ini//

    for (int i = 0; i < p->jumlah; i++) {
        long n = nomorHari(p->d[i], p->m[i], p->y[i]);
        if (n == x) return 1;//mengecek jika terdapat tanggal yang sama dengan imput tanggal sebelumnya//
        if (n < low) low = n;// jika ada tanggal yang lebih kecil dari low maka n akan diterapkan ke low//
        if (n > high) high = n;//jika ada tanggal yang lebih besar dari high maka n akan menggantikan high//
    }
    if (x < high - 6 || x > low + 6) return 2;//jika melebihi 6hari dari input tanggal pertama, baik data yang seminggu lalu ataupun lama sehingga tanggalnya tidak dapat melebihi 7 hari//
    return 0;
}


void tambahTanggal(struct Data *p, struct Tanggal a) {
    if (p->jumlah >= 7) {
        printf("Data sudah penuh (7 hari).\n");
        return;
    }
    if (p->jumlah > 0) { // ketika bukan tanggal pertama//
        int hasil = cek(p, nomorHari(a.d, a.m, a.y));
        if (hasil == 1) { printf("Tanggal ini sudah diisi.\n"); return; }
        if (hasil == 2) { printf("Di luar rentang 7 hari dari data yang ada.\n"); return; }
    }

    int i = p->jumlah;
    p->d[i] = a.d;
    p->m[i] = a.m;
    p->y[i] = a.y;
    p->jumlah++;
    printf("Tanggal %02d-%02d-%04d diterima.\n", a.d, a.m, a.y);
}

void tampil(const struct Data *p) {
    printf("\nNama: %s\n", p->nama);
    if (p->jumlah == 0) { printf("Belum ada tanggal.\n"); return; }
    for (int i = 0; i < p->jumlah; i++)
        printf("%d. %02d-%02d-%04d\n", i + 1, p->d[i], p->m[i], p->y[i]);
}

int main() {
    struct Data mingguan = {0};
    int pilihan;

    printf("Nama: ");
    scanf(" %99[^\n]", mingguan.nama);
    bersih();

    do {
        printf("\n1. Input hari ini\n2. Input tanggal manual\n3. Tampilkan\n0. Keluar\nPilih: ");
        if (scanf("%d", &pilihan) != 1) pilihan = -1;
        bersih();

        if (pilihan == 1)      tambahTanggal(&mingguan, tanggalHariIni());
        else if (pilihan == 2) tambahTanggal(&mingguan, inputTanggalManual());
        else if (pilihan == 3) tampil(&mingguan);
        else if (pilihan != 0) printf("Menu tidak ada.\n");
    } while (pilihan != 0);

    return 0;
}