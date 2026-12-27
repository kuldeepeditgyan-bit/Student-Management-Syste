# Library Management System (C++)

## Project overview
A console-based Library Management System for managing book records and borrowing
status. It uses C++ structures, vectors, and file handling to preserve records.

## Features
- Add books with unique book IDs
- Display all books and their availability
- Search books by ID
- Issue an available book to a named borrower
- Return an issued book
- Store records persistently in `library.txt`

## Requirements
- C++11 or later compiler (GCC, MinGW, or Clang)
- Terminal / command prompt

## Compile and run

### GCC / Linux / macOS
```bash
g++ -std=c++11 -Wall -Wextra library_management.cpp -o library_management
./library_management
```

### Windows (MinGW)
```bash
g++ -std=c++11 -Wall -Wextra library_management.cpp -o library_management.exe
library_management.exe
```

## Data storage
The application creates `library.txt` in the current working directory when records
are saved. Keep this file in the same working directory to retain data between runs.

Record format:
`BookID|Title|Author|IssuedFlag|Borrower`

The `|` character is not allowed in titles, author names, or borrower names.

## Suggested test cases
1. Add a book with a unique ID.
2. Try adding another book with the same ID.
3. Display all books.
4. Search for an existing and a non-existing ID.
5. Issue an available book.
6. Try issuing the same book again.
7. Return the issued book and verify its status.
8. Restart the program and verify that book records remain saved.

## Scope
This is an educational console project. It does not include member accounts, due dates,
late-fee calculation, or multi-user access control.
