#include "University.h"
#include <iostream>
#include <string>
#include <limits>

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    University uni;
    int choice;
    do {
        std::cout << "\nUniversity Management System\n";
        std::cout << "1. Add Student\n";
        std::cout << "2. Add Faculty\n";
        std::cout << "3. Add Course\n";
        std::cout << "4. Enroll Student in Course\n";
        std::cout << "5. Assign Grade\n";
        std::cout << "6. Display All Students\n";
        std::cout << "7. Display All Faculty\n";
        std::cout << "8. Display All Courses\n";
        std::cout << "9. Display All Enrollments\n";
        std::cout << "10. Save Data\n";
        std::cout << "11. Load Data\n";
        std::cout << "12. Exit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;
        clearInput();

        switch (choice) {
            case 1: {
                std::string name, email, major;
                int id, year;
                std::cout << "Enter name: ";
                std::getline(std::cin, name);
                std::cout << "Enter ID: ";
                std::cin >> id;
                clearInput();
                std::cout << "Enter email: ";
                std::getline(std::cin, email);
                std::cout << "Enter major: ";
                std::getline(std::cin, major);
                std::cout << "Enter year: ";
                std::cin >> year;
                clearInput();
                uni.addStudent(new Student(name, id, email, major, year));
                break;
            }
            case 2: {
                std::string name, email, dept;
                int id;
                std::cout << "Enter name: ";
                std::getline(std::cin, name);
                std::cout << "Enter ID: ";
                std::cin >> id;
                clearInput();
                std::cout << "Enter email: ";
                std::getline(std::cin, email);
                std::cout << "Enter department: ";
                std::getline(std::cin, dept);
                uni.addFaculty(new Faculty(name, id, email, dept));
                break;
            }
            case 3: {
                std::string code, name;
                int instrId, credits;
                std::cout << "Enter course code: ";
                std::getline(std::cin, code);
                std::cout << "Enter course name: ";
                std::getline(std::cin, name);
                std::cout << "Enter instructor ID (0 for none): ";
                std::cin >> instrId;
                clearInput();
                std::cout << "Enter credits: ";
                std::cin >> credits;
                clearInput();
                Faculty* instr = (instrId == 0) ? nullptr : uni.findFaculty(instrId);
                uni.addCourse(new Course(code, name, instr, credits));
                break;
            }
            case 4: {
                int studId;
                std::string courseCode;
                std::cout << "Enter student ID: ";
                std::cin >> studId;
                clearInput();
                std::cout << "Enter course code: ";
                std::getline(std::cin, courseCode);
                uni.enrollStudent(studId, courseCode);
                break;
            }
            case 5: {
                int studId;
                std::string courseCode;
                char grade;
                std::cout << "Enter student ID: ";
                std::cin >> studId;
                clearInput();
                std::cout << "Enter course code: ";
                std::getline(std::cin, courseCode);
                std::cout << "Enter grade: ";
                std::cin >> grade;
                clearInput();
                uni.assignGrade(studId, courseCode, grade);
                break;
            }
            case 6:
                uni.displayAllStudents();
                break;
            case 7:
                uni.displayAllFaculty();
                break;
            case 8:
                uni.displayAllCourses();
                break;
            case 9:
                uni.displayAllEnrollments();
                break;
            case 10: {
                std::string filename;
                std::cout << "Enter filename to save: ";
                std::getline(std::cin, filename);
                uni.saveToFile(filename);
                break;
            }
            case 11: {
                std::string filename;
                std::cout << "Enter filename to load: ";
                std::getline(std::cin, filename);
                uni.loadFromFile(filename);
                break;
            }
            case 12:
                std::cout << "Exiting...\n";
                break;
            default:
                std::cout << "Invalid choice.\n";
        }
    } while (choice != 12);

    return 0;
}