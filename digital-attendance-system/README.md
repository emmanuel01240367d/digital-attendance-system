# Digital Attendance System

This project implements a digital attendance system for hour-based lectures using C++.

## Features
- Student Management (Register, View, Search)
- Attendance Session Management (Create, Mark, Update)
- Reports and Summaries
- Persistent File Storage

## How to Compile and Run

To compile the program, navigate to the `digital-attendance-system` directory in your terminal and run:
```bash
g++ -o digital-attendance-system main.cpp -lstdc++fs
```

To run the compiled program:
```bash
./digital-attendance-system
```

## Project Structure
- `main.cpp`: Contains all the C++ source code for the application.
- `students.txt`: Stores student records. This file is automatically created if it doesn't exist.
- `session_COURSECODE_YYYY-MM-DD.txt`: Stores attendance session records. A new file is created for each session, e.g., `session_EEE227_2026-02-22.txt`.

## Usage

Upon running the program, you will be presented with a main menu:

1.  **Student Management**: Allows you to add new students, view all registered students, and search for students by their index number. Student data is saved to `students.txt`.
2.  **Attendance Session Management**: Enables you to create new lecture sessions, mark attendance for students in the current session, update existing attendance records, view the attendance list for the current session, and see a summary of attendance statuses. Session data is saved to a dedicated file for each session.
3.  **Reports and Summary**: Displays the attendance list and summary for the currently loaded session.
4.  **Exit**: Terminates the program.

The program automatically loads student data from `students.txt` and attempts to load the most recently created attendance session file upon startup to ensure data persistence.
