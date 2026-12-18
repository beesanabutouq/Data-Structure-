# University Course Registration System

**Course:** COMP2421 – Data Structures and Algorithms · Language: **C**

A console program that manages students' course registrations. Enrollment records are loaded from a text file into an **AVL tree** (keyed by student ID), and the same data can then be copied into a **hash table** that uses **open addressing**. A student can have several registrations (courses), which are stored together under the same student.

## Data Structures Used

| Structure | Used for |
|-----------|----------|
| **AVL tree** | Stores one node per student, ordered by **student ID**. Self-balances with single and double rotations on insert and delete, so operations stay `O(log n)`. |
| **Singly linked list** | Stores the courses of each student (code, title, credit hours, semester), so a student can have any number of registrations. |
| **Hash table (open addressing)** | Table of 101 slots. Each slot is `EMPTY`, `OCCUPIED` or `DELETED`. Collisions are resolved with **linear probing**. |

**Hash function:** `index = student_id % 101`, then `(index + 1) % 101` on collision.

## Features

**AVL tree operations (main menu)**
1. Load data from `reg.txt`
2. Insert a new registration (if the student ID already exists, the new courses are added to that student)
3. Find a student by name and update their information (name, ID, major or courses)
4. List all students registered in a given course
5. Delete a student by ID
6. Open the hash table menu
7. Print all students (in-order traversal)
8. Exit

**Hash table operations**
- Print the whole table (including empty and deleted slots)
- Print the table size
- Print the hash function in use
- Insert a new record
- Search for a student by name
- Delete a record
- Save the table back to `reg.txt`

## Input File Format

The program reads `reg.txt`, one registration per line, fields separated by `#`:

```
Student Name#Student ID#Major#Course Code#Course Title#Credit Hours#Semester
```

Example:

```
Sara Mahmoud#1223121#Computer Science#COMP242#Operating Systems#3#Fall 2024
Tareq Hasan#1233333#Business Administration#BUSA120#Marketing Principles#3#Spring 2025
```

Place `reg.txt` in the same folder as the program. Lines for the same student ID are merged into one student with several courses.

## How to Run

```bash
gcc main.c -o registration
./registration        # on Windows: registration.exe
```

Start with option **1** to load `reg.txt`.

## Project Structure

```
project2-course-registration/
├── README.md
├── main.c
└── reg.txt          # input data
```

## Author
**Beesan Abutouq** – 1230819
