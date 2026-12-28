# Library Management System (C)

A modular console-based Library Management System using one common header file.

## Project files

- `main.c` - Main menu and program entry point
- `input.c` - Input and date utility functions
- `book.c` - Add, update, remove and list books
- `search.c` - Search books by ID, title or author
- `issue.c` - Issue books and generate issue/due dates
- `return.c` - Return books and calculate late fines
- `file.c` - Save and load records
- `lms.h` - Shared structures, constants and function declarations
- `Makefile` - Build commands

## Requirements

- GCC
- GNU Make

## Compile

```bash
make
```

## Run

```bash
make run
```

Or run the executable directly:

```bash
./lms
```

## Clean generated files

```bash
make clean
```

## Data files

The program creates these binary files in the current working directory:

- `books.dat`
- `issues.dat`

Data is saved after add/update/remove/issue/return operations and when selecting Save or Exit.

## Rules implemented

- A new book ID must be unique and positive.
- Quantity cannot be negative.
- Issue period is 7 days.
- Fine is Rs. 5 per late day.
- A book with an active issue cannot be removed.
- Book quantity is treated as the total number of copies; active issues are counted when checking availability.
- Book search by title and author is partial and case-insensitive.

## Notes

This is an educational single-user console application. Binary data files are intended for use with the same compiled program/structure definitions. Keep backups of `books.dat` and `issues.dat` if the records are important.
