# CLIChat

Aplikasi pesan sederhana berbasis terminal, dengan konsep seperti email. Pengguna dapat membuat akun, mengirim pesan ke pengguna lain, membaca pesan masuk, dan menghapus pesan. Semua data tersimpan di file CSV, tanpa internet dan tanpa aplikasi berat.

## Anggota Kelompok 3: Para Pencari Kebenaran
- Fakhrian Elanta (NRP: 5025251019)
- Julianda Caesar Prakoso (NRP: 5025251028)

## Contoh Penggunaan
### Bagian 1: Elan Mengirim Pesan

```
========== CLIChat ==========
1. Register
2. Login
3. Exit
==============================
Pilih menu: 2

========== LOGIN ==========
Username : elan
Password : elan123
Login berhasil! Selamat datang, elan!

========== CLIChat ==========
Login sebagai: elan
------------------------------
1. Send Message
2. Inbox
3. Sent Messages
4. Delete Message
5. Logout
==============================
Pilih menu: 1

========== SEND MESSAGE ==========
Penerima : julian
Pesan    : Halo Julian, ayo kerjain KPPL!
Pesan berhasil dikirim!

========== CLIChat ==========
Login sebagai: elan
------------------------------
1. Send Message
2. Inbox
3. Sent Messages
4. Delete Message
5. Logout
==============================
Pilih menu: 3

========== SENT MESSAGES ==========
----------------------------------
ID       : 1
Dari     : elan
Kepada   : julian
Waktu    : 2026-12-13 15:02:49
Pesan    : Halo Julian, ayo kerjain KPPL!
Status   : Belum dibaca

========== CLIChat ==========
Login sebagai: elan
------------------------------
1. Send Message
2. Inbox
3. Sent Messages
4. Delete Message
5. Logout
==============================
Pilih menu: 5
Logout berhasil!

========== CLIChat ==========
1. Register
2. Login
3. Exit
==============================
Pilih menu: 3
Terima kasih telah menggunakan CLIChat!
```

### Bagian 2: Julian Membaca dan Menghapus Pesan

```
========== CLIChat ==========
1. Register
2. Login
3. Exit
==============================
Pilih menu: 2

========== LOGIN ==========
Username : julian
Password : jul123
Login berhasil! Selamat datang, julian!

========== CLIChat ==========
Login sebagai: julian
------------------------------
1. Send Message
2. Inbox
3. Sent Messages
4. Delete Message
5. Logout
==============================
Pilih menu: 2

========== INBOX ==========
----------------------------------
ID       : 1
Dari     : elan
Kepada   : julian
Waktu    : 2026-12-13 15:02:49
Pesan    : Halo Julian, ayo kerjain KPPL!
Status   : Belum dibaca

========== CLIChat ==========
Login sebagai: julian
------------------------------
1. Send Message
2. Inbox
3. Sent Messages
4. Delete Message
5. Logout
==============================
Pilih menu: 4

========== DELETE MESSAGE ==========
Masukkan ID pesan: 1
Pesan berhasil dihapus!

========== CLIChat ==========
Login sebagai: julian
------------------------------
1. Send Message
2. Inbox
3. Sent Messages
4. Delete Message
5. Logout
==============================
Pilih menu: 5
Logout berhasil!

========== CLIChat ==========
1. Register
2. Login
3. Exit
==============================
Pilih menu: 3
Terima kasih telah menggunakan CLIChat!
```

## Struktur Proyek
```
ef234307-konsep-pengembangan-perangkat-lunak/
|-- docs/
|   |-- 03_use_case/              # Step 3: Use Case
|   |   |-- use_case_diagram.png
|   |   `-- use_cases.md
|   |-- 01_plan.md                # Step 1: Plan
|   |-- 02_requirements.md        # Step 2: Requirements
|   |-- 04_design.md              # Step 4: Design
|   |-- 05_testing.md             # Step 6: Test
|   `-- slides.pdf                # Presentation
|-- src/                          
|   |-- data/                     # Storage
|   |   |-- messages.csv
|   |   `-- users.csv
|   `-- main.cpp                  # Step 5: Code
`-- README.md                     # Cara menjalankan aplikasi
```

## Cara Menjalankan
Butuh compiler C++ yang mendukung C++17, misalnya `g++` versi 9 atau lebih baru. Di Windows, gunakan MinGW-w64.
<br>
Jalankan dari folder `src`, karena folder `data/` dibuat di folder tempat aplikasi dijalankan.

Windows (Command Prompt):
```
cd src
g++ -std=c++17 main.cpp -o clichat
clichat.exe
```

Linux, MacOS, atau Windows (PowerShell):
```
cd src
g++ -std=c++17 main.cpp -o clichat
./clichat
```

Saat pertama dijalankan, folder `data/` beserta `users.csv` dan `messages.csv` dibuat otomatis. Buat dua akun lewat menu Register agar bisa saling berkirim pesan.