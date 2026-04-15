#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <iostream>

class Student;
class Course;

class Enrollment {
private:
    Student* student;
    Course* course;
    char grade; // 'A', 'B', etc., or '-' for not graded

public:
    Enrollment(Student* s, Course* c, char g = '-');
    ~Enrollment() = default;

    // Getters
    Student* getStudent() const;
    Course* getCourse() const;
    char getGrade() const;

    // Setters
    void setGrade(char g);

    // Methods
    void display() const;
    std::string toString() const;
    static Enrollment* fromString(const std::string& str, const std::vector<Student*>& students, const std::vector<Course*>& courses);
};

#endif // ENROLLMENT_H