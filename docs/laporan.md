# Laporan Akhir KosPocket
**Sistem Alokasi Otomatis & Manajemen Keuangan Mahasiswa**


## 1. Analisis Masalah (± 1/2 halaman)
<<Konteks: mahasiswa kos menerima uang bulanan sekaligus. Masalah: uang tercampur dan habis sebelum akhir bulan. Cara saat ini: catatan HP yang tidak konsisten. Ambil dari usulan-masalah.md Bagian 1-2, ringkas jadi 1-2 paragraf.>>

## 2. Bukti Empathize (± 1/2 halaman)
<<Ringkasan wawancara satu teman kelas dan pengalaman pribadi: kapan uang habis, sumber kebocoran, cara mencatat, kebutuhan fitur. Tetap pisahkan siapa yang menyebut apa.>>

## 3. Solusi dan Batasan (± 3/4 halaman)
**Solusi:** <<Alokasi otomatis ke kantong, Mode Hemat, catat pengeluaran, peringatan, rekap status, sorting, searching.>>

**Informasi yang dihasilkan:** <<batas aman makan per hari, status Aman/Menipis/Habis/Lunas, total alokasi dan terpakai.>>

**Batasan:** <<salin 6 poin ringkas dari usulan-masalah.md Bagian 5, ditambah detail teknis: kode maks 5 karakter, maks 20 kantong, input uang maks Rp30.000.000, urutan berubah permanen setelah sorting.>>

## 4. Algoritma Program (± 1 halaman)
<<Jelaskan alur dengan kata-kata, bukan menempel kode. Rujuk flowchart: ![Flowchart](flowchart-utama.png)>>
- **Setup dan alokasi:** sisa bersih = pemasukan - pengeluaran tetap; jika di bawah Rp600.000 maka Mode Hemat (65/20/15/0), selain itu Normal (50/20/15/15).
- **Catat pengeluaran:** cari kantong, tolak jika nominal melebihi sisa, kurangi saldo, tampilkan peringatan jika Menipis/Habis.
- **Tambah kantong:** dana dipindahkan dari kantong sumber, total alokasi tetap.
- **Validasi input:** `bacaAngka` mengulang sampai angka valid dan dalam rentang.

## 5. Rancangan Data dan Pembagian Fungsi (± 3/4 halaman)
**Struct dan array:** <<jelaskan `struct Kantong` (5 atribut), `data[MAKS]` berkapasitas 20, dan `jumlah` sebagai pencacah. Kenapa cukup satu struct.>>

**Pembagian fungsi:** tabel ringkas (nama fungsi dan satu kalimat tanggung jawab). Cukup 13 baris dari rancangan.md, tanpa kode.

## 6. Pemilihan Algoritma Sorting dan Searching (± 1/2 halaman)
**Selection Sort (sisa terbesar ke terkecil):** <<alasan: data sedikit (maks 20), logikanya mudah dijelaskan, jumlah penukaran sedikit. Manfaat: pengguna langsung tahu kantong mana yang paling aman dan paling kritis. Kekurangan: O(n²), tidak masalah untuk 20 data.>>

**Linear Search (berdasarkan kode):** <<alasan: tidak butuh data terurut, sedangkan sorting mengubah urutan data. Binary search tidak dipilih karena data harus terurut berdasarkan kode, padahal diurutkan berdasarkan sisa. Dipakai juga di catatPengeluaran dan tambahKantong.>>

## 7. Hasil Pengujian (± 1/4 halaman)
<<Ringkas: jumlah kasus uji, berapa berhasil, kegagalan jika ada. Tabel lengkap tetap di pengujian.md.>>

## 8. Kesimpulan dan Pengembangan (± 1/4 halaman)
<<2-3 kalimat: apakah masalah terbantu, apa yang belum, dan pengembangan (penyimpanan file, edit/hapus, riwayat transaksi).>>

## Lampiran
- Tabel pengujian lengkap: [pengujian.md](pengujian.md)
- Rancangan dan flowchart: [rancangan.md](rancangan.md)