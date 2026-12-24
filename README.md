# Final Project Dasar Pemrograman (Kelas C)

## Task
### Deskripsi
Sebuah Toko bangunan ingin membuat aplikasi yang dapat mengelola daftar inventorynya menjadi lebih mudah. Pengelolaan ini meliputi penambahan menu baru, penghapusan menu yang sudah tidak dijual, pengubahan menu, dan menampilkan menu secara keseluruhan. Datanya disimpan dalam bentuk file teks. Menu Toko bangunan dikelompokkan dalam 5 kelompok, yaitu semen, cat, keramik, sanitasi dan elektronik. Menu aplikasi meliputi (T)ambah Data, (U)bah Data, (H)apus Data, Tampi(l)kan Data, dan (K)eluar. Menu aplikasi ini dapat diakses dengan menggerakkan tombol panah sehingga sorotan menu bergeser dan dipilih dengan menekan tombol enter. Dapat juga dipilih dengan menekan tombol menu yang diberi kurung. Informasi setiap item bahan bangunan meliputi kelompok menu, nama menu, deskripsi menu, dan harga.

### Penilaian :
1. Menampilkan menu aplikasi dan dapat dinavigasi sesuai ketentuan (10)
2. Tambah Data : menambahkan satu menu untuk kelompok menu tertentu (20)
3. Ubah Data : mengubah satu menu yang sudah ada, baik itu nama menu, atau deskripsi maupun harganya (20)
1. Hapus Data : menghapus satu menu tertentu (10)
2. Tampilkan Data : menampilkan keseluruhan menu dengan ditampilkan per kelompok (15)
3. Dapat menjelaskan deskripsi program kepada Asisten (25)

## How to run
| OS | Command |
| --- | --- |
| Windows | `gcc src/main.c src/handle_menu.c src/key_input_win.c -o app.exe` |
| Linux | `gcc src/main.c src/handle_menu.c src/key_input_linux.c -o app` |