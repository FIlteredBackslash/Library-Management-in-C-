#include "Student_Menu.h"
#include <iostream>
#include <limits>

void launchStudentDashboard(std::vector<Book>& library, std::vector<User>& user_database, const std::string& activeUser){
    int student_choice= 0;
    while (true) {
        std::cout << "\n--- Student DASHBOARD --- \n" ;
        // ... (All the Student menu printing, cin, and Book.cpp function calls) ...
        // Display the Interactive Menu
        std::cout << "\n======= LIBRARY MANAGEMENT SYSTEM ======= \n"  ;
        std::cout << "1. Display all books \n"  ;
        std::cout << "2. Search for a book \n"  ;
        std::cout << "3. Issue a book \n"  ;  
        std::cout << "4. Return Book \n"  ;
        std::cout << "5. Change Account Password\n";
        std::cout << "6. Exit \n"  ;
        std::cout << "Enter your choice(1-6): ";

        //choice of the User
        std::cin >> student_choice;
        
        // Handle non-integer input or invalid input gracefully
        if (std::cin.fail()) {
            std::cin.clear(); // clear error state
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); // clear buffer
            std::cout << "Invalid input. Please enter a number between 1 and 6. \n" ;
            continue;
        }
        
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); // Clear buffer after reading choice

        // Process user choice
        switch (student_choice) {
            case 1:
                displayBooks(library);
                break;

            case 2:
                searchBook(library);
                break;

            case 3:
                issueBook(library);
                break;

            case 4:
                returnBook(library);
                break;

            case 5:
                changeUserPassword(user_database, activeUser);
                break;

            case 6:
                saveBooks(library);
                std::cout << "Logging out...\n";
                return;

            default:
                std::cout << "Invalid choice. Please select option 1, 2, 3, 4, 5 or 6.\n";
        }
    }

}
