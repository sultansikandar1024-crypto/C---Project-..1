#include "Faculty.h"
#include "Course.h" // Include here
#include <sstream>
#include <iostream>

Faculty::Faculty(std::string n, int i, std::string e, std::string d)
    : Person(n, i, e), department(d) {}

Faculty::~Faculty() {
    // Courses managed elsewhere
}

std::string Faculty::getDepartment() const { return department; }
const std::vector<Course*>& Faculty::getCourses() const { return courses; }

void Faculty::setDepartment(std::string d) { department = d; }

void Faculty::addCourse(Course* c) {
    courses.push_back(c);
}

void Faculty::removeCourse(Course* c) {
    auto it = std::find(courses.begin(), courses.end(), c);
    if (it != courses.end()) {
        courses.erase(it);
    }
}

void Faculty::display() const {
    Person::display();
    std::cout << "Department: " << department << std::endl;
    std::cout << "Courses: " << courses.size() << std::endl;
}

std::string Faculty::toString() const {
    std::stringstream ss;
    ss << "Faculty," << Person::toString() << "," << department;
    return ss.str();
}

Faculty* Faculty::fromString(const std::string& str) {
    std::stringstream ss(str);
    std::string type, name, email, department;
    int id;
    std::getline(ss, type, ',');
    std::getline(ss, name, ',');
    ss >> id;
    ss.ignore();
    std::getline(ss, email, ',');
    std::getline(ss, department);
    return new Faculty(name, id, email, department);
}