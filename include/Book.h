#pragma once
#include <iostream>
#include <vector>
#include <string>

//The Data Model
class Book {
public:
    int id;
    std::string title;
    std::string author;
    int total_copies;      
    int available_copies;
};

std::string toLower(std::string data);
void addBook(std::vector<Book>& library);
void displayBooks(const std::vector<Book>& library);
void searchBook(const std::vector<Book>& library);
void issueBook(std::vector<Book>& library);
void returnBook(std::vector<Book>& library);

void deleteBook(std::vector<Book>& library);