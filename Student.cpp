#include "Student.h"
#include "Enrollment.h" // Include here since forward declared
#include <sstream>
#include <iostream>

Student::Student(std::string n, int i, std::string e, std::string m, int y)
    : Person(n, i, e), major(m), year(y) {}

Student::~Student() {
    // Note: Enrollments are managed elsewhere, don't delete here
}

std::string Student::getMajor() const { return major; }
int Student::getYear() const { return year; }
const std::vector<Enrollment*>& Student::getEnrollments() const { return enrollments; }

void Student::setMajor(std::string m) { major = m; }
void Student::setYear(int y) { year = y; }

void Student::addEnrollment(Enrollment* e) {
    enrollments.push_back(e);
}

void Student::removeEnrollment(Enrollment* e) {
    auto it = std::find(enrollments.begin(), enrollments.end(), e);
    if (it != enrollments.end()) {
        enrollments.erase(it);
    }
}

void Student::display() const {
    Person::display();
    std::cout << "Major: " << major << std::endl;
    std::cout << "Year: " << year << std::endl;
    std::cout << "Enrollments: " << enrollments.size() << std::endl;
}

std::string Student::toString() const {
    std::stringstream ss;
    ss << "Student," << Person::toString() << "," << major << "," << year;
    return ss.str();
}

Student* Student::fromString(const std::string& str) {
    std::stringstream ss(str);
    std::string type, name, email, major;
    int id, year;
    std::getline(ss, type, ',');
    std::getline(ss, name, ',');
    ss >> id;
    ss.ignore(); // comma
    std::getline(ss, email, ',');
    std::getline(ss, major, ',');
    ss >> year;
    return new Student(name, id, email, major, year);
}