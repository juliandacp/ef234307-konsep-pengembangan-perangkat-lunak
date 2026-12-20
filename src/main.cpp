#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

const string dataFolderPath = "data";
const string userFilePath = dataFolderPath + "/users.csv";
const string userHeader = "username,password\n";
const string messageFilePath = dataFolderPath + "/messages.csv";
const string messageHeader = "id,sender,receiver,content,timestamp,is_read,deleted_by_receiver\n";

const size_t userColumnCount = 2;
const size_t messageColumnCount = 7;

struct User {
    string username;
    string password;
};

struct Message {
    int id = 0;
    string sender;
    string receiver;
    string content;
    string timestamp;
    bool isRead = false;
    bool deletedByReceiver = false;
};

// Semua field diberi kutip agar isi pesan yang mengandung koma tidak
// memecah kolom CSV. Kutip di dalam teks digandakan ("") sesuai aturan CSV.
string encodeCsvField(const string& field) {
    string encoded = "\"";

    for (char character : field) {
        if (character == '"') {
            encoded += "\"\"";
        } else {
            encoded += character;
        }
    }

    encoded += "\"";
    return encoded;
}

vector<string> decodeCsvLine(string line) {
    // File dengan line ending Windows menyisakan '\r' di akhir baris.
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    vector<string> fields;
    string currentField;
    bool insideQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {
        char character = line[i];

        if (character == '"') {
            bool isEscapedQuote =
                insideQuotes && i + 1 < line.size() && line[i + 1] == '"';

            if (isEscapedQuote) {
                currentField += '"';
                i++;
            } else {
                insideQuotes = !insideQuotes;
            }
        } else if (character == ',' && !insideQuotes) {
            fields.push_back(currentField);
            currentField.clear();
        } else {
            currentField += character;
        }
    }

    fields.push_back(currentField);
    return fields;
}

void createFileIfMissing(const string& path, const string& header) {
    ifstream existingFile(path);

    if (!existingFile.good()) {
        ofstream newFile(path);
        newFile << header;
    }
}

void initializeFiles() {
    filesystem::create_directories(dataFolderPath);

    createFileIfMissing(userFilePath, userHeader);
    createFileIfMissing(messageFilePath, messageHeader);
}

vector<User> loadUsers() {
    vector<User> users;
    ifstream file(userFilePath);

    if (!file.is_open()) {
        cout << "Gagal membuka file pengguna!\n";
        return users;
    }

    string headerLine;
    getline(file, headerLine);

    string line;
    while (getline(file, line)) {
        vector<string> columns = decodeCsvLine(line);

        if (columns.size() != userColumnCount) {
            continue;
        }

        users.push_back({columns[0], columns[1]});
    }

    return users;
}

void saveUsers(const vector<User>& users) {
    ofstream file(userFilePath);

    if (!file.is_open()) {
        cout << "Gagal menyimpan data pengguna!\n";
        return;
    }

    file << userHeader;

    for (const User& user : users) {
        file << encodeCsvField(user.username) << ","
             << encodeCsvField(user.password) << "\n";
    }
}

// Mengisi message dari satu baris CSV. Mengembalikan false jika baris rusak.
bool parseMessage(const vector<string>& columns, Message& message) {
    if (columns.size() != messageColumnCount) {
        return false;
    }

    try {
        message.id = stoi(columns[0]);
    } catch (const invalid_argument&) {
        return false;
    } catch (const out_of_range&) {
        return false;
    }

    message.sender = columns[1];
    message.receiver = columns[2];
    message.content = columns[3];
    message.timestamp = columns[4];
    message.isRead = (columns[5] == "1");
    message.deletedByReceiver = (columns[6] == "1");

    return true;
}

vector<Message> loadMessages() {
    vector<Message> messages;
    ifstream file(messageFilePath);

    if (!file.is_open()) {
        cout << "Gagal membuka file pesan!\n";
        return messages;
    }

    string headerLine;
    getline(file, headerLine);

    string line;
    while (getline(file, line)) {
        Message message;

        if (parseMessage(decodeCsvLine(line), message)) {
            messages.push_back(message);
        }
    }

    return messages;
}

void saveMessages(const vector<Message>& messages) {
    ofstream file(messageFilePath);

    if (!file.is_open()) {
        cout << "Gagal menyimpan pesan!\n";
        return;
    }

    file << messageHeader;

    for (const Message& message : messages) {
        file << message.id << ","
             << encodeCsvField(message.sender) << ","
             << encodeCsvField(message.receiver) << ","
             << encodeCsvField(message.content) << ","
             << encodeCsvField(message.timestamp) << ","
             << message.isRead << ","
             << message.deletedByReceiver << "\n";
    }
}

string getCurrentTimestamp() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    stringstream stream;
    stream << put_time(localTime, "%Y-%m-%d %H:%M:%S");

    return stream.str();
}

// Keluar dengan rapi jika input berakhir (Ctrl+D / EOF), agar tidak looping tanpa henti.
string readLine(const string& prompt) {
    cout << prompt;

    string input;
    if (!getline(cin, input)) {
        cout << "\nInput berakhir. Aplikasi ditutup.\n";
        exit(0);
    }

    return input;
}

void printTitle(const string& title) {
    cout << "\n========== " << title << " ==========\n";
}

bool parsePositiveInt(const string& text, int& value) {
    try {
        size_t parsedLength = 0;
        value = stoi(text, &parsedLength);

        return parsedLength == text.size() && value > 0;
    } catch (const invalid_argument&) {
        return false;
    } catch (const out_of_range&) {
        // Angka positif yang terlalu besar untuk int tetap angka yang valid,
        // tetapi pasti tidak ada di inbox, jadi nilainya dibatasi ke INT_MAX.
        bool isOnlyDigits = !text.empty() && all_of(text.begin(), text.end(), ::isdigit);
        if (isOnlyDigits) {
            value = numeric_limits<int>::max();
        }
        return isOnlyDigits;
    }
}

bool userExists(const vector<User>& users, const string& username) {
    for (const User& user : users) {
        if (user.username == username) {
            return true;
        }
    }

    return false;
}

bool isValidLogin(const vector<User>& users, const string& username, const string& password) {
    for (const User& user : users) {
        if (user.username == username && user.password == password) {
            return true;
        }
    }

    return false;
}

int nextMessageId(const vector<Message>& messages) {
    int nextId = 1;

    for (const Message& message : messages) {
        nextId = max(nextId, message.id + 1);
    }

    return nextId;
}

void displayMessage(const Message& message) {
    cout << "----------------------------------\n";
    cout << "ID       : " << message.id << "\n";
    cout << "Dari     : " << message.sender << "\n";
    cout << "Kepada   : " << message.receiver << "\n";
    cout << "Waktu    : " << message.timestamp << "\n";
    cout << "Pesan    : " << message.content << "\n";
    cout << "Status   : " << (message.isRead ? "Dibaca" : "Belum dibaca") << "\n";
}

bool isInboxMessage(const Message& message, const string& username) {
    return message.receiver == username && !message.deletedByReceiver;
}

void registerUser() {
    vector<User> users = loadUsers();

    printTitle("REGISTER");
    string username = readLine("Username : ");
    string password = readLine("Password : ");

    if (username.empty() || password.empty()) {
        cout << "Username dan password tidak boleh kosong!\n";
        return;
    }

    if (userExists(users, username)) {
        cout << "Username sudah digunakan!\n";
        return;
    }

    users.push_back({username, password});
    saveUsers(users);

    cout << "Registrasi berhasil!\n";
}

void sendMessage(const string& sender) {
    printTitle("SEND MESSAGE");
    string receiver = readLine("Penerima : ");

    if (!userExists(loadUsers(), receiver)) {
        cout << "Pengguna tidak ditemukan!\n";
        return;
    }

    string content = readLine("Pesan    : ");

    if (content.empty()) {
        cout << "Pesan tidak boleh kosong!\n";
        return;
    }

    vector<Message> messages = loadMessages();

    Message message;
    message.id = nextMessageId(messages);
    message.sender = sender;
    message.receiver = receiver;
    message.content = content;
    message.timestamp = getCurrentTimestamp();

    messages.push_back(message);
    saveMessages(messages);

    cout << "Pesan berhasil dikirim!\n";
}

void viewInbox(const string& username) {
    vector<Message> messages = loadMessages();

    printTitle("INBOX");

    bool hasInboxMessage = false;

    for (Message& message : messages) {
        if (isInboxMessage(message, username)) {
            // Ditampilkan dulu, baru ditandai dibaca, agar pesan baru
            // terlihat berstatus "Belum dibaca" saat pertama kali dibuka.
            displayMessage(message);
            message.isRead = true;
            hasInboxMessage = true;
        }
    }

    if (!hasInboxMessage) {
        cout << "Inbox masih kosong.\n";
        return;
    }

    saveMessages(messages);
}

void viewSentMessages(const string& username) {
    vector<Message> messages = loadMessages();

    printTitle("SENT MESSAGES");

    bool hasSentMessage = false;

    for (const Message& message : messages) {
        if (message.sender == username) {
            displayMessage(message);
            hasSentMessage = true;
        }
    }

    if (!hasSentMessage) {
        cout << "Belum ada pesan terkirim.\n";
    }
}

void deleteMessage(const string& username) {
    vector<Message> messages = loadMessages();

    printTitle("DELETE MESSAGE");

    int messageId;
    if (!parsePositiveInt(readLine("Masukkan ID pesan: "), messageId)) {
        cout << "ID harus berupa angka positif!\n";
        return;
    }

    for (Message& message : messages) {
        if (message.id == messageId && isInboxMessage(message, username)) {
            // Hanya ditandai terhapus, bukan dibuang dari file, karena
            // pengirim masih harus melihat pesan ini di Sent Messages.
            message.deletedByReceiver = true;
            saveMessages(messages);

            cout << "Pesan berhasil dihapus!\n";
            return;
        }
    }

    cout << "Pesan tidak ditemukan di inbox!\n";
}

void printUserMenu(const string& username) {
    printTitle("CLIChat");
    cout << "Login sebagai: " << username << "\n";
    cout << "------------------------------\n";
    cout << "1. Send Message\n";
    cout << "2. Inbox\n";
    cout << "3. Sent Messages\n";
    cout << "4. Delete Message\n";
    cout << "5. Logout\n";
    cout << "==============================\n";
}

void showUserMenu(const string& username) {
    while (true) {
        printUserMenu(username);
        string choice = readLine("Pilih menu: ");

        if (choice == "1") {
            sendMessage(username);
        } else if (choice == "2") {
            viewInbox(username);
        } else if (choice == "3") {
            viewSentMessages(username);
        } else if (choice == "4") {
            deleteMessage(username);
        } else if (choice == "5") {
            cout << "Logout berhasil!\n";
            return;
        } else {
            cout << "Pilihan tidak valid!\n";
        }
    }
}

void loginUser() {
    vector<User> users = loadUsers();

    printTitle("LOGIN");
    string username = readLine("Username : ");
    string password = readLine("Password : ");

    if (!isValidLogin(users, username, password)) {
        cout << "Username atau password salah!\n";
        return;
    }

    cout << "Login berhasil! Selamat datang, " << username << "!\n";
    showUserMenu(username);
}

void printStartMenu() {
    printTitle("CLIChat");
    cout << "1. Register\n";
    cout << "2. Login\n";
    cout << "3. Exit\n";
    cout << "==============================\n";
}

int main() {
    initializeFiles();

    while (true) {
        printStartMenu();
        string choice = readLine("Pilih menu: ");

        if (choice == "1") {
            registerUser();
        } else if (choice == "2") {
            loginUser();
        } else if (choice == "3") {
            cout << "Terima kasih telah menggunakan CLIChat!\n";
            break;
        } else {
            cout << "Pilihan tidak valid!\n";
        }
    }

    return 0;
}