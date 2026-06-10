#pragma once
#include "Book.h"
#include "Security.h" 
#include "Verification.h"
#include <vector>

void saveBooks(const std::vector<Book>& library);
void LoadLibraryFile(std::vector<Book>& library);

void saveUser(const std::vector<User>& user_database);
void loadUser(std::vector<User>& user_database);