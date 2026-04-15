#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

class Person {
protected:
    std::string name;
    int id;
    std::string email;

public:
    Person(std::string n, int i, std::string e);
    virtual ~Person() = default;

    // Getters
    std::string getName() const;
    int getId() const;
    std::string getEmail() const;

    // Setters
    void setName(std::string n);
    void setId(int i);
    void setEmail(std::string e);

    // Virtual function for polymorphism
    virtual void display() const = 0;

    // For file I/O
    virtual std::string toString() const;
    static Person* fromString(const std::string& str);
};

#endif // PERSON_H