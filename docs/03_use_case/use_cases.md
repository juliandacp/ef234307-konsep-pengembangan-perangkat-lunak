# Use Cases: CLIChat

![Use case diagram](use_case_diagram.png)

## UC1: Register
- **Actor:** Pengguna
- **Requirement:** R1, R10
- **Main steps:**
  1. Pengguna memilih menu Register
  2. Pengguna memasukkan username dan password
  3. Sistem menyimpan akun baru
  4. Sistem menampilkan "Registrasi berhasil!"
- **Wrong input:**
  - Username atau password kosong: sistem menampilkan "Username dan password tidak boleh kosong!"
  - Username sudah dipakai: sistem menampilkan "Username sudah digunakan!"

## UC2: Login
- **Actor:** Pengguna
- **Requirement:** R2
- **Main steps:**
  1. Pengguna memilih menu Login
  2. Pengguna memasukkan username dan password
  3. Sistem memeriksa akun
  4. Sistem menampilkan "Login berhasil! Selamat datang, `username`!" lalu membuka menu utama
- **Wrong input:**
  - Username atau password tidak cocok: sistem menampilkan "Username atau password salah!"

## UC3: Mengirim Pesan (Send Message)
- **Actor:** Pengguna
- **Requirement:** R4, R9, R10
- **Main steps:**
  1. Pengguna memilih menu Send Message
  2. Pengguna memasukkan username penerima
  3. Pengguna menulis isi pesan
  4. Sistem menyimpan pesan beserta pengirim, penerima, dan waktu pengiriman
  5. Sistem menampilkan "Pesan berhasil dikirim!"
- **Wrong input:**
  - Penerima tidak terdaftar: sistem menampilkan "Pengguna tidak ditemukan!"
  - Isi pesan kosong: sistem menampilkan "Pesan tidak boleh kosong!"

## UC4: Melihat Inbox (View Inbox)
- **Actor:** Pengguna
- **Requirement:** R5, R6, R9
- **Main steps:**
  1. Pengguna memilih menu Inbox
  2. Sistem menampilkan semua pesan yang ditujukan ke pengguna
  3. Sistem menandai pesan tersebut sebagai sudah dibaca
- **Wrong input:**
  - Tidak ada salah input untuk menu ini 
  - Namun, jika tidak ada pesan masuk: sistem menampilkan "Inbox masih kosong."

## UC5: Melihat Pesan Terkirim (View Sent Messages)
- **Actor:** Pengguna
- **Requirement:** R7, R9
- **Main steps:**
  1. Pengguna memilih menu Sent Messages
  2. Sistem menampilkan semua pesan yang dikirim oleh pengguna
- **Wrong input:**
  - Tidak ada salah input untuk menu ini 
  - Namun, jika belum ada pesan terkirim: sistem menampilkan "Belum ada pesan terkirim."

## UC6: Menghapus Pesan (Delete Message)
- **Actor:** Pengguna
- **Requirement:** R8, R10
- **Main steps:**
  1. Pengguna memilih menu Delete Message
  2. Pengguna memasukkan ID pesan
  3. Sistem mencari pesan di inbox pengguna
  4. Sistem menghapus pesan
  5. Sistem menampilkan "Pesan berhasil dihapus!"
- **Wrong input:**
  - ID bukan angka positif: sistem menampilkan "ID harus berupa angka positif!"
  - ID tidak ada di inbox: sistem menampilkan "Pesan tidak ditemukan di inbox!"

## UC7: Logout
- **Actor:** Pengguna
- **Requirement:** R3
- **Main steps:**
  1. Pengguna memilih menu Logout
  2. Sistem menampilkan "Logout berhasil!"
  3. Sistem kembali ke menu awal (Register, Login, Exit)
- **Wrong input:**
  - Tidak ada salah input untuk menu ini