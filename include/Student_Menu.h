#pragma once
#include "Book.h"
#include "Database.h"
#include "Authorization.h"
#include "Verification.h"
#include <vector>

void launchStudentDashboard(std::vector<Book>& library, std::vector<User>& user_database, const std::string& activeUser);
