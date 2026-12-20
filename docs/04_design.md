# Design: CLIChat

## Menus

Menu Awal (Sebelum Login)

| Menu         | What it does                      | Example |
|--------------|-----------------------------------|---------|
| `1. Register`| Membuat akun baru                 | `1`     |
| `2. Login`   | Masuk ke akun yang sudah terdaftar| `2`     |
| `3. Exit`    | Menutup aplikasi                  | `3`     |

Menu Utama (Setelah Login)

| Menu                | What it does                                  | Example |
|---------------------|-----------------------------------------------|---------|
| `1. Send Message`   | Mengirim pesan ke pengguna terdaftar          | `1`     |
| `2. Inbox`          | Menampilkan pesan masuk dan menandainya dibaca| `2`     |
| `3. Sent Messages`  | Menampilkan pesan yang sudah dikirim          | `3`     |
| `4. Delete Message` | Menghapus pesan di inbox berdasarkan ID       | `4`     |
| `5. Logout`         | Keluar dari akun dan kembali ke menu awal     | `5`     |

## Data Storage
Data disimpan di dua file CSV di dalam folder `data/`. Folder dan file dibuat otomatis jika belum ada, dan data dimuat kembali saat dibutuhkan.

`data/users.csv` menyimpan akun pengguna:

```csv
username,password
"elan","elan123"
"julian","jul123"
```

`data/messages.csv` menyimpan semua pesan:

```csv
id,sender,receiver,content,timestamp,is_read,deleted_by_receiver
1,"julian","elan","Ayo ngerjain FP KPPL","2026-12-09 03:03:03",1,0
```

| Field                 | Keterangan                                                 |
|-----------------------|------------------------------------------------------------|
| `id`                  | Nomor unik pesan, bertambah satu dari ID terbesar          |
| `sender`, `receiver`  | Username pengirim dan penerima                             |
| `content`             | Isi pesan                                                  |
| `timestamp`           | Waktu kirim, format `YYYY-MM-DD HH:MM:SS`                  |
| `is_read`             | `1` jika sudah dilihat di inbox, `0` jika belum            |
| `deleted_by_receiver` | `1` jika sudah dihapus dari inbox penerima, `0` jika belum |

## Code Structure
| Function                | Job                                                   | Req         |
|-------------------------|-------------------------------------------------------|------------ |
| `initializeFiles()`     | Membuat folder `data/` dan file CSV jika belum ada    | R10         |
| `loadUsers()`           | Membaca data pengguna dari `data/users.csv`           | R2, R10     |
| `saveUsers()`           | Menyimpan data pengguna ke `data/users.csv`           | R1, R10     |
| `loadMessages()`        | Membaca data pesan dari `data/messages.csv`           | R5, R7, R10 |
| `saveMessages()`        | Menyimpan data pesan ke `data/messages.csv`           | R9, R10     |
| `registerUser()`        | Mendaftarkan akun baru                                | R1          |
| `loginUser()`           | Memeriksa username dan password, lalu masuk           | R2          |
| `showUserMenu()`        | Menampilkan menu utama dan menangani logout           | R3          |
| `sendMessage()`         | Membuat dan menyimpan pesan baru                      | R4, R9      |
| `viewInbox()`           | Menampilkan pesan masuk dan menandainya dibaca        | R5, R6      |
| `viewSentMessages()`    | Menampilkan pesan yang sudah dikirim                  | R7          |
| `deleteMessage()`       | Menghapus pesan dari inbox berdasarkan ID             | R8          |
| `main()`                | Menjalankan menu awal sampai pengguna memilih Exit    | R1, R2      |
| `encodeCsvField()`      | Membungkus field CSV dengan kutip dan escape          | R10         |
| `decodeCsvLine()`       | Memecah satu baris CSV menjadi daftar kolom           | R10         |
| `createFileIfMissing()` | Membuat file CSV beserta header jika belum ada        | R10         |
| `readLine()`            | Membaca input, menutup app jika input habis (EOF)     | -           |
| `printTitle()`          | Mencetak judul bagian menu                            | -           |
| `userExists()`          | Memeriksa apakah username sudah terdaftar             | R1, R4      |
| `printStartMenu()`      | Menampilkan menu awal sebelum login                   | -           |
| `isValidLogin()`        | Mencocokkan username dan password pengguna            | R2          |
| `printUserMenu()`       | Menampilkan menu utama setelah login                  | -           |
| `parseMessage()`        | Mengubah baris CSV menjadi Message (false jika rusak) | R10         |
| `getCurrentTimestamp()` | Menghasilkan waktu format YYYY-MM-DD HH:MM:SS         | R9          |
| `nextMessageId()`       | Menghitung ID pesan baru (ID terbesar + 1)            | R9          |
| `displayMessage()`      | Mencetak detail satu pesan                            | R5, R7      |
| `isInboxMessage()`      | Memeriksa apakah pesan ada di inbox pengguna          | R5, R6, R8  |
| `parsePositiveInt()`    | Mengubah teks menjadi bilangan bulat positif          | R8          |