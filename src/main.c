#include <stdio.h>
#include <string.h>

#define MAKS 20
#define BATAS_HEMAT 600000
#define MAKS_UANG 5000000   /* batas input uang: Rp5.000.000 */

struct Kantong {
    char kode[6];
    char nama[30];
    int alokasi;
    int terpakai;
    int sisa;
};

struct Kantong data[MAKS];
int jumlah = 0;

/* ---------- FUNGSI ---------- */

void tampilMenu() {
    printf("\n=== KOSPOCKET ===\n");
    printf("1. Catat pengeluaran\n");
    printf("2. Tampilkan rekap kantong\n");
    printf("3. Urutkan kantong (sisa terbesar)\n");
    printf("4. Cari kantong\n");
    printf("5. Tambah kantong baru\n");
    printf("6. Alokasi ulang dari pemasukan\n");
    printf("7. Kosongkan data\n");
    printf("0. Keluar\n");
}

/* Membuang sisa karakter di baris input */
void buangSisaBaris() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Membaca angka, mengulang sampai valid dan masuk rentang.
   Mengembalikan -1 jika input sudah habis. */
int bacaAngka(char pesan[], int min, int max) {
    int angka;
    while (1) {
        printf("%s (%d-%d): ", pesan, min, max);
        if (scanf("%d", &angka) != 1) {
            buangSisaBaris();
            printf("Harus angka!\n");
        } else {
            buangSisaBaris();
            if (angka < min || angka > max) {
                printf("Di luar rentang!\n");
            } else {
                return angka;
            }
        }
    }
}

/* Mengisi satu kantong di posisi i */
void setKantong(int i, char kode[], char nama[], int alokasi, int terpakai) {
    strcpy(data[i].kode, kode);
    strcpy(data[i].nama, nama);
    data[i].alokasi = alokasi;
    data[i].terpakai = terpakai;
    data[i].sisa = alokasi - terpakai;
}

/* 0 = Habis, 1 = Menipis, 2 = Aman, 3 = Tidak aktif, 4 = Lunas */
int statusKantong(struct Kantong k) {
    if (strcmp(k.kode, "KOS") == 0) return 4;
    if (k.alokasi == 0) return 3;
    if (k.sisa == 0) return 0;
    if (k.sisa * 5 < k.alokasi) return 1;   /* sisa < 20% alokasi */
    return 2;
}

void tampilRekap() {
    int i, s;
    int totalAlokasi = 0, totalTerpakai = 0;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    printf("\n%-3s %-6s %-16s %-10s %-10s %-10s %s\n",
           "No", "Kode", "Nama", "Alokasi", "Terpakai", "Sisa", "Status");
    for (i = 0; i < jumlah; i++) {
        s = statusKantong(data[i]);
        printf("%-3d %-6s %-16s %-10d %-10d %-10d ",
               i + 1, data[i].kode, data[i].nama,
               data[i].alokasi, data[i].terpakai, data[i].sisa);
        if (s == 0) printf("Habis\n");
        else if (s == 1) printf("Menipis\n");
        else if (s == 2) printf("Aman\n");
        else if (s == 3) printf("Tidak aktif\n");
        else printf("Lunas\n");
        totalAlokasi += data[i].alokasi;
        totalTerpakai += data[i].terpakai;
    }
    printf("Total alokasi: %d | Total terpakai: %d\n", totalAlokasi, totalTerpakai);
}

/* Selection Sort: sisa terbesar ke terkecil */
void selectionSort() {
    int i, j, maks;
    struct Kantong temp;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    for (i = 0; i < jumlah - 1; i++) {
        maks = i;
        for (j = i + 1; j < jumlah; j++) {
            if (data[j].sisa > data[maks].sisa) maks = j;
        }
        if (maks != i) {
            temp = data[i];
            data[i] = data[maks];
            data[maks] = temp;
        }
    }
}

/* Linear Search: mengembalikan indeks, atau -1 jika tidak ada */
int cariIndex(char kunci[]) {
    int i;
    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].kode, kunci) == 0) return i;
    }
    return -1;
}

void cariKantong() {
    char kunci[6];
    int i;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    printf("Kode kantong: ");
    if (scanf("%5s", kunci) != 1) return;
    buangSisaBaris();
    i = cariIndex(kunci);
    if (i == -1) printf("Kantong tidak ditemukan.\n");
    else printf("%s | %s | Alokasi %d | Terpakai %d | Sisa %d\n",
                data[i].kode, data[i].nama,
                data[i].alokasi, data[i].terpakai, data[i].sisa);
}

/* Kantong baru dibuat dengan memindahkan dana dari kantong yang sudah ada,
   sehingga total alokasi semua kantong tidak berubah. */
void tambahKantong() {
    char kode[6];
    char nama[30];
    char sumber[6];
    int alokasi;
    int idxSumber;

    if (jumlah >= MAKS) {
        printf("Kapasitas kantong sudah penuh.\n");
        return;
    }
    if (jumlah == 0) {
        printf("Belum ada kantong sumber dana. Lakukan alokasi ulang (menu 6).\n");
        return;
    }

    printf("Kode kantong (maksimal 5 karakter): ");
    if (scanf("%5s", kode) != 1) return;
    buangSisaBaris();

    if (cariIndex(kode) != -1) {
        printf("Kode kantong sudah digunakan.\n");
        return;
    }

    printf("Nama kantong: ");
    if (scanf(" %29[^\n]", nama) != 1) return;
    buangSisaBaris();

    printf("Ambil dana dari kantong (kode): ");
    if (scanf("%5s", sumber) != 1) return;
    buangSisaBaris();
    idxSumber = cariIndex(sumber);
    if (idxSumber == -1) {
        printf("Kantong sumber tidak ditemukan.\n");
        return;
    }
    if (data[idxSumber].sisa <= 0) {
        printf("Kantong sumber tidak punya sisa dana.\n");
        return;
    }

    alokasi = bacaAngka("Dana dipindahkan", 1, data[idxSumber].sisa);
    if (alokasi < 0) return;

    /* pindahkan dana: total alokasi tetap sama */
    data[idxSumber].alokasi -= alokasi;
    data[idxSumber].sisa -= alokasi;

    setKantong(jumlah, kode, nama, alokasi, 0);
    jumlah++;
    printf("Kantong %s dibuat dari %s sebesar %d.\n", kode, sumber, alokasi);
}

void alokasiOtomatis() {
    int pemasukan, biayaKos, sisaBersih;
    int makan, tabungan, kuliah, hiburan;

    pemasukan = bacaAngka("Total pemasukan", 1, MAKS_UANG);
    if (pemasukan < 0) return;
    biayaKos = bacaAngka("Pengeluaran tetap (bayar kos/kebutuhan wajib)", 0, pemasukan);
    if (biayaKos < 0) return;

    sisaBersih = pemasukan - biayaKos;
    if (sisaBersih < BATAS_HEMAT) {
        makan = sisaBersih * 65 / 100;
        tabungan = sisaBersih * 20 / 100;
        kuliah = sisaBersih - makan - tabungan;
        hiburan = 0;
        printf("Mode Hemat aktif.\n");
    } else {
        makan = sisaBersih * 50 / 100;
        tabungan = sisaBersih * 20 / 100;
        kuliah = sisaBersih * 15 / 100;
        hiburan = sisaBersih - makan - tabungan - kuliah;
        printf("Mode normal aktif.\n");
    }

    /* Alokasi mengganti seluruh daftar dengan lima kantong anggaran. */
    setKantong(0, "KOS", "Bayar Kos", biayaKos, biayaKos);
    setKantong(1, "MKN", "Makan & Harian", makan, 0);
    setKantong(2, "TAB", "Tabungan", tabungan, 0);
    setKantong(3, "KUL", "Kuliah & Tugas", kuliah, 0);
    setKantong(4, "HIB", "Hiburan", hiburan, 0);
    jumlah = 5;

    printf("Alokasi otomatis selesai. Sisa bersih: %d\n", sisaBersih);
    printf("Batas aman makan per hari: %d\n", makan / 30);
}

void catatPengeluaran() {
    char kode[6];
    int nominal;
    int idx, s;

    if (jumlah == 0) {
        printf("Belum ada kantong.\n");
        return;
    }

    printf("Kode kantong: ");
    if (scanf("%5s", kode) != 1) return;
    buangSisaBaris();
    idx = cariIndex(kode);
    if (idx == -1) {
        printf("Kantong tidak ditemukan.\n");
        return;
    }

    nominal = bacaAngka("Nominal pengeluaran", 1, MAKS_UANG);
    if (nominal < 0) return;
    if (nominal > data[idx].sisa) {
        printf("Pengeluaran melebihi sisa kantong (%d).\n", data[idx].sisa);
        return;
    }

    data[idx].terpakai += nominal;
    data[idx].sisa -= nominal;
    printf("Pengeluaran dicatat. Sisa kantong %s: %d\n",
           data[idx].kode, data[idx].sisa);

    s = statusKantong(data[idx]);
    if (s == 0)
        printf("PERINGATAN: kantong %s sudah HABIS!\n", data[idx].nama);
    else if (s == 1)
        printf("PERINGATAN: kantong %s MENIPIS!\n", data[idx].nama);
}

/* ---------- MAIN ---------- */

int main() {
    int pilihan, tambah;

    printf("=== SETUP ANGGARAN BULANAN ===\n");
    printf("Masukkan pemasukan dan pengeluaran tetap terlebih dahulu.\n");
    alokasiOtomatis();
    if (jumlah == 0) {
        printf("Input selesai. Program dihentikan.\n");
        return 0;
    }

    printf("\n=== KANTONG YANG TERSEDIA ===\n");
    tampilRekap();
    while (1) {
        tambah = bacaAngka("Tambah kantong baru? (0=Tidak, 1=Ya)", 0, 1);
        if (tambah < 0) {
            printf("Input selesai. Program dihentikan.\n");
            return 0;
        }
        if (tambah == 0) break;
        tambahKantong();
    }

    do {
        tampilMenu();
        pilihan = bacaAngka("Pilih", 0, 7);
        if (pilihan < 0) {
            printf("Input selesai. Program dihentikan.\n");
            break;
        }
        switch (pilihan) {
            case 1: catatPengeluaran(); break;
            case 2: tampilRekap(); break;
            case 3: selectionSort(); tampilRekap(); break;
            case 4: cariKantong(); break;
            case 5: tambahKantong(); break;
            case 6: alokasiOtomatis(); break;
            case 7: jumlah = 0; printf("Data dikosongkan.\n"); break;
        }
    } while (pilihan != 0);
    printf("SELESAI\n");
    return 0;
}