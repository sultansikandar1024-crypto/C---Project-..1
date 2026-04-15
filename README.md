# University Management System

This is a comprehensive C++ project implementing a University Management System using Object-Oriented Programming (OOP) concepts. It is designed for 2nd semester students to demonstrate inheritance, polymorphism, encapsulation, and abstraction.

## Features

- **Student Management**: Add, remove, and display students with details like name, ID, email, major, and year.
- **Faculty Management**: Manage faculty members with department information.
- **Course Management**: Create courses with codes, names, instructors, and credits.
- **Enrollment System**: Enroll students in courses and assign grades.
- **Data Persistence**: Save and load data to/from text files.
- **Menu-Driven Interface**: User-friendly console-based menu for all operations.

## OOP Concepts Used

- **Inheritance**: `Student` and `Faculty` inherit from `Person`.
- **Polymorphism**: Virtual functions like `display()` and `toString()`.
- **Encapsulation**: Private data members with public getters/setters.
- **Abstraction**: Abstract base class `Person` with pure virtual functions.

## How to Compile and Run

### Prerequisites
- C++ compiler (e.g., g++ on Linux/Windows with MinGW)
- Standard C++ libraries

### Compilation
Use the following command to compile all source files:

```
g++ -o university main.cpp Person.cpp Student.cpp Faculty.cpp Course.cpp Enrollment.cpp University.cpp
```

Alternatively, using CMake:

```
mkdir build
cd build
cmake ..
make
```

### Running the Program
Execute the compiled program:

```
./university
```

On Windows, use:

```
university.exe
```

## Usage

1. Run the program.
2. Choose options from the menu to add students, faculty, courses, enroll students, assign grades, etc.
3. Use options 10 and 11 to save/load data for persistence.

## File Structure

- `Person.h/cpp`: Base class for persons.
- `Student.h/cpp`: Derived class for students.
- `Faculty.h/cpp`: Derived class for faculty.
- `Course.h/cpp`: Class for courses.
- `Enrollment.h/cpp`: Class for enrollments.
- `University.h/cpp`: Main management class.
- `main.cpp`: Entry point with menu interface.
- `README.md`: This documentation.

## Example Usage

- Add a student: Choose 1, enter details.
- Add a course: Choose 3, enter code, name, instructor ID, credits.
- Enroll: Choose 4, enter student ID and course code.
- Assign grade: Choose 5, enter student ID, course code, grade.

This project is reliable, efficient, and practical for managing university data.