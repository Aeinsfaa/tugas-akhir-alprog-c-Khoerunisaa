# KosPocket: Sistem Alokasi Otomatis & Manajemen Keuangan Mahasiswa

**Nama       :** Khoerunnisaa Shofaa Dzakiyyah

**Kelas      :** MKB 1A

**Mata kuliah:** Algoritma dan Pemrograman C, Tugas Akhir Individu

## Video Presentasi
[Link Drive Video Presentasi](https://drive.google.com/file/d/1lXyFDwmlySK_4y2pLCym0P0AVxL1-IIy/view?usp=sharing)

## Ringkasan
- **Masalah:** Mahasiswa kos menerima uang bulanan sekaligus. Dana kebutuhan pokok tercampur dengan jajan dan kebutuhan kuliah, sehingga uang habis sebelum akhir bulan, dan pencatatan di HP sering tidak konsisten.
- **Calon pengguna:** Mahasiswa kos, terutama perantau.
- **Solusi:** Program terminal berbahasa C yang menghitung sisa bersih (pemasukan dikurangi pengeluaran tetap), membaginya otomatis ke kantong dana (Makan & Harian, Tabungan, Kuliah & Tugas, Hiburan), beralih ke Mode Hemat jika sisa bersih di bawah Rp600.000, mencatat pengeluaran, dan menampilkan status tiap kantong.
- **Batasan:** Data hanya di memori, hanya satu bulan, tanpa riwayat transaksi, tanpa edit/hapus.

## Fitur
1. Setup anggaran otomatis (Mode Normal 50/20/15/15, Mode Hemat 65/20/15/0) dan batas aman makan per hari.
2. Catat pengeluaran per kantong, dengan peringatan jika kantong Menipis/Habis.
3. Tampilkan rekap (alokasi, terpakai, sisa, status, total).
4. Urutkan kantong berdasarkan sisa terbesar (Selection Sort).
5. Cari kantong berdasarkan kode (Linear Search).
6. Tambah kantong baru dengan memindahkan dana dari kantong yang ada.
7. Alokasi ulang dari pemasukan baru dan kosongkan data.
8. Validasi input: pilihan menu salah, huruf, nilai di luar rentang, data kosong, kapasitas penuh, kode kembar, pengeluaran melebihi sisa.

## Pemetaan Konsep (semua di `src/main.c`)

| Konsep | Lokasi |
|---|---|
| Array of struct | `struct Kantong` dan `struct Kantong data[MAKS]` (kapasitas 20), pencacah `jumlah` |
| Fungsi buatan sendiri (12 di luar `main`) | `tampilMenu`, `buangSisaBaris`, `bacaAngka`, `setKantong`, `statusKantong`, `tampilRekap`, `selectionSort`, `cariIndex`, `cariKantong`, `tambahKantong`, `alokasiOtomatis`, `catatPengeluaran` (dan `main`) |
| Sorting | `selectionSort()` (sisa terbesar ke terkecil) |
| Searching | `cariIndex()` (Linear Search berdasarkan kode), dipakai oleh `cariKantong`, `catatPengeluaran`, `tambahKantong` |
| Percabangan dan perulangan | `do-while` + `switch` di `main`, `if` di semua fungsi, `for` di rekap, sorting, dan searching |
| Validasi | `bacaAngka()` dan pengecekan `jumlah == 0`, `jumlah >= MAKS` |

## Cara Menjalankan
**Lingkungan pengujian:** Windows 11, gcc 16.2.0 (MSYS2), terminal VS Code.

```
gcc -Wall -Wextra src/main.c -o kospocket
./kospocket        # di Windows: .\kospocket
```

**Contoh penggunaan** (data simulasi):

| Langkah | Input |
|---|---|
| Total pemasukan | `2000000` |
| Pengeluaran tetap | `750000` |
| Tambah kantong baru? | `0` |
| Menu 1 (catat pengeluaran), kode | `MKN`, nominal `100000` |
| Menu 2 (rekap), lalu menu 3 (urutkan), menu 4 (cari kode `KUL`) | |
| Keluar | `0` |

Hasil awal: Kos 750.000, Makan 625.000, Tabungan 250.000, Kuliah 187.500, Hiburan 187.500, batas aman makan per hari 20.833.

## Dokumen
- [Usulan masalah](docs/usulan-masalah.md)
- [Rancangan](docs/rancangan.md)
- [Laporan](docs/laporan.md)
- [Pengujian](docs/pengujian.md)
- [Catatan proses](docs/catatan-proses.md)
- [Penggunaan AI](docs/penggunaan-ai.md)

## Keterbatasan
- Data hanya di memori dan hilang saat program ditutup (tanpa penyimpanan file).
- Hanya satu bulan, tanpa riwayat transaksi, pemasukan harian, rekap per pekan, atau evaluasi bulanan.
- Pengeluaran tetap hanya satu nominal; persentase pembagian tetap.
- Alokasi ulang (menu 6) menimpa semua kantong, termasuk kantong tambahan dan pengeluaran yang sudah dicatat.
- Pencarian hanya berdasarkan kode dan peka huruf besar/kecil (`kul` tidak sama dengan `KUL`).
- Kode kantong maksimal 5 karakter tanpa spasi, nama maksimal 29 karakter, maksimal 20 kantong, input uang maksimal Rp5.000.000.
- Pengurutan mengubah urutan kantong di memori secara permanen.
- Pada menu 3 saat data kosong, pesan "Belum ada data." tercetak dua kali.

## Sumber dan Penggunaan AI
- Sumber belajar: materi kuliah, penjelasan teman saat forum belajar, [Petani Kode](https://www.petanikode.com/c-struct/), dan [BuildWithAngga](https://buildwithangga.com/tips/pseudocode-untuk-pemula-cara-menulis-algoritma-sebelum-coding). Rincian lengkap di [penggunaan-ai.md](docs/penggunaan-ai.md).
- Saya menggunakan AI sebagai bantuan belajar dan penulisan draf. Pernyataan lengkap ada di `docs/penggunaan-ai.md`.