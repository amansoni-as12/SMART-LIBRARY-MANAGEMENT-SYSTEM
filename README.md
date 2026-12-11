# Smart Library Management System

A C-based, menu-driven library management project demonstrating
practical Data Structures and Algorithms (DSA).

## Features

-   Add, display, and delete book records
-   Store Book ID, title, author, total copies, and available copies
-   Singly Linked List for dynamic book-record management
-   Binary Search Tree (BST) using Book ID as the key
-   Linear Search, Binary Search, and BST Search
-   Bubble Sort, Selection Sort, Insertion Sort, and Merge Sort
-   Basic book issue and return inventory updates
-   Binary-file storage to save and reload book records

## Technologies

-   C (C99)
-   GCC compiler
-   Structures, pointers, and dynamic memory allocation
-   File handling
-   Visual Studio Code (recommended editor)

## Project Structure

``` text
Smart-Library-Management-System/
├── src/
│   └── main.c
├── README.md
├── Makefile
└── .gitignore
```

## Getting Started

### 1. Install GCC

Install GCC on Windows using [MSYS2](https://www.msys2.org/), then add
this folder to your Windows PATH:

``` text
C:\msys64\ucrt64\bin
```

### 2. Compile

From the project root, run:

``` bash
gcc -std=c99 -Wall -Wextra src/main.c -o library.exe
```

### 3. Run on Windows PowerShell

``` powershell
.\library.exe
```

The program creates `books.dat` in the current working directory to
store book records.

## DSA Concepts and Complexity

  Algorithm          Average Time   Worst Time
  ---------------- -------------- ------------
  Linear Search              O(n)         O(n)
  Binary Search          O(log n)     O(log n)
  BST Search             O(log n)         O(n)
  Bubble Sort               O(n²)        O(n²)
  Selection Sort            O(n²)        O(n²)
  Insertion Sort            O(n²)        O(n²)
  Merge Sort           O(n log n)   O(n log n)

Binary Search runs on a sorted copy of the book records. The BST is an
ordinary, unbalanced tree, so its worst-case operations can take O(n)
time.

## Current Limitations

This is a DSA-focused console prototype. Issue and return operations
update available-copy counts only. Student accounts, individual
borrowing history, due dates, fine calculation, and a graphical/web
interface are not included in this version.

## Future Improvements

-   Student registration and accounts
-   Individual issue and return history
-   Due-date and fine management
-   GUI or web interface
-   More advanced reporting

## Academic Purpose

Created as a B.Tech academic project to practise C programming, linked
lists, binary search trees, searching, sorting, pointers, dynamic memory
allocation, and file handling.
