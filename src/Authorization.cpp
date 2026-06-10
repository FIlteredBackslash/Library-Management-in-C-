#include "Authorization.h"
#include "Security.h"
#include <iostream>
#include <fstream>
#include <limits>

void loadUsers(std::vector<User>& user_database) {
    std::ifstream AuthFile("users_data.txt");
    
    // The Failsafe: Inject default users if no file exists
    if (!AuthFile.is_open()) {
        User defaultAdmin;
        defaultAdmin.username = "admin";
        defaultAdmin.password = "admin123";
        defaultAdmin.role = "LIBRARIAN";
        user_database.push_back(defaultAdmin);
        
    }

    std::string line;
    while (std::getline(AuthFile, line)) {
        
        line = encryptDecrypt(line);
        
        User newUser;
        size_t StartingIndex = 0;
        size_t LastIndex = 0;

        LastIndex = line.find('|', StartingIndex);
        newUser.username = line.substr(StartingIndex, LastIndex - StartingIndex);
        StartingIndex = LastIndex + 1;

        LastIndex = line.find('|', StartingIndex);
        newUser.password = line.substr(StartingIndex, LastIndex - StartingIndex);
        StartingIndex = LastIndex + 1;
        

        //seperating the Role selected cleanly
        std::string tempRole = line.substr(StartingIndex);
        while (!tempRole.empty() && (tempRole.back() == '\r' || tempRole.back() == '\n' || tempRole.back() == ' ')) {
            tempRole.pop_back();
        }
        newUser.role = tempRole;

        user_database.push_back(newUser);
    }
    AuthFile.close();
}


bool loginUser(const std::vector<User>& user_database, std::string& activeRole, std::string& activeUser) {
    std::string inputUser, inputPass;
    
    std::cout << "\n======= SYSTEM LOGIN =======\n";
    std::cout << "Username: ";
    std::getline(std::cin>>std::ws, inputUser);//std::ws is used to remove invisible newlines.
    std::cout << "Password: ";
    std::getline(std::cin, inputPass);

    for (const auto& user : user_database) {
        if (user.username == inputUser && user.password == inputPass) {
            activeRole = user.role; 
            activeUser = user.username;
            std::cout << "\nAccess Granted. Welcome, " << user.username << "!\n";
            return true;
        }
    }
    
    std::cout << "\nAccess Denied. Invalid credentials.\n";
    return false;
}



//Changing the password for User 
void changeUserPassword(std::vector<User>& user_database, const std::string& activeUser) {
    std::string oldPassword;
    std::string newPassword;
    
    std::cout << "\n--- Change Account Password ---\n";
    std::cout << "Enter current password to verify identity: ";
    std::getline(std::cin, oldPassword);
    
    //Search the RAM for the specific User who is currently logged in
    for (auto& User : user_database) {
        if (User.username == activeUser) {
            
            // Does the typed password match the database?
            if (User.password == oldPassword) {
                std::cout << "Identity verified.\n";
                std::cout << "Enter NEW password: ";
                std::getline(std::cin, newPassword);
                
                // Update RAM
                User.password = newPassword;
                std::cout << "Success! Password permanently updated.\n";
                
                // Trigger Auto-Save instantly
                saveUser(user_database);
                return;
            } else {
                std::cout << "Error: Incorrect current password. Access denied.\n";
                return;
            }
        }
    }
    
    // Failsafe in case the username wasn't found in the vector
    std::cout << "Critical Error: Account not found in active session.\n";
}



// Deleting a User Account (Admin Feature)
void deleteUserAccount(std::vector<User>& user_database, const std::string& activeUser) {
    std::string targetUsername;
    
    std::cout << "\n--- Delete User Account ---\n";
    std::cout << "Enter the Username of the account to permanently delete: ";
    std::getline(std::cin, targetUsername);

    // Prevent the active librarian from deleting themselves
    if (targetUsername == activeUser) {
        std::cout << "Error: You cannot delete your own active account.\n";
        return;
    }

    // The Iterator Hunt Loop
    for (auto counter = user_database.begin(); counter != user_database.end(); ++counter) {
        if (counter->username == targetUsername) {
            
            // Prevent deleting other Librarians
            if (counter->role == "LIBRARIAN") {
                std::cout << "Error: Permission denied. You can only delete Student accounts.\n";
                return;
            }

            // Delete from RAM
            user_database.erase(counter); 
            
            std::cout << "Success! Account '" << targetUsername << "' has been permanently deleted.\n";
            
            // Instantly save to the hard drive
            saveUser(user_database); 
            return; // Stop immediately after erasing to prevent memory errors
        }
    }
    
    // We only reach this if the loop finishes without finding the username
    std::cout << "Error: Account '" << targetUsername << "' not found in the database.\n";
}