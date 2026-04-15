#include "Person.h"
#include <sstream>

Person::Person(std::string n, int i, std::string e) : name(n), id(i), email(e) {}

std::string Person::getName() const { return name; }
int Person::getId() const { return id; }
std::string Person::getEmail() const { return email; }

void Person::setName(std::string n) { name = n; }
void Person::setId(int i) { id = i; }
void Person::setEmail(std::string e) { email = e; }

void Person::display() const {
    std::cout << "Name: " << name << std::endl;
    std::cout << "ID: " << id << std::endl;
    std::cout << "Email: " << email << std::endl;
}

std::string Person::toString() const {
    std::stringstream ss;
    ss << name << "," << id << "," << email;
    return ss.str();
}

// Note: fromString is static and virtual, but for base class, we can't instantiate base.
// This will be overridden in derived classes.
Person* Person::fromString(const std::string& str) {
    // Placeholder, should not be called
    return nullptr;
}