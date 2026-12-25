# Inverted Search

An inverted index search engine written in C. It reads a set of text files, builds a database that maps every word to the files it appears in (and how many times), and lets you search, update and save that database from a menu.

## Table of Contents

- [1. About the Project](#1-about-the-project)
- [2. Features](#2-features)
- [3. What is an Inverted Index?](#3-what-is-an-inverted-index)
- [4. Data Structures Used](#4-data-structures-used)
- [5. Project Structure](#5-project-structure)
- [6. Build and Run](#6-build-and-run)
- [7. Menu Options](#7-menu-options)
- [8. Sample Test Files](#8-sample-test-files)
- [9. Sample Database](#9-sample-database)
- [10. Backup File Format](#10-backup-file-format)
- [11. Validation and Error Handling](#11-validation-and-error-handling)
- [12. Troubleshooting](#12-troubleshooting)
- [13. Author](#13-author)

---

## 1. About the Project

Inverted Search is a Data Structures project. Instead of scanning every file for a word each time you search, the program reads all the files once and stores, for every word, the list of files that contain it. Searching a word is then a direct lookup.

The input is one or more `.txt` files passed through command-line arguments.

[Back to top](#inverted-search)

## 2. Features

- Accepts multiple text files through command-line arguments
- Validates files before use (the file must exist, be a `.txt` file and not be empty)
- Creates the database from the valid files
- Displays the whole database
- Searches for a word and shows the files it appears in with the count per file
- Updates the database with more files later
- Saves the database to a backup `.txt` file and reloads it at the next start
- Stops with an error if every file passed on the command line is invalid

[Back to top](#inverted-search)

## 3. What is an Inverted Index?

A normal index maps a file to the words inside it. An inverted index does the opposite: it maps a **word** to the **files** that contain it.

| Word | Files containing it |
|------|---------------------|
| project | file1.txt |
| working | file2.txt |
| man | file3.txt |

Because each word points straight to its files, a search does not need to read the files again.

[Back to top](#inverted-search)

## 4. Data Structures Used

| Structure | Purpose |
|-----------|---------|
| Singly linked list (`Slist`) | Stores the valid file names from the command line |
| Hash table (array of size 26) | Each index holds the words starting with one letter |
| Main node (`Mainnode_t`) | One node per unique word; holds the word, the number of files and a link to its sub list |
| Sub node (`Subnode_t`) | One node per file the word appears in; holds the file name and the word count in that file |

### Hash table layout

- The array has **26 indexes**, one for each letter (`a` = 0 ... `z` = 25).
- A word is placed in the index of its first letter.
- Words that start with a number or a special character go to the **last** index.

```
index 0  (a)  -> main node -> main node -> ...
index 1  (b)  -> main node -> ...
...
index 25 (z / others) -> main node -> ...

main node -> sub node (file1.txt, 2) -> sub node (file3.txt, 1)
```

[Back to top](#inverted-search)

## 5. Project Structure

```
InvertedSearch/
├── Makefile
├── README.md
├── inverted.h               # structures (Slist, Subnode_t, Mainnode_t) and function declarations
├── main.c                   # command-line handling and the menu loop
├── create_database.c        # option 1 - create the database
├── display_database.c       # option 2 - display the database
├── search_word_database.c   # option 3 - search a word
├── update_database.c        # option 4 - update the database with another file
├── save_database.c          # option 5 - save the database to a backup file
├── file1.txt                # sample test file
├── file2.txt                # sample test file
└── file3.txt                # sample test file
```

[Back to top](#inverted-search)

## 6. Build and Run

### Requirements

- Linux (or any system with `gcc` and `make`)

### Build

From inside the project folder:

```
make
```

This compiles all the `.c` files and creates the executable `inverted`.

To remove the build output:

```
make clean
```

### Run

Pass the text files as command-line arguments:

```
./inverted file1.txt file2.txt file3.txt
```

At start-up the program asks:

```
Enter backup file to load or 0 to skip
```

- Enter `0` for a fresh start.
- Enter the name of a previously saved backup file to load that database.

[Back to top](#inverted-search)

## 7. Menu Options

| Option | Operation | Description |
|--------|-----------|-------------|
| 1 | Create database | Reads every valid file and builds the hash table |
| 2 | Display database | Prints every word with its file count and, for each file, the file name and word count |
| 3 | Search | Asks for a word and shows the files it is in, with the count in each file |
| 4 | Update database | Adds the words of another file to the existing database |
| 5 | Save and exit | Writes the whole database to a `.txt` backup file and exits |
| 6 | Exit | Exits the program directly, without saving (handled in `main.c`) |

[Back to top](#inverted-search)

## 8. Sample Test Files

These three files are used to test the project.

| File | Content |
|------|---------|
| `file1.txt` | `Hi this file to test inverted search project` |
| `file2.txt` | `Is it working properly` |
| `file3.txt` | `yes man Yes` |

Run with:

```
./inverted file1.txt file2.txt file3.txt
```

[Back to top](#inverted-search)

## 9. Sample Database

After option 1 is run on the three sample files, the database holds the words below. Every word here appears once in one file.

| Index | FileCount | Word | WordCount | FileName |
|-------|-----------|------|-----------|----------|
| 5 | 1 | file | 1 | file1.txt |
| 7 | 1 | Hi | 1 | file1.txt |
| 8 | 1 | inverted | 1 | file1.txt |
| 8 | 1 | Is | 1 | file2.txt |
| 8 | 1 | it | 1 | file2.txt |
| 12 | 1 | man | 1 | file3.txt |
| 15 | 1 | project | 1 | file1.txt |
| 15 | 1 | properly | 1 | file2.txt |
| 18 | 1 | search | 1 | file1.txt |
| 19 | 1 | this | 1 | file1.txt |
| 19 | 1 | to | 1 | file1.txt |
| 19 | 1 | test | 1 | file1.txt |
| 22 | 1 | working | 1 | file2.txt |
| 24 | 1 | yes | 1 | file3.txt |
| 24 | 1 | Yes | 1 | file3.txt |

This table is an illustration. The order of words inside one index depends on the order in which they were inserted.

### Search example

Searching for `project` (option 3) shows that the word is present in one file, `file1.txt`, with a count of 1.

[Back to top](#inverted-search)

## 10. Backup File Format

Option 5 saves the database to a `.txt` file whose name you enter (it must end in `.txt`). The format is:

- A line `#:<index>` for every non-empty index of the hash table.
- Below it, one line per word in the form:

```
word:file_count:file_name:word_count:file_name:word_count:...:#
```

Example (illustrative):

```
#:15
project:1:file1.txt:1:#
properly:1:file2.txt:1:#
```

A backup file must start with `#:`. A file that does not is rejected when you try to load it.

[Back to top](#inverted-search)

## 11. Validation and Error Handling

- Only `.txt` files are accepted.
- A file that does not exist, is empty or has the wrong extension is skipped, and the program tells you why.
- If **every** file given on the command line is invalid, the program prints an error and stops.
- Duplicate file names on the command line are not added twice.
- A backup file that does not start with `#:` is rejected.
- The save file name must end in `.txt`.

[Back to top](#inverted-search)

## 12. Troubleshooting

| Problem | Fix |
|---------|-----|
| `make: *** No targets specified and no makefile found` | Run `make` from the folder that contains the `Makefile` |
| `missing separator` | The command lines in the Makefile must start with a Tab, not spaces |
| `undefined reference to ...` | A `.c` file is missing from the folder, or a function is declared but not defined |
| `No such file` when running | Run `make` first, then use `./inverted` |
| Program exits immediately | Check that the file names you passed exist and are valid `.txt` files |

[Back to top](#inverted-search)

## 13. Author

More Pranav[www.linkedin.com/in/more-pranav-b98290381]

[Back to top](#inverted-search)
