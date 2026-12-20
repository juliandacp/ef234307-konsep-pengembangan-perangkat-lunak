# Testing: CLIChat

## Test Cases (Run 1)
| ID | Req | Input | Expected | Actual | Result |
|----|-----|-------|----------|--------|--------|
| T1 | R1 | Register: `elan` / `elan123` | Registrasi berhasil!, akun tersimpan di users.csv | Registrasi berhasil!; akun `elan` tersimpan di users.csv | Pass |
| T2 | R1 | Register: username kosong, password `abc` | Username dan password tidak boleh kosong! | Username dan password tidak boleh kosong!; tidak ada akun baru | Pass |
| T3 | R1 | Register: username `elan`, password kosong | Username dan password tidak boleh kosong! | Username dan password tidak boleh kosong!; tidak ada akun baru | Pass |
| T4 | R1 | Register: username `elan` yang sudah terdaftar | Username sudah digunakan! | Username sudah digunakan!; akun tidak ganda | Pass |
| T5 | R2 | Login: `elan` / `elan123` | Login berhasil! Selamat datang, elan! | Login berhasil! Selamat datang, elan! | Pass |
| T6 | R2 | Login: `elan` dengan password salah | Username atau password salah! | Username atau password salah! | Pass |
| T7 | R2 | Login: username yang tidak terdaftar | Username atau password salah! | Username atau password salah! | Pass |
| T8 | R3 | Login lalu pilih `5` (Logout) | Logout berhasil!, kembali ke menu awal | Logout berhasil!; menu awal tampil lagi | Pass |
| T9 | R4 | Kirim pesan `Halo Elan` ke `elan` | Pesan berhasil dikirim!, tersimpan di messages.csv | Pesan berhasil dikirim!; baris baru ada di messages.csv | Pass |
| T10 | R4 | Kirim pesan ke username yang tidak terdaftar | Pengguna tidak ditemukan! | Pengguna tidak ditemukan!; tidak ada pesan tersimpan | Pass |
| T11 | R4 | Kirim pesan ke `elan` dengan isi kosong | Pesan tidak boleh kosong! | Pesan tidak boleh kosong!; tidak ada pesan tersimpan | Pass |
| T12 | R5 | Login `elan`, buka Inbox (belum ada pesan) | Inbox masih kosong. | Inbox masih kosong. | Pass |
| T13 | R5 | Login `elan`, buka Inbox (ada 1 pesan dari `julian`) | Pesan ditampilkan lengkap (ID, pengirim, isi) | Tampil ID 1, Dari `julian`, isi `Halo Elan` | Pass |
| T14 | R5 | Login `elan`, buka Inbox (ada pesan masuk dan pesan keluar) | Hanya pesan yang ditujukan ke `elan` yang tampil | Hanya `Halo Elan` yang tampil; `Balasan Jul` tidak tampil | Pass |
| T15 | R6 | Buka Inbox dua kali berturut-turut | Pertama "Belum dibaca", kedua "Dibaca", is_read menjadi 1 | Pertama "Belum dibaca", kedua "Dibaca"; is_read menjadi 1 | Pass |
| T16 | R7 | Login `julian`, buka Sent Messages (sudah kirim 1 pesan) | Pesan tampil dengan penerima `elan` | Tampil Kepada `elan`, isi `Halo Elan` | Pass |
| T17 | R7 | Login `elan`, buka Sent Messages (belum kirim pesan) | Belum ada pesan terkirim. | Belum ada pesan terkirim. | Pass |
| T18 | R8 | Login `elan`, hapus pesan ID `1`, lalu buka Inbox | Pesan berhasil dihapus!, Inbox kosong | Pesan berhasil dihapus!; Inbox masih kosong. | Pass |
| T19 | R8 | Hapus pesan dengan ID `abc` (huruf) | ID harus berupa angka positif! | ID harus berupa angka positif!; pesan tidak terhapus | Pass |
| T20 | R8 | Hapus pesan dengan ID `0` | ID harus berupa angka positif! | ID harus berupa angka positif!; pesan tidak terhapus | Pass |
| T21 | R8 | Hapus pesan dengan ID `-1` | ID harus berupa angka positif! | ID harus berupa angka positif!; pesan tidak terhapus | Pass |
| T22 | R8 | Hapus pesan dengan ID `1abc` (angka diikuti huruf) | ID harus berupa angka positif! | ID harus berupa angka positif!; pesan tidak terhapus | Pass |
| T23 | R8 | Hapus pesan dengan ID sangat besar (`99999999999999999999`) |  Pesan tidak ditemukan di inbox! | ID harus berupa angka positif! | Fail |
| T24 | R8 | Hapus pesan dengan ID kosong (langsung Enter) | ID harus berupa angka positif! | ID harus berupa angka positif! | Pass |
| T25 | R8 | Hapus pesan dengan ID `99` (tidak ada) | Pesan tidak ditemukan di inbox! | Pesan tidak ditemukan di inbox! | Pass |
| T26 | R8 | Login `julian` (pengirim), hapus ID `1` milik inbox `elan` | Pesan tidak ditemukan di inbox!, pesan tidak berubah | Pesan tidak ditemukan di inbox!; pesan tidak berubah | Pass |
| T27 | R8 | `elan` hapus ID `1`, lalu `julian` buka Sent Messages | Pesan tetap tampil di Sent milik `julian` | Pesan tetap tampil di Sent milik `julian` | Pass |
| T28 | R9 | Kirim pesan `Halo Elan` dari `julian` ke `elan` | messages.csv menyimpan pengirim, penerima, dan isi | Tersimpan: pengirim `julian`, penerima `elan`, isi `Halo Elan` | Pass |
| T29 | R9 | Kirim pesan, lalu cek kolom waktu di messages.csv | Waktu berformat `YYYY-MM-DD HH:MM:SS` | Waktu tersimpan dengan format `YYYY-MM-DD HH:MM:SS` | Pass |
| T30 | R9 | Kirim dua pesan berurutan | ID pesan unik dan bertambah (1 lalu 2) | Pesan pertama ID 1, pesan kedua ID 2 | Pass |
| T31 | R10 | Jalankan aplikasi tanpa folder `data/`, lalu `3` (Exit) | Folder data/ dan kedua file CSV dibuat otomatis | Folder `data/`, users.csv, dan messages.csv dibuat dengan header | Pass |
| T32 | R10 | Register `elan`, tutup aplikasi, buka lagi dan login | Login berhasil setelah aplikasi dibuka ulang | Login berhasil! Selamat datang, elan! | Pass |
| T33 | R10 | `julian` kirim pesan, tutup aplikasi, `elan` buka Inbox | Pesan masih ada setelah aplikasi dibuka ulang | `Halo Elan` tampil di Inbox `elan` | Pass |
| T34 | R10 | Kirim pesan `Halo, "dunia"` (mengandung koma dan kutip), lalu buka Sent | Isi pesan tersimpan dan tampil utuh | Tampil utuh: `Halo, "dunia"` | Pass |
| T35 | Umum | Menu awal: ketik `9`, lalu `abc` | Pilihan tidak valid! | Pilihan tidak valid! muncul 2 kali; aplikasi tetap berjalan | Pass |
| T36 | Umum | Menu utama setelah login: ketik `9` | Pilihan tidak valid! | Pilihan tidak valid!; kembali ke menu utama | Pass |
| T37 | Umum | Menu awal: pilih `3` (Exit) | Terima kasih telah menggunakan CLIChat! | Terima kasih telah menggunakan CLIChat!; aplikasi keluar normal | Pass |
| T38 | Umum | Input dihentikan paksa (Ctrl+Z lalu Enter) di menu awal | Aplikasi menutup diri, tidak looping | Input berakhir. Aplikasi ditutup.; keluar normal, tidak looping | Pass |

## Run 2 (setelah mengoreksi T23)
|ID     |Actual                             |Result |
|---    |---                                |---    |
|T23    |Pesan tidak ditemukan di inbox!    |Pass   |


## Summary
38 Test cases. 
<br>
Run 1 : 37 pass, 1 failed.
<br>
Run 2 : All 38 pass.