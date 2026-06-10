#include "Librarian_Menu.h"
#include <iostream>
#include <limits>

void launchLibrarianDashboard(std::vector<Book>& library, std::vector<User>& Users, const std::string& activeUser){
    int librarian_choice= 0;
    while (true) {
        std::cout << "\n--- LIBRARIAN DASHBOARD ---\n";
        //All of Librarian's functions
        std::cout << "1. Add books \n"  ;
        std::cout << "2. Remove books \n"  ;
        std::cout << "3. Display all books\n"  ;
        std::cout << "4. Search for a book\n"  ;
        std::cout << "5. Register User Account\n" ;
        std::cout << "6. Delete User Account\n"; 
        std::cout << "7. Change your password\n" ;
        std::cout << "8. Save Data & Logout\n";
        std::cout << "Enter your choice(1-7): ";

        //choice of the librarian
        std::cin >> librarian_choice;
        
        // Handle non-integer input or invalid input gracefully
        if (std::cin.fail()) {
            std::cin.clear(); // clear error state
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); // clear buffer
            std::cout << "Invalid input. Please enter a number between 1 and 8. \n" ;
            continue;
        }
        
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); // Clear buffer after reading choice


        // Process user choice
        switch (librarian_choice) {
            case 1:
                addBook(library);
                break;

            case 2:
                deleteBook(library);
                break;

            case 3:
                displayBooks(library);
                break;

            case 4:
                searchBook(library);
                break;

            case 5:{

                User newUser;
                std::cout << "\n--- Register New User ---\n";
                std::cout << "Enter User ID / Username: ";
                std::getline(std::cin, newUser.username);
                bool exists = false;
                for (const auto& User : Users) {
                    if (User.username == newUser.username) {
                        std::cout << "Error: User ID already registered.\n";
                        exists = true;
                        break;
                    }
                }
                if (!exists) {
                    std::cout << "Enter Initial Temporary Password: ";
                    std::getline(std::cin, newUser.password);
                    
                    newUser.role = "User"; // <-- ASSIGN THE ROLE BEFORE SAVING
                    
                    Users.push_back(newUser);
                    std::cout << "Success! Account created for " << newUser.username << ".\n";
                    
                    saveUser(Users);
                }
                break;
            }

            case 6: // <-- NEW CASE CALLS THE DELETE FUNCTION
                deleteUserAccount(Users, activeUser);
                break;

            case 7:
                changeUserPassword(Users, activeUser);
                break;

            case 8:
                saveBooks(library);
                saveUser(Users);
                std::cout << "Logging out...\n";
                return;

            default:
                std::cout << "Invalid choice. Please select options 1 to 8 only.\n";
        }
    
    }
}