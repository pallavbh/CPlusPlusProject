# Student Management System

A simple C++ console-based student management application that allows users to add, update, view, search, mark attendance for, and delete student records.

## Project Overview

This project was developed as a second-semester C++ project for the College of Information Technology and Engineering. It demonstrates concepts such as:

- Classes and objects
- Inheritance
- File handling
- Exception handling
- Vectors and STL
- Input validation
- Menu-driven console application design

## Features

- Add new student records
- Update existing student information
- View all student records
- Search a student by ID
- Mark attendance for all students
- Delete a student record
- Save and load data from a text file

## Files

- StudentManagement.cpp - Main source code for the application
- students.txt - Text file used to store student records
- README.md - Project documentation

## How to Run

### On Windows (using g++)

1. Open the project folder in a terminal.
2. Compile the program:

```bash
g++ StudentManagement.cpp -o StudentManagement
```

3. Run the program:

```bash
StudentManagement.exe
```

### On Linux/macOS

```bash
g++ StudentManagement.cpp -o StudentManagement
./StudentManagement
```

## Menu Options

When the program starts, you will see a menu with these options:

1. Add Student
2. Update Student
3. View Students
4. Search Student
5. Mark Attendance
6. Delete Student
7. Exit

## Notes

- Student data is stored in students.txt.
- Each student must have a unique ID.
- Attendance is recorded as attended days out of total days.

## Author

- Pallav Bhattarai

## Course

- BCA-IT 2nd Semester
