#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <iostream>

class Faculty; // Forward

class Course {
private:
    std::string code;
    std::string name;
    Faculty* instructor;
    int credits;

public:
    Course(std::string c, std::string n, Faculty* i, int cred);
    ~Course() = default;

    // Getters
    std::string getCode() const;
    std::string getName() const;
    Faculty* getInstructor() const;
    int getCredits() const;

    // Setters
    void setCode(std::string c);
    void setName(std::string n);
    void setInstructor(Faculty* i);
    void setCredits(int cred);

    // Methods
    void display() const;
    std::string toString() const;
    static Course* fromString(const std::string& str, const std::vector<Faculty*>& faculties);
};

#endif // COURSE_H