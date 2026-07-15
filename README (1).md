# Library Management System (C)

A console-based Library Management System built in **C**, developed as a
Course End Project for **A9501 - Programming for Problem Solving Laboratory**
at Vardhaman College of Engineering, Hyderabad.

## Overview

The system automates core library operations — book acquisition, member
registration, and issuing/returning books — using structured programming,
binary file storage, and random-access file I/O, replacing manual
register-and-pen record keeping.

## Features

- Add books and register members
- Search books / members by ID
- Issue a book (validates stock and prevents a member from holding two books
  at once)
- Return a book with automatic overdue fine calculation
- Display the full book catalogue
- Persistent storage via binary files (`books.dat`, `members.dat`) — data
  survives across program runs

## Core Concepts Applied

- **Structures** (`typedef struct`) to model `Book` and `Member` records
- **Binary file I/O** (`fopen` in `rb`/`wb`/`ab` modes) for persistence
- **Random-access file positioning** via `fseek()` / `ftell()` to update a
  single record without rewriting the whole file
- **`memset()`** to zero-initialize structures and avoid garbage values
- **Input buffer handling** (`clearInputBuffer()`) to safely mix `scanf` and
  `fgets`
- **Fine calculation logic:** `Fine = (Days - 15) × 5` for books kept beyond
  the 15-day free period

## Project Structure

```
library-management-system/
├── main.c        # Source code
└── README.md      # Project documentation
```

## Getting Started

### Prerequisites

Any standard C compiler (GCC / MinGW / Turbo C++).

### Build & Run

```bash
gcc main.c -o library_system
./library_system
```

### Sample Menu

```
===== LIBRARY SYSTEM =====
1. Add Book
2. Register Member
3. Search Book
4. Search Member
5. Issue Book
6. Return Book
7. Display Books
8. Exit
```

## Authors

- M. Rudra Reddy
- Naroju Aravind
- Debojit Majumdar

**Course Facilitator:** Mr. Anudeep Meda, Assistant Professor
**Department:** Computer Science and Engineering (AI & ML), Vardhaman College of Engineering

## Future Improvements

- Graphical User Interface (GUI)
- Barcode scanner integration for book IDs
- Search-by-name feature

## License

This project is for academic purposes. Feel free to fork and build on it.
