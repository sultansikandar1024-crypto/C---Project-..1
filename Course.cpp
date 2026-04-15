#include "Course.h"
#include "Faculty.h"
#include <sstream>
#include <algorithm>

Course::Course(std::string c, std::string n, Faculty* i, int cred)
    : code(c), name(n), instructor(i), credits(cred) {}

std::string Course::getCode() const { return code; }
std::string Course::getName() const { return name; }
Faculty* Course::getInstructor() const { return instructor; }
int Course::getCredits() const { return credits; }

void Course::setCode(std::string c) { code = c; }
void Course::setName(std::string n) { name = n; }
void Course::setInstructor(Faculty* i) { instructor = i; }
void Course::setCredits(int cred) { credits = cred; }

void Course::display() const {
    std::cout << "Code: " << code << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Credits: " << credits << std::endl;
    if (instructor) {
        std::cout << "Instructor: " << instructor->getName() << std::endl;
    } else {
        std::cout << "Instructor: None" << std::endl;
    }
}

std::string Course::toString() const {
    std::stringstream ss;
    ss << code << "," << name << "," << (instructor ? std::to_string(instructor->getId()) : "0") << "," << credits;
    return ss.str();
}

Course* Course::fromString(const std::string& str, const std::vector<Faculty*>& faculties) {
    std::stringstream ss(str);
    std::string code, name, instrIdStr;
    int credits, instrId;
    std::getline(ss, code, ',');
    std::getline(ss, name, ',');
    std::getline(ss, instrIdStr, ',');
    ss >> credits;
    instrId = std::stoi(instrIdStr);
    Faculty* instr = nullptr;
    if (instrId != 0) {
        auto it = std::find_if(faculties.begin(), faculties.end(),
                               [instrId](Faculty* f) { return f->getId() == instrId; });
        if (it != faculties.end()) {
            instr = *it;
        }
    }
    return new Course(code, name, instr, credits);
}