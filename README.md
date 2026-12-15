# TUBES-STUKDAT
# Cooking Fever Console Simulation (C++)

Proyek Tugas Besar mata kuliah **Struktur Data** berbasis aplikasi konsol C++ yang mensimulasikan alur antrean pelanggan berbasis waktu nyata (`std::chrono`) serta pencatatan pesanan bertingkat (`MultiList`) tanpa menggunakan *container* STL siap pakai untuk struktur data utamanya.

## Struktur Data yang Digunakan

1. **Struktur Data Linier — `Queue` (`CustomerNode`, `Queue`)**
   - Mengelola antrean pelanggan dengan prinsip **FIFO (First-In, First-Out)** menggunakan *pointer* `head` dan `tail`.
   - Mencatat `waktuKedatangan` tiap pelanggan menggunakan `std::chrono::steady_clock` untuk menghitung durasi tunggu dan sisa waktu dalam detik.
   - Menghapus pelanggan yang melewati batas waktu tunggu (`batasWaktu`) secara otomatis melalui `removeExpiredCustomer()`.

2. **Struktur Data Nonlinier — `MultiList` (`CustomerOrderNode` → `OrderNode` → `ItemNode`)**
   - Mengorganisasi data pelanggan beserta daftar pesanan (`OrderNode`) dan rincian item makanan/minuman (`ItemNode`) secara bertingkat.
   - Mendukung pembuatan order baru, penambahan item (termasuk mengakumulasi jumlah jika `idMenu` yang sama ditambahkan pada order yang sama), pembaruan status order (`Menunggu`, `Sedang Dimasak`, `Selesai`), serta penelusuran dan pembersihan memori berlapis lewat `destroyMultiList()`.

## Fitur Utama

- **Manajemen Antrean Berbasis Waktu:** Menambah pelanggan baru (input manual atau nama acak), menampilkan durasi tunggu & sisa waktu tiap pelanggan, serta mengeluarkan pelanggan yang kehabisan waktu tunggu.
- **Pelayanan & Pencatatan Pesanan:** Mengambil pelanggan terdepan (`dequeue`) untuk dibuatkan order baru beserta daftar item pesanan ke dalam `MultiList`.
- **Update Status & Penambahan Item:** Menambahkan item ke order yang sudah ada serta memperbarui status pengerjaan pesanan.
- **Manajemen Memori Manual:** Seluruh alokasi dan dealokasi *node* menggunakan `new` dan `delete` tanpa *container* STL utama (`std::queue`, `std::vector`, `std::list`, `std::map`).
