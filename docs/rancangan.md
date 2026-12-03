# Rancangan Program: KosPocket

## 1. Flowchart

![Flowchart alur utama KosPocket](flowchart-utama.png)

## 2. Rancangan Struct dan Data

Entitas utama masalah ini adalah **kantong dana**, yaitu wadah uang yang punya jatah (alokasi), pemakaian (terpakai), dan sisa. Data disimpan dalam *array of struct* berkapasitas `MAKS = 20` dengan pencacah `jumlah` (awalnya 0).

```c
#define MAKS 20
#define BATAS_HEMAT 600000     /* sisa bersih di bawah ini = Mode Hemat */
#define MAKS_UANG 30000000L    /* batas input uang */

struct Kantong {
    char kode[6];     /* kode singkat, maks 5 karakter (contoh: KOS, MKN) */
    char nama[30];    /* nama kantong */
    long alokasi;     /* dana yang dialokasikan */
    long terpakai;    /* dana yang sudah dipakai */
    long sisa;        /* alokasi - terpakai */
};

struct Kantong data[MAKS];
int jumlah = 0;

```

**Aturan status kantong:** Lunas (kode KOS), Tidak aktif (alokasi 0), Habis (sisa 0), Menipis (sisa kurang dari 20% alokasi), selain itu Aman.

**Aturan pembagian dana** (sisa bersih = pemasukan - pengeluaran tetap):

| Mode | Syarat | Makan | Tabungan | Kuliah | Hiburan |
| --- | --- | --- | --- | --- | --- |
| Normal | sisa bersih >= 600.000 | 50% | 20% | 15% | 15% |
| Hemat | sisa bersih < 600.000 | 65% | 20% | 15% | 0% |

## 3. Daftar Fungsi

| Fungsi | Tanggung jawab |
| --- | --- |
| `tampilMenu()` | Menampilkan menu utama (0-7) |
| `buangSisaBaris()` | Membuang sisa karakter di baris input agar input berikutnya tidak kacau |
| `bacaAngka(pesan, min, max)` | Membaca angka; menolak huruf dan nilai di luar rentang, mengulang sampai valid; mengembalikan -1 jika input habis |
| `setKantong(i, kode, nama, alokasi, terpakai)` | Mengisi kantong di indeks i dan menghitung sisa |
| `statusKantong(k)` | Menentukan status kantong (Habis, Menipis, Aman, Tidak aktif, Lunas) |
| `tampilRekap()` | Menampilkan tabel kantong, status, total alokasi, dan total terpakai |
| `selectionSort()` | Mengurutkan `data[]` berdasarkan sisa, terbesar ke terkecil |
| `cariIndex(kunci)` | Linear Search berdasarkan kode; mengembalikan indeks atau -1 |
| `cariKantong()` | Meminta kode, memanggil `cariIndex`, menampilkan detail kantong |
| `tambahKantong()` | Membuat kantong baru dengan memindahkan dana dari kantong sumber; menolak jika kapasitas penuh, kode kembar, atau sumber tidak punya sisa |
| `alokasiOtomatis()` | Membaca pemasukan dan pengeluaran tetap, memilih mode Normal/Hemat, membagi dana ke 5 kantong, menampilkan batas aman makan per hari |
| `catatPengeluaran()` | Mengurangi saldo kantong, menolak nominal melebihi sisa, menampilkan peringatan Menipis/Habis |
| `main()` | Setup awal, lalu menu berulang (`do-while` + `switch`) sampai pilihan 0 |

## 4. Kode Non-Final yang Bisa Dijalankan

```c
#include <stdio.h>
#include <string.h>

#define MAKS 20
#define BATAS_HEMAT 600000
#define MAKS_UANG 30000000L   /* batas input uang, supaya hitungan tidak meluap */

struct Kantong {
    char kode[6];
    char nama[30];
    long alokasi;
    long terpakai;
    long sisa;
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
long bacaAngka(char pesan[], long min, long max) {
    long angka;
    while (1) {
        printf("%s (%ld-%ld): ", pesan, min, max);
        if (scanf("%ld", &angka) != 1) {
            if (feof(stdin)) return -1;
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
void setKantong(int i, char kode[], char nama[], long alokasi, long terpakai) {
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
    long totalAlokasi = 0, totalTerpakai = 0;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    printf("\n%-3s %-6s %-16s %-10s %-10s %-10s %s\n",
           "No", "Kode", "Nama", "Alokasi", "Terpakai", "Sisa", "Status");
    for (i = 0; i < jumlah; i++) {
        s = statusKantong(data[i]);
        printf("%-3d %-6s %-16s %-10ld %-10ld %-10ld ",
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
    printf("Total alokasi: %ld | Total terpakai: %ld\n", totalAlokasi, totalTerpakai);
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
    else printf("%s | %s | Alokasi %ld | Terpakai %ld | Sisa %ld\n",
                data[i].kode, data[i].nama,
                data[i].alokasi, data[i].terpakai, data[i].sisa);
}

/* Kantong baru dibuat dengan memindahkan dana dari kantong yang sudah ada,
   sehingga total alokasi semua kantong tidak berubah. */
void tambahKantong() {
    char kode[6];
    char nama[30];
    char sumber[6];
    long alokasi;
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
    printf("Kantong %s dibuat dari %s sebesar %ld.\n", kode, sumber, alokasi);
}

void alokasiOtomatis() {
    long pemasukan, biayaKos, sisaBersih;
    long makan, tabungan, kuliah, hiburan;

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

    printf("Alokasi otomatis selesai. Sisa bersih: %ld\n", sisaBersih);
    printf("Batas aman makan per hari: %ld\n", makan / 30);
}

void catatPengeluaran() {
    char kode[6];
    long nominal;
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
        printf("Pengeluaran melebihi sisa kantong (%ld).\n", data[idx].sisa);
        return;
    }

    data[idx].terpakai += nominal;
    data[idx].sisa -= nominal;
    printf("Pengeluaran dicatat. Sisa kantong %s: %ld\n",
           data[idx].kode, data[idx].sisa);

    s = statusKantong(data[idx]);
    if (s == 0)
        printf("PERINGATAN: kantong %s sudah HABIS!\n", data[idx].nama);
    else if (s == 1)
        printf("PERINGATAN: kantong %s MENIPIS!\n", data[idx].nama);
}


int main() {
    int pilihan;
    long tambah;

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
        pilihan = (int) bacaAngka("Pilih", 0, 7);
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
    printf("Terima kasih!\n");
    return 0;
}

```


## 5. Kendala dan Upaya Perbaikan

**Kendala:**

**Upaya perbaikan:** 