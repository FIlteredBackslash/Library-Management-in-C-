#include "Book.h" 
#include "Authorization.h"
#include "Verification.h"
#include "Database.h"
#include "Librarian_Menu.h"
#include "Student_Menu.h"
#include <iostream>
#include <vector>
#include <limits>



int main() {

    //Boot up the memory banks
    std::vector<User> user_database;
    std::vector<Book> library;

    // 2. Load data from the hard drive
    loadUsers(user_database);
    LoadLibraryFile (library);

    //Choice tracking
    std::string activeRole = "";
    std::string activeUser = "";
    int auth_choice = 0;

  

    while (true) {

        std::cout << "\n[1] System Login\n[2] Shut Down System\nSelect Action: ";
        std::cin >> auth_choice;
        std::cout << "\n";

        //Roles confirmation
        if (auth_choice == 1) {
            
            if (loginUser(user_database, activeRole, activeUser)) {
                
                if (activeRole == "User") {
                    launchStudentDashboard( library, user_database, activeUser);
                } 
                else if (activeRole == "LIBRARIAN") {
                    launchLibrarianDashboard(library, user_database, activeUser);
                }
                else {
                    //Prevent failure!
                    std::cout << "CRITICAL ERROR: Database role '" << activeRole << "' is unrecognized!\n";
                }
                
                // When they log out, the functions finish and code returns here
                activeRole = "";
                activeUser = "";
                }
        }


        //if there another input
        else if (auth_choice == 2) {
            saveBooks(library); // Failsafe save
            std::cout << "\nShutting down system. Goodbye!\n";
            break; 
        } else {
            std::cout << "Invalid option.\n";
        }

    }
        

    return 0;
}