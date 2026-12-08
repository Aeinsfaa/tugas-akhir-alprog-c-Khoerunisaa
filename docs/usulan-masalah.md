 # Usulan Masalah: KosPocket | Sistem Alokasi Otomatis & Manajemen Keuangan Mahasiswa

## 1. Konteks dan Pengguna
Program ini ditujukan bagi mahasiswa kos (terutama perantau) yang menerima uang saku atau kiriman bulanan sekaligus dan harus mengelola seluruh kebutuhan hidup serta perkuliahan secara mandiri selama satu bulan.

## 2. Masalah dan Cara Saat Ini
Mahasiswa kos sering kesulitan menjaga uang bulanan tetap cukup hingga akhir bulan karena dana kebutuhan pokok tercampur dengan uang jajan dan kebutuhan kuliah mendadak. Selama ini pencatatan dilakukan manual lewat catatan HP atau tidak dicatat sama sekali, sehingga pengguna sering lupa mencatat dan baru sadar uangnya habis sebelum kiriman berikutnya.

## 3. Bukti Empathize
Dilakukan wawancara singkat dengan satu teman kelas (anonim, mahasiswa kos) dan refleksi pengalaman pribadi penulis, dengan hasil sebagai berikut:

- **Waktu Uangnya Habis:** Teman kelas menyebut rata-rata sekitar tanggal 25-28, tergantung frekuensi pengeluaran bulan itu. Penulis biasanya kehabisan di akhir pekan ketiga.
- **Pengeluaran yang paling bocor:** Teman kelas menyebut jajan dan sesekali kebutuhan perkuliahan. Penulis menyebut jajan, makan, dan kebutuhan perkuliahan.
- **Cara mencatat saat ini:** Keduanya mencatat di catatan HP. Penulis mengaku tidak konsisten karena lupa dan kadang malas.
- **Fitur yang dibutuhkan:** Teman kelas ingin ada keterangan uang masuk, pengeluaran per hari, dan keterangan penggunaan uang yang keluar. Penulis ingin pembagian uang otomatis ke tiap pos di luar kebutuhan tetap seperti uang kos, evaluasi di akhir bulan apakah pembagiannya sudah sesuai, catatan pengeluaran dan pemasukan, serta peringatan ketika pengeluaran harian/mingguan sudah berlebihan.

## 4. Solusi dan Manfaat
KosPocket adalah program terminal berbahasa C untuk *auto-budgeting*. Pengguna memasukkan total pemasukan dan satu pengeluaran tetap (misalnya bayar kos), lalu program menghitung sisa bersih dan membaginya otomatis ke empat kantong: Makan & Harian (beserta batas aman per hari), Tabungan, Kuliah & Tugas, dan Hiburan. Jika sisa bersih tipis, program beralih ke *Mode Hemat*. Pengguna dapat mencatat pengeluaran per kantong, dan program menghasilkan rekap berisi total alokasi, total terpakai, serta status tiap kantong (*Aman*, *Menipis*, *Habis*), lengkap dengan peringatan saat sebuah pengeluaran membuat kantong menipis atau habis.

## 5. Batasan
- Berjalan di terminal tanpa antarmuka grafis, data hanya di memori (tanpa penyimpanan file).
- Alokasi ulang menimpa seluruh kantong, termasuk kantong tambahan dan pengeluaran yang sudah dicatat.
- Kantong tambahan dibuat dengan memindahkan dana dari kantong yang ada, bukan otomatis di set dari sistem lagi.
- Persentase pembagian tetap (tidak bisa diubah pengguna), kecuali otomatis saat Mode Hemat.
- Tidak ada fitur edit/hapus transaksi.
- Hanya mensimulasikan satu bulan, tanpa riwayat transaksi, pemasukan harian, rekap per pekan, atau evaluasi bulanan.
- Pencarian hanya berdasarkan kode kantong.

## 6. Rencana Data, Sorting, dan Searching
- **Data:** Satu *array of struct* `Kantong` (kapasitas 20; atribut kode, nama, alokasi, terpakai, sisa). Data contoh: 5 kantong (Kos, Makan, Tabungan, Kuliah, Hiburan) yang dihasilkan dari input setup, sehingga rekap, sorting, dan searching langsung bisa didemonstrasikan.
- **Sorting:** *Selection Sort* mengurutkan kantong dari sisa terbesar ke terkecil, agar pengguna langsung tahu kantong mana yang aman dan mana yang kritis.
- **Searching:** *Linear Search* berdasarkan kode kantong untuk melihat detail dan sisa saldonya.
- **Alasan pemilihan:** Datanya sedikit sehingga efisiensi bukan masalah, kedua algoritma mudah dijelaskan, dan Linear Search tidak mensyaratkan data terurut lebih dulu.