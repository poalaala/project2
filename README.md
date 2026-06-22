# Student Score Management System

GitHub repository: https://github.com/poalaala/project2

This project is the week 2 integrated C++ STL mini project for the self-learning assignment. It uses `struct`, `vector`, `sort`, searching, statistics, and template functions to manage student score data.

## Files

- `main.cpp`: C++17 source code for the student score management system.
- `README.md`: Project description and compile instructions.
- `report.md`: Learning report for the assignment.

## Features

1. Add student data.
2. List all students.
3. Sort students by score from high to low.
4. Search a student by ID.
5. Show score statistics, including average, highest score, lowest score, passed count, and failed count.

## STL And Template Usage

- `vector<Student>` stores all student records.
- `sort()` orders students by score.
- Range-based `for` loops traverse the student list.
- `getMax` and `getMin` are template functions used in score statistics.

## Compile And Run

```bash
g++ -std=c++17 main.cpp -o main
./main
```

On Windows PowerShell:

```powershell
g++ -std=c++17 main.cpp -o main.exe
.\main.exe
```

## Sample Input Flow

```text
1
S001
Alice
95
1
S002
Bob
58
2
5
0
```

## Repository Note

The repository should be public so the teacher or teaching assistant can open and grade it:

https://github.com/poalaala/project2
