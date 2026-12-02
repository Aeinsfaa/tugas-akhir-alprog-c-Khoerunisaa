# Rancangan Program: KosPocket

## 1. Rancangan Struct dan Data
Program menyimpan daftar kantong anggaran di memori menggunakan *array of struct* berkapasitas maksimum `MAKS = 20` (`struct Kantong data[MAKS]`) dan variabel pencacah `jumlah` (awalnya `0`).

```c
#define MAKS 20

struct Kantong {
    char kode[6];     /* Kode singkat kantong, maks 5 karakter (contoh: KOS, MKN) */
    char nama[30];    /* Nama lengkap kantong anggaran */
    long alokasi;     /* Nominal dana yang dialokasikan ke kantong */
    long terpakai;    /* Nominal dana yang sudah digunakan */
    long sisa;        /* Sisa dana kantong (alokasi - terpakai) */
};

```

* `data[MAKS]`: *array* penyimpan data kantong selama program berjalan.
* `jumlah`: menyimpan jumlah kantong aktif yang tersimpan di *array* `data`.

## 2. Daftar Fungsi

* `tampilMenu()`: menampilkan pilihan menu utama (`0`–`7`) ke terminal.
* `bacaAngka(pesan, min, max)`: membaca input `long` dengan perulangan validasi tipe angka dan batas rentang `[min, max]`.
* `setKantong(i, kode, nama, alokasi, terpakai)`: mengisi data kantong ke indeks `i` dan menghitung `sisa = alokasi - terpakai`.
* `isiDataContoh()`: mengisi 5 data contoh awal (`KOS`, `MKN`, `TAB`, `KUL`, `HIB`) dan mengatur `jumlah = 5`.
* `statusKantong(k)`: menentukan status kantong (`0` = *Habis* jika `sisa == 0`; `1` = *Menipis* jika `sisa * 100 < alokasi * 20`; `2` = *Aman* selainnya).
* `tampilRekap()`: menampilkan tabel daftar kantong, status masing-masing, serta total alokasi dan total terpakai.
* `selectionSort()`: mengurutkan *array* `data` berdasarkan `sisa` dari terbesar ke terkecil menggunakan *selection sort*.
* `cariIndex(kunci)`: mencari indeks kantong berdasarkan kecocokan `kode` (`strcmp == 0`) menggunakan *linear search*; mengembalikan `-1` jika tidak ditemukan.
* `cariKantong()`: menerima input kode kantong dan menampilkan rincian data kantong jika ditemukan.
* `tambahKantong()`: *placeholder* kosong pada versi non-final (`TODO` untuk tahap implementasi berikutnya).
* `alokasiOtomatis()` *(versi awal)*: membaca pemasukan dan pengeluaran tetap, menghitung `sisaBersih`, lalu membagi ke 5 kantong (`KOS`, `MKN`, `TAB`, `KUL`, `HIB`) dengan satu skema pembagian awal (belum ada *Mode Hemat*).
* `catatPengeluaran()` *(versi awal)*: mencari kantong berdasarkan kode, memeriksa agar nominal pengeluaran tidak melebihi `sisa`, lalu memperbarui `terpakai` dan `sisa` (belum ada peringatan *Menipis/Habis*).
* `main()`: menginisialisasi data contoh lalu menjalankan perulangan menu utama (`do-while` + `switch`) hingga pengguna memilih `0`.

## 3. Pseudocode Algoritma Utama

```text
MULAI main
  PANGGIL isiDataContoh()
  ULANGI (do-while):
    PANGGIL tampilMenu()
    pilihan <- bacaAngka("Pilih", 0, 7)
    PILIH pilihan:
      KASUS 1: PANGGIL catatPengeluaran()
      KASUS 2: PANGGIL tampilRekap()
      KASUS 3: PANGGIL selectionSort(); PANGGIL tampilRekap()
      KASUS 4: PANGGIL cariKantong()
      KASUS 5: PANGGIL tambahKantong()
      KASUS 6: PANGGIL alokasiOtomatis()
      KASUS 7: jumlah <- 0; TAMPILKAN "Data dikosongkan."
    AKHIR PILIH
  SELAMA pilihan != 0
  TAMPILKAN "Terima kasih!"
SELESAI

MULAI alokasiOtomatis
  pemasukan <- bacaAngka("Total pemasukan", 1, 1000000000)
  biayaKos <- bacaAngka("Pengeluaran tetap", 0, pemasukan)
  sisaBersih <- pemasukan - biayaKos

  makan <- sisaBersih * 50 / 100
  tabungan <- sisaBersih * 20 / 100
  kuliah <- sisaBersih * 15 / 100
  hiburan <- sisaBersih - makan - tabungan - kuliah

  SET indeks 0..4 untuk KOS, MKN, TAB, KUL, HIB
  jumlah <- 5
  TAMPILKAN "Alokasi selesai. Sisa bersih: " + sisaBersih
SELESAI

MULAI catatPengeluaran
  JIKA jumlah == 0 MAKA
    TAMPILKAN "Belum ada kantong."
    KEMBALI
  AKHIR JIKA

  BACA kode
  idx <- cariIndex(kode)
  JIKA idx == -1 MAKA
    TAMPILKAN "Kantong tidak ditemukan."
    KEMBALI
  AKHIR JIKA

  nominal <- bacaAngka("Nominal pengeluaran", 1, 1000000000)
  JIKA nominal > data[idx].sisa MAKA
    TAMPILKAN "Pengeluaran melebihi sisa kantong."
    KEMBALI
  AKHIR JIKA

  data[idx].terpakai <- data[idx].terpakai + nominal
  data[idx].sisa <- data[idx].sisa - nominal
  TAMPILKAN "Pengeluaran dicatat. Sisa kantong: " + data[idx].sisa
SELESAI

MULAI selectionSort
  JIKA jumlah == 0 MAKA
    TAMPILKAN "Belum ada data."
    KEMBALI
  AKHIR JIKA

  UNTUK i <- 0 SAMPAI jumlah - 2 DO
    maks <- i
    UNTUK j <- i + 1 SAMPAI jumlah - 1 DO
      JIKA data[j].sisa > data[maks].sisa MAKA
        maks <- j
      AKHIR JIKA
    AKHIR UNTUK
    JIKA maks != i MAKA
      tukar data[i] dengan data[maks]
    AKHIR JIKA
  AKHIR UNTUK
SELESAI

MULAI cariIndex(kunci)
  UNTUK i <- 0 SAMPAI jumlah - 1 DO
    JIKA strcmp(data[i].kode, kunci) == 0 MAKA
      KEMBALIKAN i
    AKHIR JIKA
  AKHIR UNTUK
  KEMBALIKAN -1
SELESAI

```

## 4. Kode Non-Final yang Bisa Dijalankan (Progres Tahap 2)

```c
/* VERSI NON-FINAL (progres tahap 2)
   Belum ada: tambahKantong, Mode Hemat, peringatan, batas aman makan harian.
   Program dimulai dengan 5 data contoh. */
#include <stdio.h>
#include <string.h>

#define MAKS 20

struct Kantong {
    char kode[6];
    char nama[30];
    long alokasi;
    long terpakai;
    long sisa;
};

struct Kantong data[MAKS];
int jumlah = 0;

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

long bacaAngka(char pesan[], long min, long max) {
    long angka;
    int c;
    while (1) {
        printf("%s (%ld-%ld): ", pesan, min, max);
        if (scanf("%ld", &angka) != 1) {
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Harus angka!\n");
        } else if (angka < min || angka > max) {
            printf("Di luar rentang!\n");
        } else {
            return angka;
        }
    }
}

void setKantong(int i, char kode[], char nama[], long alokasi, long terpakai) {
    strcpy(data[i].kode, kode);
    strcpy(data[i].nama, nama);
    data[i].alokasi = alokasi;
    data[i].terpakai = terpakai;
    data[i].sisa = alokasi - terpakai;
}

void isiDataContoh() {
    setKantong(0, "KOS", "Bayar Kos",       750000, 750000);
    setKantong(1, "MKN", "Makan & Harian",  575000, 300000);
    setKantong(2, "TAB", "Tabungan",        230000, 0);
    setKantong(3, "KUL", "Kuliah & Tugas",  172500, 160000);
    setKantong(4, "HIB", "Hiburan",         172500, 50000);
    jumlah = 5;
}

/* 0 = Habis, 1 = Menipis, 2 = Aman */
int statusKantong(struct Kantong k) {
    if (k.sisa == 0) return 0;
    if (k.sisa * 100 < k.alokasi * 20) return 1;
    return 2;
}

void tampilRekap() {
    int i;
    long totalAlokasi = 0, totalTerpakai = 0;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    printf("\n%-3s %-6s %-16s %-10s %-10s %-10s %s\n",
           "No", "Kode", "Nama", "Alokasi", "Terpakai", "Sisa", "Status");
    for (i = 0; i < jumlah; i++) {
        int s = statusKantong(data[i]);
        printf("%-3d %-6s %-16s %-10ld %-10ld %-10ld ",
               i + 1, data[i].kode, data[i].nama,
               data[i].alokasi, data[i].terpakai, data[i].sisa);
        if (s == 0) printf("Habis\n");
        else if (s == 1) printf("Menipis\n");
        else printf("Aman\n");
        totalAlokasi += data[i].alokasi;
        totalTerpakai += data[i].terpakai;
    }
    printf("Total alokasi: %ld | Total terpakai: %ld\n", totalAlokasi, totalTerpakai);
}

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
    scanf("%5s", kunci);
    i = cariIndex(kunci);
    if (i == -1) printf("Kantong tidak ditemukan.\n");
    else printf("%s | %s | Alokasi %ld | Terpakai %ld | Sisa %ld\n",
                data[i].kode, data[i].nama,
                data[i].alokasi, data[i].terpakai, data[i].sisa);
}

/* TODO: belum diisi pada versi ini */
void tambahKantong() { }

/* Versi awal: hanya satu mode pembagian (belum ada Mode Hemat) */
void alokasiOtomatis() {
    long pemasukan, biayaKos, sisaBersih;
    long makan, tabungan, kuliah, hiburan;

    pemasukan = bacaAngka("Total pemasukan", 1, 1000000000L);
    biayaKos = bacaAngka("Pengeluaran tetap", 0, pemasukan);

    sisaBersih = pemasukan - biayaKos;
    makan = sisaBersih * 50 / 100;
    tabungan = sisaBersih * 20 / 100;
    kuliah = sisaBersih * 15 / 100;
    hiburan = sisaBersih - makan - tabungan - kuliah;

    setKantong(0, "KOS", "Bayar Kos", biayaKos, biayaKos);
    setKantong(1, "MKN", "Makan & Harian", makan, 0);
    setKantong(2, "TAB", "Tabungan", tabungan, 0);
    setKantong(3, "KUL", "Kuliah & Tugas", kuliah, 0);
    setKantong(4, "HIB", "Hiburan", hiburan, 0);
    jumlah = 5;

    printf("Alokasi selesai. Sisa bersih: %ld\n", sisaBersih);
}

/* Versi awal: belum ada peringatan Menipis/Habis */
void catatPengeluaran() {
    char kode[6];
    long nominal;
    int idx;

    if (jumlah == 0) {
        printf("Belum ada kantong.\n");
        return;
    }

    printf("Kode kantong: ");
    scanf("%5s", kode);
    idx = cariIndex(kode);
    if (idx == -1) {
        printf("Kantong tidak ditemukan.\n");
        return;
    }

    nominal = bacaAngka("Nominal pengeluaran", 1, 1000000000L);
    if (nominal > data[idx].sisa) {
        printf("Pengeluaran melebihi sisa kantong (%ld).\n", data[idx].sisa);
        return;
    }

    data[idx].terpakai += nominal;
    data[idx].sisa -= nominal;
    printf("Pengeluaran dicatat. Sisa kantong %s: %ld\n",
           data[idx].kode, data[idx].sisa);
}

int main() {
    int pilihan;
    isiDataContoh();
    do {
        tampilMenu();
        pilihan = (int) bacaAngka("Pilih", 0, 7);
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

* **Kendala:** 
* **Upaya Perbaikan:** 