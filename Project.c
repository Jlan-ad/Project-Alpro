#include <stdio.h>
#include <time.h>

struct Tanggal {
    int d, m, y;
};

struct Data {
    int total;                         // total semua hari, dalam menit
    int totalHarian[7];                // total per hari, dalam menit
    int jumlah;
    char nama[100];
    int d[7], m[7], y[7];
    int banyakGadged;
    int lamaPenggunaanGadged[7][10];   // [hari][gadget ke-], dalam menit
    char namaGadged[10][50];
};

void bersih(void) {
    scanf("%*[^\n]");
    scanf("%*c");
}

// mengisi durasi semua gadget untuk 1 hari (hari = indeks hari)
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
        p->totalHarian[hari] += tot;   // dijumlah per hari
        p->total += tot;               // dijumlah keseluruhan
    }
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

// mengubah tanggal jadi nomor hari supaya mudah dibandingkan antar bulan (kabisat otomatis ikut)
long nomorHari(int d, int m, int y) {
    struct tm t = {0};
    t.tm_mday = d;
    t.tm_mon  = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12;
    return (long)(mktime(&t) / 86400);
}

// return 0 = boleh, 1 = tanggal sudah ada, 2 = di luar rentang 7 hari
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

// return 1 = tanggal berhasil ditambah, 0 = ditolak
int tambahTanggal(struct Data *p, struct Tanggal a) {
    if (p->jumlah >= 7) {
        printf("Data sudah penuh (7 hari).\n");
        return 0;
    }
    if (p->jumlah > 0) {
        int hasil = cek(p, nomorHari(a.d, a.m, a.y));
        if (hasil == 1) { printf("Tanggal ini sudah diisi.\n"); return 0; }
        if (hasil == 2) { printf("Di luar rentang 7 hari dari data yang ada.\n"); return 0; }
    }

    int i = p->jumlah;
    p->d[i] = a.d;
    p->m[i] = a.m;
    p->y[i] = a.y;
    p->jumlah++;
    printf("Tanggal %02d-%02d-%04d diterima.\n", a.d, a.m, a.y);
    return 1;
}

void tampil(const struct Data *p) {
    printf("\nNama: %s\n", p->nama);
    if (p->jumlah == 0) { printf("Belum ada tanggal.\n"); return; }
    printf("Tanggal     ");
    for (int i = 0; i < p->jumlah; i++) {
        
        for(int j=0;j<p->banyakGadged;j++){
            printf("        %s        ",p->namaGadged[j]);
        }
        
        printf("\n%d. %02d-%02d-%04d ", i + 1, p->d[i], p->m[i], p->y[i]);
        for (int g = 0; g < p->banyakGadged; g++) {
            
            int mnt = p->lamaPenggunaanGadged[i][g];
            printf(" %d jam %d menit ", mnt / 60, mnt % 60);
        }
        printf("\nTotal hari ini: %d jam %d menit",
               p->totalHarian[i] / 60, p->totalHarian[i] % 60);
    }
    printf("\nTotal keseluruhan: %d jam %d menit\n", p->total / 60, p->total % 60);
}
void simpan(const struct Data *p) {
    FILE *fp = fopen("data.txt", "w");
    if (fp == NULL) {
        printf("Gagal menyimpan data!\n");
        return;
    }
    fprintf(fp, "%s\n", p->nama);
    fprintf(fp, "%d %d %d\n", p->banyakGadged, p->jumlah, p->total);

    for (int g = 0; g < p->banyakGadged; g++)
        fprintf(fp, "%s\n", p->namaGadged[g]);

    for (int i = 0; i < p->jumlah; i++) {
        fprintf(fp, "%d %d %d %d\n", p->d[i], p->m[i], p->y[i], p->totalHarian[i]);
        for (int g = 0; g < p->banyakGadged; g++)
            fprintf(fp, "%d ", p->lamaPenggunaanGadged[i][g]);
        fprintf(fp, "\n");
    }

    fclose(fp);
}
int muat(struct Data *p) {
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) return 0;

    struct Data tmp = {0};   // baca ke tmp dulu, supaya data asli aman kalau file rusak
    int ok;

    ok = fscanf(fp, " %99[^\n]", tmp.nama) == 1;
    ok = ok && fscanf(fp, "%d %d %d", &tmp.banyakGadged, &tmp.jumlah, &tmp.total) == 3;
    ok = ok && tmp.banyakGadged >= 1 && tmp.banyakGadged <= 10
            && tmp.jumlah >= 0 && tmp.jumlah <= 7;

    for (int g = 0; ok && g < tmp.banyakGadged; g++)
        ok = fscanf(fp, " %49[^\n]", tmp.namaGadged[g]) == 1;

    for (int i = 0; ok && i < tmp.jumlah; i++) {
        ok = fscanf(fp, "%d %d %d %d",
                    &tmp.d[i], &tmp.m[i], &tmp.y[i], &tmp.totalHarian[i]) == 4;

        for (int g = 0; ok && g < tmp.banyakGadged; g++)
            ok = fscanf(fp, "%d", &tmp.lamaPenggunaanGadged[i][g]) == 1;
    }

    fclose(fp);

    if (!ok) return 0;
    *p = tmp;
    return 1;
}


int main() {
    struct Data mingguan = {0};
    int pilihan, sub;
    

    if (muat(&mingguan)) {
        printf("Data lama dimuat. Halo, %s!\n", mingguan.nama);
    } else {
        printf("Nama: ");
        scanf(" %99[^\n]", mingguan.nama);
        bersih();

        mingguan.banyakGadged = inputBanyakGadged();
        inputDataGadged(mingguan.banyakGadged, mingguan.namaGadged);
        simpan(&mingguan);
    }
    do {
        printf("\n1. Input\n2. Tampilkan\n0. Keluar\nPilih: ");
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

                if (tambahTanggal(&mingguan, t))
                    inputWaktuPenggunaan(&mingguan, mingguan.jumlah - 1);
            }
            else printf("Menu tidak ada.\n");
        }
        else if (pilihan == 2) tampil(&mingguan);
        else if (pilihan != 0) printf("Menu tidak ada.\n");
    } while (pilihan != 0);

    simpan(&mingguan);
    printf("Anda keluar\n");
    return 0;
}