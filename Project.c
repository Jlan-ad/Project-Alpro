#include <stdio.h>
#include <time.h>

int main() {
    struct tm tgl = {0};     // kosongkan dulu semua anggotanya
    int d, m, y;

    printf("Masukkan tanggal (dd mm yyyy): ");
    scanf("%d %d %d", &d, &m, &y);

    tgl.tm_mday = d;
    tgl.tm_mon  = m - 1;       // bulan mulai dari 0
    tgl.tm_year = y + 100;    // tahun dihitung sejak 1900
    tgl.tm_hour = 12;          // opsional, hindari masalah zona waktu/DST

    mktime(&tgl);              // normalisasi + isi tm_wday otomatis

    char buffer[50];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y", &tgl);
    printf("Tanggal: %s\n", buffer);
    return 0;
}