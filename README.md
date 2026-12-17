# CS-222 Library Management System

DSA semester project, CS 222. Instructor: Said Nabi.
A console-based library system written in C++.

## Features
- Login and member registration with Guest, Member and Librarian roles
- Add, sort and search books
- Browse categories and related books
- Recently viewed books
- Borrow, return and reserve with a waitlist
- History, undo and file storage

## Data structures used
Arrays, singly and doubly linked lists, stacks, queues,
hash table, tree, graph.

## Project layout
| Path | Contents |
|------|----------|
| `main.cpp` | The complete program. Compile this file. |
| `Asad_Saeed/` | Parts committed by Asad Saeed |
| `Ayaan_Qasim/` | Parts committed by Ayaan Qasim |
| `Michaeel_Farooq/` | Parts committed by Michaeel Farooq |
| `M_Hamza_Khan/` | Parts committed by M. Hamza Khan |

## Code parts in order
| Part | Folder | What it does |
|------|--------|--------------|
| 01 | `Ayaan_Qasim` | Includes, limits, user roles, the Book and Member records, and helper functions for input and text. |
| 02 | `Asad_Saeed` | Hash table for finding records by ID, doubly linked list for history, and linked-list queue for waitlists. |
| 03 | `M_Hamza_Khan` | Array stack for undo, linked stack for recent views, circular array queue, graph edges and the category tree node. |
| 04 | `Michaeel_Farooq` | Adding, checking and printing categories, plus Bubble, Insertion and Merge Sort. |
| 05 | `Ayaan_Qasim` | Recursive binary search for a book ID. |
| 06 | `M_Hamza_Khan` | Start of the Library class: registration, login, adding, sorting and searching books, recent views and issuing. |
| 07 | `Ayaan_Qasim` | Borrow, return, reserve, undo, history, categories, related books and saving to files. |
| 08 | `M_Hamza_Khan` | Loading saved files and creating the sample data. |
| 09 | `Asad_Saeed` | Access checks, menus, screen handling and the browsing options. |
| 10 | `Michaeel_Farooq` | Member and librarian actions, menu choice handling and the login screen. |

## How to run
    g++ -std=c++17 main.cpp -o library
    ./library          (Windows: library.exe)

## Demo logins
Librarian: 1001 / admin123
Member:    1002 / 1234

## Team
| Name            | Reg #   |
|-----------------|---------|
| Asad Saeed      | 2025155 |
| Ayaan Qasim     | 2025163 |
| Michaeel Farooq | 2025578 |
| M. Hamza Khan   | 2025261 |
