#include <stdio.h>
#include <time.h>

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

void bersih(void) {
    scanf("%*[^\n]");
    scanf("%*c");
}

void simpan(const struct Data minggu[], int jm) {
    FILE *fp = fopen("data.txt", "w");
    if (fp == NULL) {
        printf("Gagal menyimpan data!\n");
        return;
    }

    fprintf(fp, "%s\n", minggu[0].nama);
    fprintf(fp, "%d %d\n", minggu[0].banyakGadged, jm);

    for (int g = 0; g < minggu[0].banyakGadged; g++)
        fprintf(fp, "%s\n", minggu[0].namaGadged[g]);

    for (int w = 0; w < jm; w++) {
        fprintf(fp, "%d %d\n", minggu[w].jumlah, minggu[w].total);

        for (int i = 0; i < minggu[w].jumlah; i++) {
            fprintf(fp, "%d %d %d %d\n",
                    minggu[w].d[i], minggu[w].m[i], minggu[w].y[i], minggu[w].totalHarian[i]);
            for (int g = 0; g < minggu[w].banyakGadged; g++)
                fprintf(fp, "%d ", minggu[w].lamaPenggunaanGadged[i][g]);
            fprintf(fp, "\n");
        }
    }

    fclose(fp);
}

int muat(struct Data minggu[], int *jm) {
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) return 0;

    struct Data tmp[20] = {0};
    int tj, ok;

    ok = fscanf(fp, " %99[^\n]", tmp[0].nama) == 1;
    ok = ok && fscanf(fp, "%d %d", &tmp[0].banyakGadged, &tj) == 2
            && tmp[0].banyakGadged >= 1 && tmp[0].banyakGadged <= 10
            && tj >= 1 && tj <= 20;

    for (int g = 0; ok && g < tmp[0].banyakGadged; g++)
        ok = fscanf(fp, " %49[^\n]", tmp[0].namaGadged[g]) == 1;

    if (ok) {
        for (int w = 1; w < 20; w++) tmp[w] = tmp[0];

    }

    for (int w = 0; ok && w < tj; w++) {
        ok = fscanf(fp, "%d %d", &tmp[w].jumlah, &tmp[w].total) == 2
             && tmp[w].jumlah >= 0 && tmp[w].jumlah <= 7;

        for (int i = 0; ok && i < tmp[w].jumlah; i++) {
            ok = fscanf(fp, "%d %d %d %d",
                        &tmp[w].d[i], &tmp[w].m[i], &tmp[w].y[i], &tmp[w].totalHarian[i]) == 4;

            for (int g = 0; ok && g < tmp[w].banyakGadged; g++)
                ok = fscanf(fp, "%d", &tmp[w].lamaPenggunaanGadged[i][g]) == 1;
        }
    }

    fclose(fp);

    if (!ok) return 0;
    for (int w = 0; w < 20; w++) minggu[w] = tmp[w];
    *jm = tj;
    return 1;
}

int inputBanyakGadged() {
    int n, ok;
    printf("Banyak gadget yang dipakai (1-10): ");
    do {
        ok = scanf("%d", &n) == 1;
        bersih();
        ok = ok && n >= 1 && n <= 10;
        if (!ok) printf("Input tidak valid, ulangi: ");
    } while (!ok);

    return n;
}

void inputNamaGadged(char nama[]) {
    int ok;
    do {
        ok = scanf(" %49[^\n]", nama) == 1;
        bersih();
        if (!ok) printf("Nama tidak boleh kosong, ulangi: ");
    } while (!ok);
}

void inputDataGadged(int a, char b[][50]) {
    for (int g = 0; g < a; g++) {
        printf("Nama gadget ke-%d: ", g + 1);
        inputNamaGadged(b[g]);
    }
}

void inputWaktuPenggunaan(struct Data *p, int hari) {
    int jam, menit, ok;

    for (int g = 0; g < p->banyakGadged; g++) {
        printf("Lama penggunaan %s (jam menit, hanya angka): ", p->namaGadged[g]);
        do {
            ok = scanf("%d %d", &jam, &menit) == 2;
            bersih();

            ok = ok && jam >= 0 && jam <= 24
                    && menit >= 0 && menit < 60
                    && jam * 60 + menit <= 1440;

            if (!ok) printf("Input tidak valid (jam 0-24, menit 0-59), ulangi: ");
        } while (!ok);

        int tot = jam * 60 + menit;
        p->lamaPenggunaanGadged[hari][g] = tot;
        p->totalHarian[hari] += tot;
        p->total += tot;
    }
}

int tanggalValid(int d, int m, int y) {
    if (y < 2026 || y > 2099) return 0;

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
        ok = scanf("%d %d %d", &a.d, &a.m, &yy) == 3;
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

long nomorHari(int d, int m, int y) {
    struct tm t = {0};
    t.tm_mday = d;
    t.tm_mon  = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12;
    return (long)(mktime(&t) / 86400);
}

int cek(const struct Data *p, long x) {
    long low = nomorHari(p->d[0], p->m[0], p->y[0]);
    long high = low;

    for (int i = 0; i < p->jumlah; i++) {
        long n = nomorHari(p->d[i], p->m[i], p->y[i]);
        if (n == x) return 1;
        if (n < low) low = n;
        if (n > high) high = n;
    }
    if (x < high - 6 || x > low + 6) return 2;
    return 0;
}

int tambahTanggal(struct Data minggu[], int *jm, struct Tanggal a) {
    long x = nomorHari(a.d, a.m, a.y);

    for (int w = 0; w < *jm; w++) {
        if (minggu[w].jumlah > 0 && cek(&minggu[w], x) == 1) {
            printf("Tanggal ini sudah diisi.\n");
            return -1;
        }
    }

    int target = -1;
    for (int w = 0; w < *jm; w++) {
        if (minggu[w].jumlah < 7 && (minggu[w].jumlah == 0 || cek(&minggu[w], x) == 0)) {
            target = w;
            break;
        }
    }

    if (target == -1) {
        if (*jm >= 20) {
            printf("Penyimpanan penuh (3 minggu) atau tanggal di luar rentang semua minggu.\n");
            return -1;
        }
        target = *jm;
        (*jm)++;
    }

    int i = minggu[target].jumlah;
    minggu[target].d[i] = a.d;
    minggu[target].m[i] = a.m;
    minggu[target].y[i] = a.y;
    minggu[target].jumlah++;
    printf("Tanggal %02d-%02d-%04d diterima (minggu ke-%d).\n", a.d, a.m, a.y, target + 1);
    return target;
}

void analisisMinggu(const struct Data *p, int nomor) {
    if (p->jumlah == 0) return;

    int maxI = 0, minI = 0, gTop = 0;
    int totalGadget[10] = {0};

    for (int i = 0; i < p->jumlah; i++) {
        if (p->totalHarian[i] > p->totalHarian[maxI]) maxI = i;
        if (p->totalHarian[i] < p->totalHarian[minI]) minI = i;
        for (int g = 0; g < p->banyakGadged; g++)
            totalGadget[g] += p->lamaPenggunaanGadged[i][g];
    }
    for (int g = 1; g < p->banyakGadged; g++)
        if (totalGadget[g] > totalGadget[gTop]) gTop = g;

    int rata = p->total / p->jumlah;
    double persen = p->total > 0 ? totalGadget[gTop] * 100.0 / p->total : 0;

    printf("\n--- Analisis Minggu ke-%d (%d hari data) ---\n", nomor, p->jumlah);
    printf("Rata-rata per hari : %d jam %d menit\n", rata / 60, rata % 60);
    printf("Hari tertinggi     : %02d-%02d-%04d (%d jam %d menit)\n",
           p->d[maxI], p->m[maxI], p->y[maxI],
           p->totalHarian[maxI] / 60, p->totalHarian[maxI] % 60);
    printf("Hari terendah      : %02d-%02d-%04d (%d jam %d menit)\n",
           p->d[minI], p->m[minI], p->y[minI],
           p->totalHarian[minI] / 60, p->totalHarian[minI] % 60);
    printf("Gadget terbanyak   : %s (%d jam %d menit, %.1f%% dari total)\n",
           p->namaGadged[gTop], totalGadget[gTop] / 60, totalGadget[gTop] % 60, persen);

    if (rata >= 480)
        printf("Kesimpulan         : Penggunaan TINGGI (>= 8 jam/hari). Coba kurangi.\n");
    else if (rata >= 240)
        printf("Kesimpulan         : Penggunaan SEDANG (4-8 jam/hari).\n");
    else
        printf("Kesimpulan         : Penggunaan RENDAH (< 4 jam/hari). Bagus!\n");

    if (p->jumlah < 7)
        printf("Catatan            : Minggu ini belum lengkap (baru %d/7 hari).\n", p->jumlah);
}

void cetakSatuMinggu(const struct Data *p, int nomor) {
    printf("\n=== Minggu ke-%d ===\n", nomor);
    for (int i = 0; i < p->jumlah; i++) {
        printf("%d. %02d-%02d-%04d\n", i + 1, p->d[i], p->m[i], p->y[i]);

        for (int g = 0; g < p->banyakGadged; g++) {
            int mnt = p->lamaPenggunaanGadged[i][g];
            printf("   - %s: %d jam %d menit\n", p->namaGadged[g], mnt / 60, mnt % 60);
        }
        printf("   Total hari ini: %d jam %d menit\n", p->totalHarian[i] / 60, p->totalHarian[i] % 60);
    }
    printf("Total minggu ini: %d jam %d menit\n", p->total / 60, p->total % 60);
    analisisMinggu(p, nomor);
}

void tampil(const struct Data minggu[], int jm) {
    int ada = 0;
    for (int w = 0; w < jm; w++) {
        if (minggu[w].jumlah == 0) continue;
        ada = 1;
        cetakSatuMinggu(&minggu[w], w + 1);
    }
    if (!ada) printf("Belum ada tanggal.\n");
}

int kumpulHari(const struct Data minggu[], int jm, struct Ref r[], int mode) {
    int n = 0;
    for (int w = 0; w < jm; w++) {
        for (int i = 0; i < minggu[w].jumlah; i++) {
            r[n].w = w;
            r[n].i = i;
            if (mode == 0) r[n].kunci = nomorHari(minggu[w].d[i], minggu[w].m[i], minggu[w].y[i]);
            else r[n].kunci = minggu[w].totalHarian[i];
            n++;
        }
    }
    return n;
}

int kumpulMinggu(const struct Data minggu[], int jm, struct Ref r[]) {
    int n = 0;
    for (int w = 0; w < jm; w++) {
        if (minggu[w].jumlah == 0) continue;
        r[n].w = w;
        r[n].i = 0;
        r[n].kunci = minggu[w].total;
        n++;
    }
    return n;
}

void urut(struct Ref r[], int n, int naik) {
    for (int a = 0; a < n - 1; a++) {
        for (int b = 0; b < n - 1 - a; b++) {
            int tukar = naik ? r[b].kunci > r[b + 1].kunci : r[b].kunci < r[b + 1].kunci;
            if (tukar) {
                struct Ref t = r[b];
                r[b] = r[b + 1];
                r[b + 1] = t;
            }
        }
    }
}

void cetakHariDetail(const struct Data minggu[], const struct Ref r[], int n) {
    for (int k = 0; k < n; k++) {
        int w = r[k].w;
        int i = r[k].i;
        printf("\n%d. %02d-%02d-%04d (Minggu ke-%d)\n",
               k + 1, minggu[w].d[i], minggu[w].m[i], minggu[w].y[i], w + 1);

        for (int g = 0; g < minggu[w].banyakGadged; g++) {
            int mnt = minggu[w].lamaPenggunaanGadged[i][g];
            printf("   - %s: %d jam %d menit\n", minggu[w].namaGadged[g], mnt / 60, mnt % 60);
        }
        printf("   Total hari ini: %d jam %d menit\n",
               minggu[w].totalHarian[i] / 60, minggu[w].totalHarian[i] % 60);
    }
}

void cetakMingguDetail(const struct Data minggu[], const struct Ref r[], int n) {
    for (int k = 0; k < n; k++)
        cetakSatuMinggu(&minggu[r[k].w], r[k].w + 1);
}

void sortTanggalMinToMax(const struct Data minggu[], int jm) {
    struct Ref r[140];
    int n = kumpulHari(minggu, jm, r, 0);
    if (n == 0) { printf("Belum ada data.\n"); return; }
    urut(r, n, 1);
    printf("\nTanggal dari terlama ke terbaru:\n");
    cetakHariDetail(minggu, r, n);
}

void sortTanggalMaxToMin(const struct Data minggu[], int jm) {
    struct Ref r[21];
    int n = kumpulHari(minggu, jm, r, 0);
    if (n == 0) { printf("Belum ada data.\n"); return; }
    urut(r, n, 0);
    printf("\nTanggal dari terbaru ke terlama:\n");
    cetakHariDetail(minggu, r, n);
}

void sortScreentimeHariMinToMax(const struct Data minggu[], int jm) {
    struct Ref r[21];
    int n = kumpulHari(minggu, jm, r, 1);
    if (n == 0) { printf("Belum ada data.\n"); return; }
    urut(r, n, 1);
    printf("\nScreentime harian dari terkecil ke terbesar:\n");
    cetakHariDetail(minggu, r, n);
}

void sortScreentimeHariMaxToMin(const struct Data minggu[], int jm) {
    struct Ref r[21];
    int n = kumpulHari(minggu, jm, r, 1);
    if (n == 0) { printf("Belum ada data.\n"); return; }
    urut(r, n, 0);
    printf("\nScreentime harian dari terbesar ke terkecil:\n");
    cetakHariDetail(minggu, r, n);
}

void sortScreentimeMingguMinToMax(const struct Data minggu[], int jm) {
    struct Ref r[20];
    int n = kumpulMinggu(minggu, jm, r);
    if (n == 0) { printf("Belum ada data.\n"); return; }
    urut(r, n, 1);
    printf("\nScreentime mingguan dari terkecil ke terbesar:\n");
    cetakMingguDetail(minggu, r, n);
}

void sortScreentimeMingguMaxToMin(const struct Data minggu[], int jm) {
    struct Ref r[3];
    int n = kumpulMinggu(minggu, jm, r);
    if (n == 0) { printf("Belum ada data.\n"); return; }
    urut(r, n, 0);
    printf("\nScreentime mingguan dari terbesar ke terkecil:\n");
    cetakMingguDetail(minggu, r, n);
}

void menuTampil(const struct Data minggu[], int jm) {
    int sub;

    printf("\nTampilkan berdasarkan:\n");
    printf("1. Urutan input\n");
    printf("2. Tanggal terlama ke terbaru\n");
    printf("3. Tanggal terbaru ke terlama\n");
    printf("4. Screentime harian terkecil ke terbesar\n");
    printf("5. Screentime harian terbesar ke terkecil\n");
    printf("6. Screentime mingguan terkecil ke terbesar\n");
    printf("7. Screentime mingguan terbesar ke terkecil\n");
    printf("Pilih: ");
    if (scanf("%d", &sub) != 1) sub = -1;
    bersih();

    if (sub < 1 || sub > 7) {
        printf("Menu tidak ada.\n");
        return;
    }

    printf("\nNama: %s\n", minggu[0].nama);

    if (sub == 1) tampil(minggu, jm);
    else if (sub == 2) sortTanggalMinToMax(minggu, jm);
    else if (sub == 3) sortTanggalMaxToMin(minggu, jm);
    else if (sub == 4) sortScreentimeHariMinToMax(minggu, jm);
    else if (sub == 5) sortScreentimeHariMaxToMin(minggu, jm);
    else if (sub == 6) sortScreentimeMingguMinToMax(minggu, jm);
    else sortScreentimeMingguMaxToMin(minggu, jm);
}

void cariTanggal(const struct Data minggu[], int jm) {
    struct Tanggal a = inputTanggalManual();
    long x = nomorHari(a.d, a.m, a.y);

    for (int w = 0; w < jm; w++) {
        for (int i = 0; i < minggu[w].jumlah; i++) {
            if (nomorHari(minggu[w].d[i], minggu[w].m[i], minggu[w].y[i]) == x) {
                printf("Tanggal %02d-%02d-%04d ada di Minggu ke-%d (hari ke-%d)\n",
                       a.d, a.m, a.y, w + 1, i + 1);
                for (int g = 0; g < minggu[w].banyakGadged; g++) {
                    int mnt = minggu[w].lamaPenggunaanGadged[i][g];
                    printf("   - %s: %d jam %d menit\n", minggu[w].namaGadged[g], mnt / 60, mnt % 60);
                }
                printf("   Total hari ini: %d jam %d menit\n",
                       minggu[w].totalHarian[i] / 60, minggu[w].totalHarian[i] % 60);
                return;
            }
        }
    }
    printf("Tanggal %02d-%02d-%04d tidak ditemukan.\n", a.d, a.m, a.y);
}

int main() {
    struct Data minggu[20] = {0};
    int jm = 1;
    int pilihan, sub;

    if (muat(minggu, &jm)) {
        printf("Data lama dimuat. Halo, %s!\n", minggu[0].nama);
    } else {
        printf("Nama: ");
        scanf(" %99[^\n]", minggu[0].nama);
        bersih();

        minggu[0].banyakGadged = inputBanyakGadged();
        inputDataGadged(minggu[0].banyakGadged, minggu[0].namaGadged);

        for (int w = 1; w < 20; w++) minggu[w] = minggu[0];

        simpan(minggu, jm);
    }

    do {
        printf("\n1. Input\n2. Tampilkan\n3. Cari tanggal\n0. Keluar\nPilih: ");
        if (scanf("%d", &pilihan) != 1) pilihan = -1;
        bersih();

        if (pilihan == 1) {
            printf("\n1. Input tanggal hari ini\n2. Input tanggal manual\nPilih: ");
            if (scanf("%d", &sub) != 1) sub = -1;
            bersih();

            if (sub == 1 || sub == 2) {
                struct Tanggal t;
                if (sub == 1) t = tanggalHariIni();
                else t = inputTanggalManual();

                int w = tambahTanggal(minggu, &jm, t);
                if (w >= 0) {
                    inputWaktuPenggunaan(&minggu[w], minggu[w].jumlah - 1);
                    if (minggu[w].jumlah == 7) {
                        printf("\nMinggu ke-%d sudah lengkap!\n", w + 1);
                        analisisMinggu(&minggu[w], w + 1);
                        simpan(minggu, jm);
                    }
                }
            }
            else printf("Menu tidak ada.\n");
        }
        else if (pilihan == 2) menuTampil(minggu, jm);
        else if (pilihan == 3) cariTanggal(minggu, jm);
        else if (pilihan != 0) printf("Menu tidak ada.\n");
    } while (pilihan != 0);

    simpan(minggu, jm);
    printf("Anda keluar\n");
    return 0;
}
