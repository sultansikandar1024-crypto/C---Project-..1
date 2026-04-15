#ifndef FACULTY_H
#define FACULTY_H

#include "Person.h"
#include <vector>
#include <string>

class Course; // Forward declaration

class Faculty : public Person {
private:
    std::string department;
    std::vector<Course*> courses;

public:
    Faculty(std::string n, int i, std::string e, std::string d);
    ~Faculty();

    // Getters
    std::string getDepartment() const;
    const std::vector<Course*>& getCourses() const;

    // Setters
    void setDepartment(std::string d);

    // Methods
    void addCourse(Course* c);
    void removeCourse(Course* c);

    // Override
    void display() const override;
    std::string toString() const override;
    static Faculty* fromString(const std::string& str);
};

#endif // FACULTY_H