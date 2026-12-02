 # Usulan Masalah: KosPocket | Sistem Alokasi Otomatis & Manajemen Keuangan Mahasiswa

## 1. Konteks dan Pengguna
Program ini ditujukan bagi mahasiswa kos (terutama perantau) yang menerima uang saku atau kiriman bulanan sekaligus dan harus mengelola seluruh kebutuhan hidup serta perkuliahan secara mandiri selama satu bulan.

## 2. Masalah dan Cara Saat Ini
Mahasiswa kos sering kesulitan menjaga uang bulanan tetap cukup hingga akhir bulan karena dana kebutuhan pokok tercampur dengan uang jajan dan kebutuhan kuliah mendadak. Selama ini pencatatan dilakukan manual lewat catatan HP atau tidak dicatat sama sekali, sehingga pengguna sering lupa mencatat dan baru sadar uangnya habis sebelum kiriman berikutnya.

## 3. Bukti Empathize
Wawancara singkat dilakukan dengan satu teman kelas (anonim, mahasiswa kos) disertai refleksi pengalaman pribadi penulis. Uang bulanan teman kelas umumnya habis sekitar tanggal 25–28, sedangkan dana penulis biasanya sudah menipis pada akhir pekan ketiga. Keduanya menyebut jajan dan kebutuhan kuliah sebagai sumber kebocoran utama, dan sama-sama mencatat di catatan HP meski pada pengalaman penulis pencatatannya sering terlewat karena lupa atau malas. Teman kelas membutuhkan keterangan uang masuk, pengeluaran per hari, dan tujuan penggunaan dana keluar. Sementara itu, penulis membutuhkan pembagian dana otomatis di luar pos tetap seperti uang kos, pencatatan pemasukan dan pengeluaran, peringatan saat pengeluaran harian atau mingguan melewati batas, serta evaluasi di akhir bulan.

## 4. Solusi dan Manfaat
KosPocket adalah program terminal berbahasa C untuk *auto-budgeting*. Pengguna memasukkan total pemasukan dan pos wajib (misalnya bayar kos), lalu program menghitung sisa uang dan membaginya ke empat kantong: Makan & Harian (beserta batas aman per hari), Tabungan & Dana Darurat, Kebutuhan Kuliah, dan Hiburan. Jika sisa dana tipis, program beralih ke *Mode Hemat*. Pengguna juga dapat mencatat transaksi pengeluaran, dan program menghasilkan rekap berisi persentase, total terpakai, serta status tiap kantong (*Aman*, *Menipis*, *Habis*).

## 5. Batasan
- Berjalan di terminal tanpa antarmuka grafis.
- Data hanya tersimpan di memori selama program berjalan (tidak ada penyimpanan ke file).
- Hanya mensimulasikan satu bulan; tidak mendukung riwayat beberapa bulan.
- Persentase pembagian tetap (tidak bisa diubah pengguna), kecuali otomatis saat Mode Hemat.
- Tidak ada fitur edit/hapus transaksi.
- Pemasukan hanya diinput sekali di awal; tidak mencatat pemasukan harian.

## 6. Rencana Data, Sorting, dan Searching
- **Data:** Dua *array of struct*: `Kantong` (kapasitas 20; atribut kode, nama, alokasi, terpakai, sisa) dan `Transaksi` (kapasitas 50; atribut nomor, kode kantong, keterangan, nominal). Data contoh: 4 kantong otomatis dan 5 transaksi contoh agar rekap, sorting, dan searching bisa langsung didemonstrasikan.
- **Sorting:** *Selection Sort* mengurutkan kantong dari sisa saldo terbesar ke terkecil, agar pengguna langsung tahu kantong mana yang aman dan mana yang kritis.
- **Searching:** *Linear Search* mencari kantong berdasarkan kode atau nama untuk melihat detail dan sisa saldonya.
- **Alasan pemilihan:** Datanya sedikit sehingga efisiensi bukan masalah, kedua algoritma mudah dijelaskan, dan Linear Search tidak mensyaratkan data terurut lebih dulu.
