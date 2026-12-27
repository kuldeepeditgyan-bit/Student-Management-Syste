#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
using namespace std;

const string DATA_FILE = "library.txt";

struct Book {
    int id;
    string title;
    string author;
    bool issued;
    string borrower;
};

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        if (!value.empty() && value.find('|') == string::npos)
            return value;
        cout << "Input cannot be empty or contain the | character.\n";
    }
}

vector<Book> loadBooks() {
    vector<Book> books;
    ifstream file(DATA_FILE);
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string idText, title, author, issuedText, borrower;
        if (getline(ss, idText, '|') &&
            getline(ss, title, '|') &&
            getline(ss, author, '|') &&
            getline(ss, issuedText, '|') &&
            getline(ss, borrower)) {
            try {
                Book b;
                b.id = stoi(idText);
                b.title = title;
                b.author = author;
                b.issued = (issuedText == "1");
                b.borrower = borrower;
                books.push_back(b);
            } catch (...) {
                // Ignore malformed records.
            }
        }
    }
    return books;
}

bool saveBooks(const vector<Book>& books) {
    ofstream file(DATA_FILE, ios::trunc);
    if (!file) {
        cout << "Error: Could not save library data.\n";
        return false;
    }

    for (const Book& b : books) {
        file << b.id << '|' << b.title << '|' << b.author << '|'
             << (b.issued ? 1 : 0) << '|' << b.borrower << '\n';
    }
    return true;
}

int findBook(const vector<Book>& books, int id) {
    for (size_t i = 0; i < books.size(); ++i)
        if (books[i].id == id) return static_cast<int>(i);
    return -1;
}

void addBook(vector<Book>& books) {
    cout << "\n--- Add Book ---\n";
    Book b;
    b.id = readInt("Enter book ID: ");

    if (findBook(books, b.id) != -1) {
        cout << "A book with this ID already exists.\n";
        return;
    }

    b.title = readText("Enter book title: ");
    b.author = readText("Enter author name: ");
    b.issued = false;
    b.borrower = "";

    books.push_back(b);
    if (saveBooks(books)) cout << "Book added successfully.\n";
}

void displayBooks(const vector<Book>& books) {
    if (books.empty()) {
        cout << "\nNo books found in the library.\n";
        return;
    }

    cout << "\n================ LIBRARY BOOKS ================\n";
    cout << left << setw(10) << "Book ID"
         << setw(30) << "Title"
         << setw(24) << "Author"
         << "Status\n";
    cout << string(78, '-') << '\n';

    for (const Book& b : books) {
        cout << left << setw(10) << b.id
             << setw(30) << b.title.substr(0, 28)
             << setw(24) << b.author.substr(0, 22)
             << (b.issued ? "Issued" : "Available") << '\n';
    }
}

void searchBook(const vector<Book>& books) {
    cout << "\n--- Search Book ---\n";
    int id = readInt("Enter book ID: ");
    int i = findBook(books, id);

    if (i == -1) {
        cout << "Book not found.\n";
        return;
    }

    const Book& b = books[i];
    cout << "Book ID: " << b.id << '\n'
         << "Title: " << b.title << '\n'
         << "Author: " << b.author << '\n'
         << "Status: " << (b.issued ? "Issued" : "Available") << '\n';
    if (b.issued) cout << "Borrower: " << b.borrower << '\n';
}

void issueBook(vector<Book>& books) {
    cout << "\n--- Issue Book ---\n";
    int id = readInt("Enter book ID to issue: ");
    int i = findBook(books, id);

    if (i == -1) {
        cout << "Book not found.\n";
        return;
    }
    if (books[i].issued) {
        cout << "This book is already issued to " << books[i].borrower << ".\n";
        return;
    }

    books[i].borrower = readText("Enter member/borrower name: ");
    books[i].issued = true;
    if (saveBooks(books)) cout << "Book issued successfully.\n";
}

void returnBook(vector<Book>& books) {
    cout << "\n--- Return Book ---\n";
    int id = readInt("Enter book ID to return: ");
    int i = findBook(books, id);

    if (i == -1) {
        cout << "Book not found.\n";
        return;
    }
    if (!books[i].issued) {
        cout << "This book is already available.\n";
        return;
    }

    books[i].issued = false;
    books[i].borrower.clear();
    if (saveBooks(books)) cout << "Book returned successfully.\n";
}

void showMenu() {
    cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n"
         << "1. Add Book\n"
         << "2. Display All Books\n"
         << "3. Search Book by ID\n"
         << "4. Issue Book\n"
         << "5. Return Book\n"
         << "6. Exit\n"
         << "===============================================\n";
}

int main() {
    vector<Book> books = loadBooks();
    cout << "Welcome to Library Management System\n";

    while (true) {
        showMenu();
        int choice = readInt("Enter your choice (1-6): ");

        switch (choice) {
            case 1: addBook(books); break;
            case 2: displayBooks(books); break;
            case 3: searchBook(books); break;
            case 4: issueBook(books); break;
            case 5: returnBook(books); break;
            case 6:
                cout << "Thank you for using the system. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice. Select 1 to 6.\n";
        }
    }
}
