# Laporan Akhir KosPocket
**Sistem Alokasi Otomatis & Manajemen Keuangan Mahasiswa**

## 1. Analisis Masalah
Pengguna yang dituju adalah mahasiswa kos, terutama perantau, yang menerima uang saku atau kiriman bulanan sekaligus dan harus mengatur kebutuhan hidup serta kuliah secara mandiri selama sebulan.

Masalahnya, dana kebutuhan pokok sering tercampur dengan uang jajan dan kebutuhan kuliah yang mendadak, sehingga uang habis sebelum kiriman berikutnya. Cara yang dipakai selama ini adalah mencatat di catatan HP atau tidak mencatat sama sekali. Pencatatan itu sering tidak konsisten karena lupa atau malas, sehingga pengguna baru sadar uangnya habis ketika sudah terlambat.

## 2. Bukti Empathize
Bukti diperoleh dari wawancara singkat dengan satu teman kelas (anonim, mahasiswa kos) dan refleksi pengalaman penulis sendiri.

- **Kapan uang habis:** Teman kelas menyebut rata-rata sekitar tanggal 25-28, tergantung frekuensi pengeluaran bulan itu. Penulis biasanya kehabisan di akhir pekan ketiga.
- **Pengeluaran yang paling bocor:** Teman kelas menyebut jajan dan sesekali kebutuhan perkuliahan. Penulis menyebut jajan, makan, dan kebutuhan perkuliahan.
- **Cara mencatat:** Keduanya mencatat di catatan HP. Penulis mengaku tidak konsisten karena lupa dan kadang malas.
- **Fitur yang dibutuhkan:** Teman kelas ingin ada keterangan uang masuk, pengeluaran per hari, dan tujuan uang yang keluar. Penulis ingin pembagian uang otomatis ke tiap pos di luar kebutuhan tetap seperti uang kos, evaluasi akhir bulan, catatan pemasukan dan pengeluaran, serta peringatan saat pengeluaran berlebihan.

## 3. Solusi dan Batasan
**Solusi:** KosPocket adalah program terminal berbahasa C untuk *auto-budgeting*. Pengguna memasukkan total pemasukan dan satu pengeluaran tetap (misalnya bayar kos). Program menghitung sisa bersih, lalu membaginya otomatis ke empat kantong: Makan & Harian, Tabungan, Kuliah & Tugas, dan Hiburan, ditambah satu kantong untuk pengeluaran tetap itu sendiri. Jika sisa bersih di bawah Rp600.000, program beralih ke *Mode Hemat*. Pengguna dapat mencatat pengeluaran per kantong, menambah kantong baru, mengurutkan kantong, dan mencari kantong berdasarkan kode.

**Informasi yang dihasilkan:**
- Batas aman makan per hari (alokasi Makan dibagi 30).
- Status tiap kantong: Aman, Menipis (sisa kurang dari 20% alokasi), Habis, Tidak aktif (alokasi 0), atau Lunas (kantong kos).
- Total alokasi dan total terpakai.
- Peringatan saat sebuah pengeluaran membuat kantong Menipis atau Habis.

**Batasan:**
- Berjalan di terminal tanpa antarmuka grafis; data hanya di memori dan hilang saat program ditutup.
- Hanya mensimulasikan satu bulan, tanpa riwayat transaksi, pemasukan harian, rekap per pekan, atau evaluasi bulanan.
- Pengeluaran tetap hanya satu nominal, dan persentase pembagian tetap (Normal 50/20/15/15, Hemat 65/20/15/0).
- Alokasi ulang (menu 6) berfungsi sebagai "mulai bulan baru": seluruh kantong ditimpa, termasuk kantong tambahan dan pengeluaran yang sudah dicatat.
- Kantong tambahan dibuat dengan memindahkan dana dari kantong yang ada, dan pengeluaran tidak bisa melebihi sisa kantong.
- Tidak ada fitur edit atau hapus. Pencarian hanya berdasarkan kode kantong dan peka huruf besar/kecil (`kul` tidak sama dengan `KUL`).
- Kode kantong maksimal 5 karakter tanpa spasi, nama maksimal 29 karakter, jumlah kantong maksimal 20, dan input uang maksimal Rp5.000.000 (angka yang realistis untuk uang bulanan mahasiswa).
- Setelah pengurutan, urutan kantong di memori berubah permanen; kantong kos berada di akhir karena sisanya 0.

## 4. Algoritma Program
Alur lengkap ada pada flowchart berikut.

![Flowchart alur utama KosPocket](image/image.png)

- **Setup dan alokasi:** Program meminta pemasukan dan pengeluaran tetap, lalu menghitung sisa bersih = pemasukan - pengeluaran tetap. Jika sisa bersih di bawah Rp600.000, berlaku Mode Hemat (Makan 65%, Tabungan 20%, Kuliah sisanya, Hiburan 0%). Jika tidak, berlaku Mode Normal (Makan 50%, Tabungan 20%, Kuliah 15%, Hiburan sisanya). Hasilnya diisikan ke lima kantong: KOS, MKN, TAB, KUL, dan HIB.
- **Menu berulang:** Setelah setup, pengguna dapat menambah kantong, lalu masuk ke menu `do-while` dengan `switch` yang berjalan sampai memilih 0.
- **Catat pengeluaran:** Program mencari kantong berdasarkan kode, menolak jika kode tidak ada atau nominal melebihi sisa, lalu menambah `terpakai`, mengurangi `sisa`, dan menampilkan peringatan jika status menjadi Menipis atau Habis.
- **Tambah kantong:** Program menolak jika kapasitas penuh atau kode sudah dipakai. Dana kantong baru diambil dari kantong sumber (`alokasi` dan `sisa` sumber dikurangi), sehingga total alokasi tetap sama dengan pemasukan.
- **Validasi input:** Fungsi `bacaAngka` mengulang sampai pengguna memasukkan angka yang berada dalam rentang yang diizinkan.
- **Data kosong:** Rekap, pengurutan, pencarian, catat pengeluaran, dan tambah kantong mengecek `jumlah == 0` dan menampilkan pesan, bukan error.

## 5. Rancangan Data dan Pembagian Fungsi
**Struct dan array:** Entitas utama adalah kantong dana, yaitu wadah uang yang punya jatah, pemakaian, dan sisa. Karena itu cukup satu `struct Kantong` dengan lima atribut: `kode`, `nama`, `alokasi`, `terpakai`, dan `sisa`. Kantong disimpan dalam array of struct `data[MAKS]` berkapasitas 20, dengan variabel `jumlah` sebagai pencacah kantong yang terisi. Satu struct sudah cukup karena pengeluaran langsung memperbarui `terpakai` dan `sisa` pada kantong terkait, sehingga riwayat transaksi tidak perlu disimpan.

**Pembagian fungsi:**

| Fungsi | Tanggung jawab |
|---|---|
| `tampilMenu()` | Menampilkan menu utama (0-7) |
| `buangSisaBaris()` | Membuang sisa karakter di baris input agar input berikutnya tidak kacau |
| `bacaAngka()` | Membaca angka dan memvalidasi tipe serta rentang |
| `setKantong()` | Mengisi satu kantong dan menghitung sisanya |
| `statusKantong()` | Menentukan status kantong |
| `tampilRekap()` | Menampilkan tabel kantong beserta total |
| `selectionSort()` | Mengurutkan kantong berdasarkan sisa, terbesar ke terkecil |
| `cariIndex()` | Linear Search berdasarkan kode; mengembalikan indeks atau -1 |
| `cariKantong()` | Meminta kode lalu menampilkan detail kantong |
| `tambahKantong()` | Membuat kantong baru dari dana kantong sumber |
| `alokasiOtomatis()` | Menghitung sisa bersih, memilih mode, dan membagi dana ke lima kantong |
| `catatPengeluaran()` | Mengurangi saldo kantong dan menampilkan peringatan |
| `main()` | Setup awal dan menu berulang |

## 6. Pemilihan Algoritma Sorting dan Searching
**Selection Sort (sisa terbesar ke terkecil):** Algoritma ini dipilih karena datanya sedikit (maksimal 20 kantong), logikanya mudah dijelaskan, dan jumlah penukarannya sedikit (paling banyak satu per posisi). Manfaatnya, pengguna langsung melihat kantong mana yang paling aman di atas dan mana yang paling kritis di bawah. Kekurangannya, kompleksitasnya O(n²), tetapi untuk 20 data itu hanya sekitar 190 perbandingan sehingga tidak terasa.

**Linear Search (berdasarkan kode):** Algoritma ini memeriksa kantong satu per satu dari awal sampai kode cocok. Linear Search dipilih karena tidak membutuhkan data terurut, padahal urutan kantong berubah setiap kali diurutkan berdasarkan sisa. Binary Search tidak dipilih karena mensyaratkan data terurut berdasarkan kunci yang dicari (kode), sedangkan data diurutkan berdasarkan sisa. Fungsi `cariIndex` juga dipakai ulang oleh `catatPengeluaran` dan `tambahKantong`, sehingga satu algoritma melayani tiga fitur.

## 7. Hasil Pengujian
Pengujian memakai 6 kasus uji yang dijalankan di terminal VS Code, dan seluruhnya berstatus **Berhasil**: alur normal, belum ada data, pencarian ditemukan, pencarian tidak ditemukan, pengurutan dari urutan belum teratur, dan validasi input (pilihan menu salah, huruf, nilai di luar rentang, kode tidak ada, dan pengeluaran melebihi sisa). Tidak ada kasus yang gagal. Dua catatan dari pengujian: pencarian peka huruf besar/kecil, dan pesan "Belum ada data." tercetak dua kali pada menu 3 saat data kosong karena `selectionSort` dan `tampilRekap` sama-sama mengeceknya. Tabel lengkap ada di `pengujian.md`.

## 8. Kesimpulan dan Pengembangan
KosPocket membantu sebagian masalah mahasiswa kos: pembagian uang bulanan tidak perlu dihitung manual, dan pengguna langsung tahu batas aman makan harian serta kantong mana yang menipis atau habis. Hal yang belum ditangani adalah pencatatan pemasukan harian, rekap per hari atau pekan, dan evaluasi akhir bulan, yang sebenarnya diminta oleh responden. Pengembangan berikutnya meliputi penyimpanan data ke file, fitur edit/hapus, riwayat transaksi, serta persentase pembagian yang dapat diatur pengguna.

## Lampiran
- Tabel pengujian lengkap: [pengujian.md](pengujian.md)
- Rancangan dan flowchart: [rancangan.md](rancangan.md)