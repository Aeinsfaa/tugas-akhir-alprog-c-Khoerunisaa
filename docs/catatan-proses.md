# Catatan Proses KosPocket


## Tahap 1 (Persiapan dan Usulan Masalah)
- **Tanggal:** 2 Desember 2026
- **Pekerjaan:** Menentukan ide KosPocket, yaitu program auto-budgeting untuk mahasiswa kos. Menyiapkan lingkungan kerja: compiler gcc, VS Code, dan repositori GitHub publik beserta struktur foldernya. Mewawancarai satu teman kelas dan merefleksikan pengalaman sendiri dengan 4 pertanyaan: uang biasanya habis tanggal berapa, pengeluaran yang paling bocor, cara mencatat, dan fitur yang dibutuhkan. Hasilnya ditulis per responden agar jelas siapa yang menyebut kebutuhan apa, lalu mulai menyusun dan menulis usulan masalahnya.

## Tahap 2 (Rancangan dan Progres Kode)

### Rancangan
- **Tanggal:** 3 Desember 2026 sampai 4 Desember 2026
- **Pekerjaan:** Menyusun rancangan struct, daftar fungsi, dan alur program. Menyederhanakan rancangan dari menggunakan 2 struct, menjadi satu struct 'kantong'. Lalu juga mulai menentukan fungsi yang dipakai, yaitu sekitar 9 fungsi, dan mengatur fitur inti. Pos kos dijadikan kantong tersendiri supaya tersedia 5 data contoh, pencarian dibatasi berdasarkan kode kantong, dan fitur yang tidak dikerjakan dimasukkan ke bagian batasan. Alur program awalnya ditulis sebagai pseudocode, lalu diganti dengan flowchart yang dibuat sendiri di draw.io. Flowchart utama sudah mencakup seluruh alur termasuk sorting dan searching.

### Progres Kode
- **Tanggal:** 4 Desember 2026 sampai 6 Desember 2026
- **Pekerjaan:** Menjalankan prototipe awal di OneCompiler yang berisi setup alokasi otomatis, catat pengeluaran, dan tampil rekap (kode non-final ada di `rancangan.md` Bagian 4). Setelah prototipe berjalan, fitur ditambahkan bertahap: menu lengkap, validasi input, Selection Sort, Linear Search, tambah kantong, peringatan Menipis/Habis, dan batas aman makan per hari. Kodenya direvisi sekitar 3-5 kali karena ada bagian yang terasa belum pas.

## Tahap 3 (Penyelesaian Akhir)
- **Tanggal:** 6 Desember 2026 sampai 9 Desember 2026
- **Pekerjaan:** Melengkapi kode final, yaitu penyelesaian setup anggaran, Mode Hemat, tambah kantong, peringatan Menipis/Habis, dan batas aman makan per hari.  Ditemukan bahwa alokasi ulang (menu 6) menghapus kantong tambahan; ini diputuskan tetap sebagai batasan karena menu 6 berfungsi sebagai "mulai bulan baru". Batas input uang diturunkan dari Rp30.000.000 menjadi Rp5.000.000 karena lebih realistis untuk uang bulanan mahasiswa. Setelah itu melengkapi penyusunan rancangan, mengisi laporan pengujian, mengisi catatan progres, mencatat penggunaan ai, dan menyusun laporan akhir.