
# Student Record Management System (C++)

A menu-driven console-based application developed using C++ to manage student records efficiently. The project demonstrates core C++ programming concepts, Object-Oriented Programming (OOP), STL, file handling, and basic software development practices.

## Features

- Add new student records
- Display all student records
- Search for students by ID
- Update existing student records
- Delete student records
- Sort records by name or marks
- Validate student IDs, names, courses, and marks
- Store records in a text file for data persistence
- Handle invalid inputs and file-related errors

## Technologies Used

- **Language:** C++
- **Standard:** C++17
- **STL:** Vector, Algorithm
- **File Handling:** ifstream, ofstream
- **Concepts:** OOP, Encapsulation, Exception Handling, Input Validation

## C++ Concepts Implemented

- Classes and Objects
- Encapsulation
- Standard Template Library (STL)
- Pointers and Functions
- Searching and Sorting Algorithms
- File Handling
- Exception Handling
- Input Validation
- Separation of Responsibilities

## Project Structure

```text
Student-Record-Management-System/
│
├── main.cpp
├── students.txt
└── README.md
```

## Requirements

- C++ compiler supporting C++17
- GCC, MinGW, or Clang
- VS Code or any C++ compatible IDE

## Installation and Execution

### 1. Clone the Repository

```bash
git clone https://github.com/iampratikx/Student-Record-Management-System.git
```

### 2. Navigate to the Project Directory

```bash
cd Student-Record-Management-System
```

### 3. Compile the Program

**Windows (MinGW):**

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o student_records.exe
```

**Linux / macOS:**

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o student_records
```

### 4. Run the Application

**Windows:**

```bash
student_records.exe
```

**Linux / macOS:**

```bash
./student_records
```

## Data Storage

Student records are stored locally in `students.txt`.

Each record follows this format:

```text
ID|Name|Course|Marks
```

The application loads previously saved records when restarted, ensuring data persistence.

**Note:** The `|` character should not be used in student names or course names.

## How to Test

1. Run the application.
2. Select the option to add a student.
3. Enter student ID, name, course, and marks (0–100).
4. Display and search for the student record.
5. Update the student's information.
6. Delete a student record.
7. Restart the application and verify data persistence.

## Future Enhancements

- Implement unit testing.
- Integrate a database using SQLite or MySQL.
- Add role-based authentication.
- Implement CSV export functionality.

## Author

**Pratik Chavan**

- GitHub: [iampratikx](https://github.com/iampratikx)
