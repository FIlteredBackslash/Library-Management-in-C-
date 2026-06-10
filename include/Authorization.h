#pragma once
#include <string>
#include <vector>
#include "Verification.h"
#include "Database.h"


void loadUsers(std::vector<User>& user_database);
bool loginUser(const std::vector<User>& user_database, std::string& activeRole, std::string& activeUser);
void changeUserPassword(std::vector<User>& user_database, const std::string& activeUser);
void deleteUserAccount(std::vector<User>& user_database, const std::string& activeUser);