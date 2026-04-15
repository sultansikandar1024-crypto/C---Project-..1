#include "Enrollment.h"
#include "Student.h"
#include "Course.h"
#include <sstream>
#include <algorithm>

Enrollment::Enrollment(Student* s, Course* c, char g) : student(s), course(c), grade(g) {}

Student* Enrollment::getStudent() const { return student; }
Course* Enrollment::getCourse() const { return course; }
char Enrollment::getGrade() const { return grade; }

void Enrollment::setGrade(char g) { grade = g; }

void Enrollment::display() const {
    std::cout << "Student: " << student->getName() << " (" << student->getId() << ")" << std::endl;
    std::cout << "Course: " << course->getName() << " (" << course->getCode() << ")" << std::endl;
    std::cout << "Grade: " << grade << std::endl;
}

std::string Enrollment::toString() const {
    std::stringstream ss;
    ss << student->getId() << "," << course->getCode() << "," << grade;
    return ss.str();
}

Enrollment* Enrollment::fromString(const std::string& str, const std::vector<Student*>& students, const std::vector<Course*>& courses) {
    std::stringstream ss(str);
    int studId;
    std::string courseCode;
    char grade;
    ss >> studId;
    ss.ignore();
    std::getline(ss, courseCode, ',');
    ss >> grade;
    Student* stud = nullptr;
    Course* cour = nullptr;
    auto sit = std::find_if(students.begin(), students.end(),
                            [studId](Student* s) { return s->getId() == studId; });
    if (sit != students.end()) stud = *sit;
    auto cit = std::find_if(courses.begin(), courses.end(),
                            [courseCode](Course* c) { return c->getCode() == courseCode; });
    if (cit != courses.end()) cour = *cit;
    if (stud && cour) {
        return new Enrollment(stud, cour, grade);
    }
    return nullptr;
}