# 1. Specify the minimum version of CMake required
cmake_minimum_required(VERSION 3.10)

# 2. Name your project
project(LibrarySystem)

include_directories(include)

# 3. Tell CMake to build an executable, and list the .cpp files it needs
add_executable(library_app src/main.cpp src/Authorization.cpp src/Books.cpp src/Student_Menu.cpp src/Security.cpp src/Database.cpp src/Librarian_Menu.cpp)