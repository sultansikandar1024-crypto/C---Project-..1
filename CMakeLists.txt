cmake_minimum_required(VERSION 3.10)
project(UniversityManagementSystem)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(university
    main.cpp
    Person.cpp
    Student.cpp
    Faculty.cpp
    Course.cpp
    Enrollment.cpp
    University.cpp
)