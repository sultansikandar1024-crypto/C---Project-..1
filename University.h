#ifndef UNIVERSITY_H
#define UNIVERSITY_H

#include <vector>
#include <string>
#include <memory>
#include "Student.h"
#include "Faculty.h"
#include "Course.h"
#include "Enrollment.h"

class University {
private:
    std::vector<Student*> students;
    std::vector<Faculty*> faculty;
    std::vector<Course*> courses;
    std::vector<Enrollment*> enrollments;

    // Internal helper
    void removeEnrollment(Enrollment* e);

public:
    University();
    ~University();

    // Student management
    void addStudent(Student* s);
    void removeStudent(int id);
    Student* findStudent(int id) const;

    // Faculty management
    void addFaculty(Faculty* f);
    void removeFaculty(int id);
    Faculty* findFaculty(int id) const;

    // Course management
    void addCourse(Course* c);
    void removeCourse(std::string code);
    Course* findCourse(std::string code) const;

    // Enrollment
    void enrollStudent(int studId, std::string courseCode);
    void assignGrade(int studId, std::string courseCode, char grade);
    Enrollment* findEnrollment(int studId, std::string courseCode) const;

    // Display
    void displayAllStudents() const;
    void displayAllFaculty() const;
    void displayAllCourses() const;
    void displayAllEnrollments() const;

    // File I/O
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif // UNIVERSITY_H