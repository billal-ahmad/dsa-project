# Customer Service Module Project

This project implements a Customer Service Module for tracking users and their complaints using data structures like doubly linked lists, red-black trees, and heaps.

## Group Members
- Bilal Ahmad (24L-3090)
- Muhammad Usman (24L-3069)

## Work Division
- Bilal Ahmad: Implemented the Red-Black tree template, UserList class with indices, and complaint priority queue.
- Muhammad Usman: Designed the User and Complaint structs, main program, and documentation.

## Files

- `User.h`: Defines the User struct.
- `UserList.h` / `UserList.cpp`: Manages the user list with indices.
- `RBTree.h`: Template-based Red-Black tree implementation.
- `Complaint.h`: Defines the Complaint struct.
- `PriorityQueue.h` / `PriorityQueue.cpp`: Priority queue for complaints using heap.
- `main.cpp`: Sample main program demonstrating functionality.

## Compilation

Use g++ to compile:

```
g++ main.cpp UserList.cpp PriorityQueue.cpp -o main.exe
```

## Running

Execute the program:

```
./main.exe
```

## Features

- User management: Insert, search, delete users.
- Indices: Create and use indices on user name, email, country, type.
- Complaint management: Register complaints with priority based on user type, service highest priority, display by user or country.

## Troubleshooting

- Ensure all .h and .cpp files are in the same directory.
- If compilation fails, check for missing includes or syntax errors.
- The program uses C++ standard library; ensure a compatible compiler.
