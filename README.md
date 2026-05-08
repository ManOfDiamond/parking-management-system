# Smart Parking Management System

This is a C++ assignment for Software Development Fundamentals-II.

## Problem

A smart parking system is made for malls, offices, and airports. It manages:

- vehicle entry and exit
- parking slot allocation for small, medium, and large vehicles
- real-time slot availability
- parking bill calculation
- waiting queue when slot is full
- recent exits using stack

## Concepts Used

- Classes and objects
- Inheritance
- Association, aggregation, and composition
- Linked list for dynamic vehicle records
- Queue using STL for waiting vehicles
- Stack using STL for recent exits
- Template function for sorting and searching
- Exception handling
- Rethrowing exceptions
- Inheritance-based exceptions

## Files

- `smart_parking.cpp` - main C++ source code
- `uml_diagram.puml` - UML class diagram source
- `sample_output.txt` - sample program execution output

## Compile and Run

Open terminal in this folder and run:

```bash
g++ smart_parking.cpp -o smart_parking
./smart_parking
```

On Windows, if using MinGW:

```bash
g++ smart_parking.cpp -o smart_parking.exe
smart_parking.exe
```

## Menu Options

1. Vehicle Entry
2. Vehicle Exit
3. Show Slots
4. Show Parked Vehicles
5. Show Waiting Queue
6. Show Recent Exits
7. Sort Vehicle Numbers
8. Search Vehicle Number
9. Exit Program

## Note

The bill is calculated as Rs. 20 per hour. Minimum 1 hour is charged. If parking time is more than 5 hours, an overstay fine exception is used.
