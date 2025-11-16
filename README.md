
# Spreadsheet Project

## Overview
This is a simple console-based spreadsheet program written in C++. It allows creating, modifying, resizing, displaying, saving, and loading a table of integers.

## Features
- Create a table of arbitrary size.
- Insert values into specific cells.
- Resize the table by adding or removing rows and columns.
- Display the table with neatly formatted columns.
- Save the table to a file.
- Load a table from a file.

## Usage
1. **Compile the program**:

```bash
g++ main.cpp -o spreadsheet
````

2. **Run the program with width and height as arguments**:

```bash
./spreadsheet 3 3
```

3. **Use the menu commands**:

* `I` – Insert a number into a cell. The program will ask for the number, column, and row.
* `P` – Print the table with properly formatted columns.
* `+` – Add columns and rows. The program will ask for the number of columns and rows to add.
* `-` – Remove columns and rows. The program will ask for the number of columns and rows to remove.
* `S` – Save the table to a file. The program will ask for a file name and path.
* `L` – Load a table from a file. The program will ask for the path to the file.
* `Q` – Quit the program.

## File Format

* The program saves tables in a simple CSV-like format with headers storing row and column counts.

## Notes

* Requires a C++ compiler supporting C++11 or later.
* Designed for console use only.
