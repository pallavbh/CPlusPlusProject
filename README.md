# Student Management System

A C++ console application for managing student records, academic marks, and attendance in a simple menu-driven system.

## Project Overview

This project was developed as a second-semester C++ assignment. 
    It demonstrates the use of:

- Object-Oriented Programming with classes and encapsulation
- File handling for persistent storage
- Input validation and exception handling
- Vectors and STL containers
- A menu-driven console user interface

## Features

- Add new student records
- Update student ID, name, marks, or attendance
- View all students in tabular format
- Search a student by ID
- Mark attendance for each student
- Delete a student record
- Automatically save and load data from students.txt

## Project Structure

The current implementation is contained in a single C++ source file:

- StudentManagement.cpp - all classes, menu logic, validation, search, file I/O, and attendance handling
- students.txt - persistent student data storage

## How to Run

Compile and run the program from the project folder:

```bash
g++ -std=c++17 -Wall -O2 StudentManagement.cpp -o student_mgmt
./student_mgmt
```

## Menu Options

When the program starts, the following menu appears:

1. Add Student
2. Update Student
3. View Students
4. Search Student
5. Mark Attendance
6. Delete Student
7. Exit

## Data Rules

- Each student must have a unique positive ID.
- Student names cannot be empty and cannot contain the pipe character `|`.
- Marks must be between 0 and 100.
- Attendance is stored as attended days vs total days.
- Records are saved to students.txt when updates are made or when the program exits.

## Notes

- The project stores all student records in a pipe-delimited text file.
- Attendance is calculated as a percentage for display.
- The program uses vector-based in-memory storage and loads the saved data automatically on startup.

## Author

- Jenish Bhandari
- Pallav Bhattarai
- Unish Rizal

## Course

- BCA-IT 2nd Semester

## College

- College of Information Technology and Engineering

## University

- Purbanchal University
