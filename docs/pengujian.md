# Pengujian Program: KosPocket


## 1. Ringkasan Hasil Kompilasi
Program berhasil dikompilasi menggunakan perintah `gcc -Wall -Wextra src/main.c -o kospocket` tanpa pesan *error* maupun *warning*.

## 2. Tabel Kasus Uji

**Data simulasi dasar:** pemasukan 2.000.000 dan pengeluaran tetap 750.000 (sisa bersih 1.250.000, mode normal).

| No | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|---|---|---|---|---|---|
| 1 | **Alur normal.** Setup data simulasi dasar, tanpa tambah kantong, menu 1 (MKN, 100000), menu 2, menu 0 | Mode normal; batas aman makan 20833; alokasi KOS 750000, MKN 625000, TAB 250000, KUL 187500, HIB 187500; sisa MKN 525000; total terpakai 850000; keluar dengan pesan TERIMA KASIH! | Sesuai harapan: mode normal, batas makan 20833, alokasi sesuai, sisa MKN 525000, total terpakai 850000, keluar dengan TERIMA KASIH! | Berhasil | |
| 2 | **Belum ada data.** Setup, menu 7, lalu menu 2, 3, 4, 1, 5 | Menu 2, 3, 4 menampilkan "Belum ada data."; menu 5 menampilkan pesan belum ada kantong sumber dana; tanpa crash | Menu 2, 3, 4 menampilkan "Belum ada data." (menu 3 mencetak dua kali); menu 5 menampilkan "Belum ada kantong sumber dana. Lakukan alokasi ulang (menu 6)."; tidak crash | Berhasil | Menu 3 mencetak pesan dua kali karena `selectionSort` dan `tampilRekap` sama-sama mengeceknya |
| 3 | **Pencarian ditemukan.** Setup, menu 4, kode `KUL` | Tampil detail Kuliah & Tugas: alokasi 187500, terpakai 0, sisa 187500 | `KUL \| Kuliah & Tugas \| Alokasi 187500 \| Terpakai 0 \| Sisa 187500` | Berhasil | |
| 4 | **Pencarian tidak ditemukan.** Setup, menu 4, kode `kul` | "Kantong tidak ditemukan." | `kul`: "Kantong tidak ditemukan." | Berhasil | Pencarian peka huruf besar/kecil (batasan yang diketahui) |
| 5 | **Pengurutan dari urutan belum teratur.** Setup, menu 1 (MKN, 500000), menu 1 (HIB, 10000), menu 2, menu 3 | Sebelum: KOS, MKN, TAB, KUL, HIB. Sesudah (sisa terbesar ke terkecil): TAB 250000, KUL 187500, HIB 177500, MKN 125000, KOS 0 | Sebelum: urutan KOS, MKN, TAB, KUL, HIB. Sesudah: TAB 250000, KUL 187500, HIB 177500, MKN 125000, KOS 0 | Berhasil | Sisa MKN 125000 tepat 20% alokasi, jadi belum berstatus Menipis |
| 6 | **Validasi input.** Pemasukan 60000000, abc, lalu 2000000; pengeluaran tetap 3000000, lalu 750000; tambah kantong 0; menu 9, xyz; menu 1 dengan kode zzz; menu 1 dengan kode MKN, nominal 0, -5, 999999 | Di luar rentang / Harus angka / Kantong tidak ditemukan / Pengeluaran melebihi sisa kantong (625000) | "Di luar rentang!" untuk 60000000, 3000000, 9, 0, dan -5; "Harus angka!" untuk abc dan xyz; "Kantong tidak ditemukan." untuk zzz; "Pengeluaran melebihi sisa kantong (625000)." untuk 999999 | Berhasil | Program kembali ke menu, saldo tidak berubah |

## 3. Kesimpulan Pengujian

Pengujian dilakukan terhadap 6 kasus uji, dan seluruhnya berstatus **Berhasil** sesuai hasil yang diharapkan. Kasus-kasus tersebut mencakup alur normal dengan masukan valid, kondisi belum ada data, pencarian yang ditemukan dan tidak ditemukan, pengurutan dari urutan awal yang belum teratur, serta validasi input.

Dari hasil pengujian dapat disimpulkan bahwa:
- Alokasi otomatis menghitung pembagian dana dan batas aman makan per hari dengan benar, dan pencatatan pengeluaran memperbarui saldo serta total terpakai dengan tepat.
- Selection Sort mengurutkan kantong dari sisa terbesar ke terkecil dengan benar, dan Linear Search menemukan kantong berdasarkan kode.
- Validasi input bekerja pada pilihan menu di luar rentang, input huruf, pemasukan dan pengeluaran tetap di luar rentang, kode kantong tidak ada, nominal nol atau negatif, serta pengeluaran yang melebihi sisa kantong. Program menolak masukan tersebut tanpa crash dan tanpa mengubah saldo.
- Kondisi data kosong ditangani dengan pesan yang sesuai, sehingga program tidak error.

**Kegagalan:** tidak ditemukan kasus yang gagal dari 6 kasus uji.
