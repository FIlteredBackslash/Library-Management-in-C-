#pragma once
#include "Book.h"
#include "Database.h"
#include "Verification.h"
#include "Student_Menu.h"
#include <vector>

void launchLibrarianDashboard(std::vector<Book>& library, std::vector<User>& Users, const std::string& activeUser);