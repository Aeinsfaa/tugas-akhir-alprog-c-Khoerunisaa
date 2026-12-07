# Penggunaan AI


## Pernyataan
# Penggunaan AI
Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah menemukan ide topik, menjelaskan kode yang dibutuhkan untuk menyelesaikan masalah serta membantu saya memahami alur logika dan fungsinya, membantu menuliskan draf kode (kerangka program dan kode final), serta merevisi bagian kode yang bermasalah.  Bagian yang terpengaruh adalah rancangan (struct, tampilan menu, dan daftar fungsi), kode `src/main.c` dan versi non-final `src/non-final/main_v1.c`. kontribusi saya adalah memilih masalah, mewawancarai teman kelas dan merefleksikan pengalaman sendiri (bukti empathize), menentukan jumlah dan daftar fungsi yang diperlukan beserta tampilan menunya, menyusun sendiri fungsi-fungsi dan `int main` dengan bantuan AI serta mengarahkan perubahan detail kode (seperti penggunaan tipe data `int`), memutuskan fitur yang dipertahankan dan dibuang, membuat flowchart sendiri di draw.io, menjalankan dan menguji program, menemukan bug total alokasi, dan menentukan batasan dan batas input uang. Cara saya memeriksa hasilnya adalah menjalankan program di terminal VS Code, membaca output di layar, membandingkannya dengan perhitungan manual, meninjau alur fungsi dan `int main`, serta mencatat hasilnya di `pengujian.md`.

## Interaksi 1: Menyederhanakan rancangan
- **Permintaan:** Saya menyampaikan bahwa rancangan program terlalu rumit untuk materi yang baru saya pelajari (konsep dasar, kondisional, perulangan, array, fungsi), lalu meminta gambaran program yang lebih sederhana.
- **Ringkasan keluaran AI:** AI mengusulkan satu `struct Kantong` (menggantikan dua struct), sekitar 9 fungsi, 5 kantong contoh (pos kos jadi kantong sendiri), pencarian hanya berdasarkan kode, serta kerangka `main.c` dengan beberapa fungsi sengaja dikosongkan.
- **Diterima/diubah/ditolak:** Diterima: satu struct, pengurangan fitur, dan pencarian berdasarkan kode. Fitur yang dibuang (struct Transaksi, rekap per pekan, evaluasi bulanan) saya masukkan ke batasan. Diubah: pseudocode yang disarankan saya ganti dengan flowchart buatan saya sendiri di draw.io. Ditolak: flowchart tambahan untuk sorting dan searching, karena flowchart utama sudah mencakup semuanya.
- **Cara memeriksa:** Kerangka kode saya jalankan di OneCompiler untuk melihat menu, rekap, sorting, dan searching berjalan, lalu saya cocokkan fitur yang tersisa dengan tabel persyaratan teknis di dokumen tugas.

## Interaksi 2: Memperbaiki bug total alokasi
- **Permintaan:** Saya melaporkan bahwa setelah menambah kantong baru dengan pemasukan Rp2.000.000, total alokasi di rekap menjadi Rp2.030.000, yaitu uang seolah bertambah sendiri.
- **Ringkasan keluaran AI:** AI menjelaskan penyebabnya (`tambahKantong()` mengisi alokasi bebas tanpa mengambil dana dari kantong lain) dan mengusulkan agar kantong baru dibuat dengan memindahkan dana dari kantong sumber.
- **Diterima/diubah/ditolak:** Diterima: perbaikan `tambahKantong()` dengan kantong sumber. Saya memutuskan sendiri bahwa alokasi ulang (menu 6) yang menimpa semua kantong tambahan tidak diperbaiki, melainkan dicatat sebagai batasan ("mulai bulan baru").
- **Cara memeriksa:** Saya mengulang input yang sama (pemasukan 2.000.000, kos 500.000, kantong KK diambil dari TAB sebesar 30.000) dan memastikan total alokasi tetap Rp2.000.000. Hasilnya juga saya cek lagi setelah memilih menu 6.

## Interaksi 3: Menyusun kode final dan pengujian
- **Permintaan:** Saya meminta kode final yang lengkap (Mode Hemat, peringatan Menipis/Habis, batas aman makan per hari, validasi input) serta arahan pengujian untuk 6 kasus uji.
- **Ringkasan keluaran AI:** AI menulis kode final `main.c` lengkap dengan validasi input (`bacaAngka`, `buangSisaBaris`) dan skenario input beserta hasil yang diharapkan untuk tiap kasus uji.
- **Diterima/diubah/ditolak:** Diterima: struktur kode dan skenario uji. Diubah: batas input uang saya turunkan dari Rp30.000.000 menjadi Rp5.000.000 karena lebih realistis untuk uang bulanan mahasiswa, dan tipe data `long` saya ganti `int`. Pengujian saya pindahkan dari OneCompiler ke terminal VS Code setelah muncul "Execution timed out" karena input habis.
- **Cara memeriksa:** Saya menjalankan 6 kasus uji satu per satu dari awal, menyalin hasil aktual dari layar, lalu membandingkannya dengan hasil yang diharapkan. Semuanya berhasil dan dicatat di `pengujian.md`.

## Catatan kejujuran
Versi non-final (`src/non-final/main_v1.c`) disusun dari kode yang sudah berjalan dengan fitur akhir dikurangi, sehingga bukan snapshot yang disimpan saat tahap 2 berlangsung. Tidak ada kode dari mahasiswa lain yang saya salin. <<Ubah kalimat ini kalau ada kode dari teman atau situs yang kamu pakai.>>

## Sumber belajar lain
Materi kuliah, penjelasan teman saat forum belajar, dan situs belajar berikut:
- [Petani Kode: C Struct](https://www.petanikode.com/c-struct/): dipakai untuk memahami `struct Kantong` dan array of struct.
- [Petani Kode: Fungsi di C](https://www.petanikode.com/c-fungsi/): dipakai untuk memahami pembuatan dan pemanggilan fungsi.
- [Petani Kode: Input dan Output di C](https://www.petanikode.com/c-input-output/): dipakai untuk memahami `printf` dan `scanf`.
- [Petani Kode: File di C](https://www.petanikode.com/c-file/): dibaca sebagai bahan belajar, tetapi program ini tidak memakai penyimpanan file (opsional dan masuk batasan).
- [BuildWithAngga: Pseudocode untuk Pemula](https://buildwithangga.com/tips/pseudocode-untuk-pemula-cara-menulis-algoritma-sebelum-coding): dipakai untuk memahami penulisan algoritma sebelum akhirnya saya memilih flowchart.