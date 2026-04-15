#include "University.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <sstream>

University::University() {}

University::~University() {
    for (auto p : students) delete p;
    for (auto p : faculty) delete p;
    for (auto p : courses) delete p;
    for (auto p : enrollments) delete p;
}

void University::addStudent(Student* s) {
    students.push_back(s);
}

void University::removeStudent(int id) {
    auto it = std::find_if(students.begin(), students.end(),
                           [id](Student* s) { return s->getId() == id; });
    if (it != students.end()) {
        // Remove enrollments
        for (auto e : (*it)->getEnrollments()) {
            removeEnrollment(e);
        }
        delete *it;
        students.erase(it);
    }
}

Student* University::findStudent(int id) const {
    auto it = std::find_if(students.begin(), students.end(),
                           [id](Student* s) { return s->getId() == id; });
    return it != students.end() ? *it : nullptr;
}

void University::addFaculty(Faculty* f) {
    faculty.push_back(f);
}

void University::removeFaculty(int id) {
    auto it = std::find_if(faculty.begin(), faculty.end(),
                           [id](Faculty* f) { return f->getId() == id; });
    if (it != faculty.end()) {
        // Remove courses
        for (auto c : (*it)->getCourses()) {
            removeCourse(c->getCode());
        }
        delete *it;
        faculty.erase(it);
    }
}

Faculty* University::findFaculty(int id) const {
    auto it = std::find_if(faculty.begin(), faculty.end(),
                           [id](Faculty* f) { return f->getId() == id; });
    return it != faculty.end() ? *it : nullptr;
}

void University::addCourse(Course* c) {
    courses.push_back(c);
    if (c->getInstructor()) {
        c->getInstructor()->addCourse(c);
    }
}

void University::removeCourse(std::string code) {
    auto it = std::find_if(courses.begin(), courses.end(),
                           [code](Course* c) { return c->getCode() == code; });
    if (it != courses.end()) {
        // Remove enrollments
        auto eit = std::remove_if(enrollments.begin(), enrollments.end(),
                                  [code](Enrollment* e) { return e->getCourse()->getCode() == code; });
        for (auto e = eit; e != enrollments.end(); ++e) {
            delete *e;
        }
        enrollments.erase(eit, enrollments.end());
        if ((*it)->getInstructor()) {
            (*it)->getInstructor()->removeCourse(*it);
        }
        delete *it;
        courses.erase(it);
    }
}

Course* University::findCourse(std::string code) const {
    auto it = std::find_if(courses.begin(), courses.end(),
                           [code](Course* c) { return c->getCode() == code; });
    return it != courses.end() ? *it : nullptr;
}

void University::enrollStudent(int studId, std::string courseCode) {
    Student* s = findStudent(studId);
    Course* c = findCourse(courseCode);
    if (s && c) {
        Enrollment* e = new Enrollment(s, c);
        enrollments.push_back(e);
        s->addEnrollment(e);
    } else {
        std::cout << "Student or Course not found." << std::endl;
    }
}

void University::assignGrade(int studId, std::string courseCode, char grade) {
    Enrollment* e = findEnrollment(studId, courseCode);
    if (e) {
        e->setGrade(grade);
    } else {
        std::cout << "Enrollment not found." << std::endl;
    }
}

Enrollment* University::findEnrollment(int studId, std::string courseCode) const {
    auto it = std::find_if(enrollments.begin(), enrollments.end(),
                           [studId, courseCode](Enrollment* e) {
                               return e->getStudent()->getId() == studId &&
                                      e->getCourse()->getCode() == courseCode;
                           });
    return it != enrollments.end() ? *it : nullptr;
}

void University::displayAllStudents() const {
    for (auto s : students) {
        s->display();
        std::cout << std::endl;
    }
}

void University::displayAllFaculty() const {
    for (auto f : faculty) {
        f->display();
        std::cout << std::endl;
    }
}

void University::displayAllCourses() const {
    for (auto c : courses) {
        c->display();
        std::cout << std::endl;
    }
}

void University::displayAllEnrollments() const {
    for (auto e : enrollments) {
        e->display();
        std::cout << std::endl;
    }
}

void University::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        std::cout << "Error opening file for writing." << std::endl;
        return;
    }
    for (auto f : faculty) {
        file << f->toString() << std::endl;
    }
    for (auto c : courses) {
        file << c->toString() << std::endl;
    }
    for (auto s : students) {
        file << s->toString() << std::endl;
    }
    for (auto e : enrollments) {
        file << e->toString() << std::endl;
    }
    file.close();
}

void University::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cout << "Error opening file for reading." << std::endl;
        return;
    }
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string type;
        std::getline(ss, type, ',');
        if (type == "Faculty") {
            Faculty* f = Faculty::fromString(line);
            if (f) addFaculty(f);
        } else if (type == "Course") {
            Course* c = Course::fromString(line, faculty);
            if (c) addCourse(c);
        } else if (type == "Student") {
            Student* s = Student::fromString(line);
            if (s) addStudent(s);
        } else {
            // Enrollment
            Enrollment* e = Enrollment::fromString(line, students, courses);
            if (e) {
                enrollments.push_back(e);
                e->getStudent()->addEnrollment(e);
            }
        }
    }
    file.close();
}

// Helper to remove enrollment
void University::removeEnrollment(Enrollment* e) {
    auto it = std::find(enrollments.begin(), enrollments.end(), e);
    if (it != enrollments.end()) {
        enrollments.erase(it);
        delete e;
    }
}