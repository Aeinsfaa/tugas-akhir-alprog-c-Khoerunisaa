# Rancangan Program: KosPocket

## 1. Flowchart

![Flowchart alur utama KosPocket](./image/image.png)

## 2. Rancangan Struct dan Data

Entitas utama masalah ini adalah **kantong dana**, yaitu wadah uang yang punya jatah (alokasi), pemakaian (terpakai), dan sisa. Data disimpan dalam *array of struct* berkapasitas `MAKS = 20` dengan pencacah `jumlah` (awalnya 0).

```c
#define MAKS 20
#define BATAS_HEMAT 600000  
#define MAKS_UANG 3000000

struct Kantong {
    char kode[6];    
    char nama[30];   
    int alokasi;     
    int terpakai; 
    int sisa;        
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
Versi ini adalah prototipe awal yang sudah bisa dijalankan. Fitur yang sudah ada: setup alokasi otomatis (satu skema pembagian), catat pengeluaran, dan tampil rekap. Fitur yang belum ada: validasi input, Selection Sort, Linear Search sebagai fungsi terpisah, tambah kantong, Mode Hemat sudah ada tetapi belum ada peringatan Menipis/Habis, batas aman makan per hari, dan menu lengkap.

```c
#include <stdio.h>
#include <string.h>

#define MAKS 20
#define BATAS_HEMAT 600000

struct Kantong {
    char kode[6];
    char nama[30];
    int alokasi;
    int terpakai;
    int sisa;
};

struct Kantong data[MAKS];
int jumlah = 0;

void setKantong(int i, char kode[], char nama[], int alokasi, int terpakai) {
    strcpy(data[i].kode, kode);
    strcpy(data[i].nama, nama);
    data[i].alokasi = alokasi;
    data[i].terpakai = terpakai;
    data[i].sisa = alokasi - terpakai;
}

void alokasiOtomatis() {
    int pemasukan, biayaKos, sisaBersih;
    int makan, tabungan, kuliah, hiburan;

    printf("Total pemasukan: ");
    scanf("%d", &pemasukan);
    printf("Pengeluaran tetap (bayar kos): ");
    scanf("%d", &biayaKos);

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
        printf("Mode Normal aktif.\n");
    }

    setKantong(0, "KOS", "Bayar Kos", biayaKos, biayaKos);
    setKantong(1, "MKN", "Makan & Harian", makan, 0);
    setKantong(2, "TAB", "Tabungan", tabungan, 0);
    setKantong(3, "KUL", "Kuliah & Tugas", kuliah, 0);
    setKantong(4, "HIB", "Hiburan", hiburan, 0);
    jumlah = 5;

    printf("Alokasi selesai. Sisa bersih: %d\n", sisaBersih);
}

void tampilRekap() {
    int i;
    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    printf("\n%-3s %-6s %-16s %-10s %-10s %-10s\n",
           "No", "Kode", "Nama", "Alokasi", "Terpakai", "Sisa");
    for (i = 0; i < jumlah; i++) {
        printf("%-3d %-6s %-16s %-10d %-10d %-10d\n",
               i + 1, data[i].kode, data[i].nama,
               data[i].alokasi, data[i].terpakai, data[i].sisa);
    }
}

void catatPengeluaran() {
    char kode[6];
    int nominal, i, ketemu = -1;

    printf("Kode kantong: ");
    scanf("%5s", kode);

    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].kode, kode) == 0) {
            ketemu = i;
            break;
        }
    }

    if (ketemu == -1) {
        printf("Kantong tidak ditemukan.\n");
        return;
    }

    printf("Nominal pengeluaran: ");
    scanf("%d", &nominal);

    if (nominal > data[ketemu].sisa) {
        printf("Pengeluaran melebihi sisa kantong.\n");
        return;
    }

    data[ketemu].terpakai += nominal;
    data[ketemu].sisa -= nominal;
    printf("Pengeluaran dicatat. Sisa kantong %s: %d\n",
           data[ketemu].kode, data[ketemu].sisa);
}

int main() {
    int pilihan;

    printf("=== SETUP ANGGARAN BULANAN (PROTOTIPE) ===\n");
    alokasiOtomatis();

    do {
        printf("\n=== KOSPOCKET (VERSI AWAL) ===\n");
        printf("1. Catat pengeluaran\n");
        printf("2. Tampilkan rekap kantong\n");
        printf("0. Keluar\n");
        printf("Pilih: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1: catatPengeluaran(); break;
            case 2: tampilRekap(); break;
        }
    } while (pilihan != 0);

    printf("SELESAI\n");
    return 0;
}

```


## 5. Kendala dan Upaya Perbaikan

## 5. Kendala dan Upaya Perbaikan

**Kendala:** Selama proses pengerjaan dan pengujian program KosPocket, sempat muncul kendala berupa infinite loop saat pembacaan input berlangsung. Kondisi ini terjadi ketika input yang dimasukkan tidak sesuai dengan format yang diminta (misalnya mengetik huruf saat diminta angka) atau ketika aliran input berakhir/mencapai EOF, sehingga perulangan pembacaan input terus berputar tanpa berhenti dan program tidak dapat melanjutkan ke tahap berikutnya secara normal.
**Upaya perbaikan:**  Untuk mengatasi masalah tersebut, aku meminta ai untuk mengoreksi dan menjelaskan apa yang kurang dari kodenya. Dari proses koreksi tersebut, ditemukan bahwa penyebabnya berkaitan dengan sisa karakter di buffer stdin yang tidak ikut dibersihkan ketika scanf gagal membaca angka, serta penanganan kondisi akhir input (EOF) yang perlu dipastikan agar loop tidak terus berputar saat input sudah habis. Setelah penyebabnya ditemukan, fungsi buangSisaBaris() diperkuat dengan kondisi berhenti sampai karakter newline ('\n') atau EOF dan dipanggil pada alur validasi input, dilengkapi dengan pengecekan feof(stdin) pada fungsi bacaAngka() agar program dapat menangani input yang habis secara aman. Hasil perbaikan ini kemudian diperiksa kembali dengan menjalankan program langsung di terminal VS Code dan menguji berbagai skenario input untuk memastikan infinite loop tidak lagi terjadi.