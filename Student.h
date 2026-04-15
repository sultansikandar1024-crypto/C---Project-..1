#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include <vector>
#include <string>

class Enrollment; // Forward declaration

class Student : public Person {
private:
    std::string major;
    int year;
    std::vector<Enrollment*> enrollments;

public:
    Student(std::string n, int i, std::string e, std::string m, int y);
    ~Student();

    // Getters
    std::string getMajor() const;
    int getYear() const;
    const std::vector<Enrollment*>& getEnrollments() const;

    // Setters
    void setMajor(std::string m);
    void setYear(int y);

    // Methods
    void addEnrollment(Enrollment* e);
    void removeEnrollment(Enrollment* e);

    // Override
    void display() const override;
    std::string toString() const override;
    static Student* fromString(const std::string& str);
};

#endif // STUDENT_H