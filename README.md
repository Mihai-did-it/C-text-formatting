# Text Formatter

A C-based text formatting utility that processes words from an input file and formats them according to specified alignment styles and line width constraints.

## Overview

This program reads words from an input file, stores them in a custom linked list ADT (Abstract Data Type), and then formats them with various alignment options (left, right, or center) to a specified line width.

## Features

- **Linked List ADT**: Custom implementation of a generic linked list that can store any data type
- **Left Alignment (L)**: Aligns text to the left margin with words separated by spaces
- **Right Alignment (R)**: Aligns text to the right margin by padding with leading spaces
- **Center Alignment (C)**: Centers text within the specified line width
- **Dynamic Memory Management**: Proper allocation and deallocation of memory for word storage

## Usage

The program operates interactively with the following workflow:

1. **Input Phase**: Provide the name of the input file (should be `.in` format)
2. **Processing Phase**: Enter formatting commands

### Command Format

```
format
<alignment> <width>
```

Where:
- `<alignment>` is one of:
  - `L` - Left align
  - `R` - Right align
  - `C` - Center align
- `<width>` is the maximum character width per line (integer)

Output files are generated with the naming convention: `<filename>.<alignment><width>`

### Example

```
input.in
format
L 80
format
R 60
quit
```

## Building

Use the provided Makefile:

```bash
make          # Build the program
make clean    # Remove compiled binaries
```

## Files

- **formatter.c** - Main program logic for reading input and processing formatting commands
- **List.c** - Implementation of the linked list ADT
- **List.h** - Header file defining the List ADT interface
- **Makefile** - Build configuration

## List ADT API

### Constructors & Destructors

- `ListPtr createList(void (*dataPrinter)(void *data))` - Create a new list
- `void destroyList(ListPtr *pL)` - Free all memory used by the list

### Access Functions

- `int lengthList(ListPtr L)` - Get the number of elements in the list
- `void printList(ListPtr L)` - Print all elements in the list
- `void* getList(ListPtr L, int i)` - Get data at index i (0-based)

### Manipulation Functions

- `bool appendList(ListPtr L, void *data)` - Add an element to the end of the list
- `void* deleteList(ListPtr L, int i)` - Remove and return element at index i

## Implementation Notes

- The List ADT uses a generic `void*` pointer to store any type of data
- Custom printer functions can be provided to handle different data types
- Memory is dynamically allocated for each word as it's read from the input file
- The program validates input files and handles formatting edge cases

## Error Handling

- Validates that the input file can be opened
- Checks that word lengths don't exceed the specified line width
- Validates alignment commands before processing
- Returns appropriate error messages for invalid operations
