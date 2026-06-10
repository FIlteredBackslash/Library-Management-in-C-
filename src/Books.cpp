#include "Book.h" 
#include <limits>
#include <algorithm>
#include <cctype>
#include <fstream>
#include "Database.h"





/**
 * Utility helper to validate integer inputs and handle buffer clearing.
 * Returns true if input is valid, false if it fails or violates the condition.
 */
bool validateInput(bool customCondition, const std::string& errorMessage) {
    if (std::cin.fail() || !customCondition) {
        if (std::cin.fail()) {
            std::cin.clear(); // Clear the catastrophic fail state
        }
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); // Flush the bad data
        std::cout << errorMessage << "\n\n";
        return false; // Validation failed
    }
    
    // If successful, just flush the trailing newline so std::getline doesn't break later
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    return true; // Validation passed
}









/**
 * Utility helper function to convert a string to lowercase.
 * Used for case-insensitive comparisons without modifying the original data.
 */
std::string toLower(std::string data) {
    std::transform(data.begin(), data.end(), data.begin(), [](unsigned char c) { 
        return std::tolower(c); 
    });
    return data;
}




/**
 * Prompts the user for book details (ID, Title, Author),
 * creates a new Book object, and adds it to the library.
 * Passes the vector by reference to modify the original inventory.
 */
void addBook(std::vector<Book>& library) {
    Book newBook;
    std::cout << "\n--- Entering Details for New Book ---\n";

    // Loop until a completely unique and valid ID is entered
    while (true) {
        std::cout << "Enter Book ID: ";
        std::cin >> newBook.id;

        // Check for integer input failure
        if (!validateInput(true, "Invalid format. ID must be an integer. Try again.")) {
            continue;
        }

        // --- SCAN THE LIBRARY FOR THE ID ---
        bool idExists = false;
        for (auto& book : library) {
            if (book.id == newBook.id) {
                idExists = true;
                std::cout << "\nMatch Found! Title: '" << book.title << "'\n";
                std::cout << "Current Stock: [" << book.available_copies << "/" << book.total_copies << "]\n";
                
                int extra_copies;
                std::cout << "How many NEW copies are you adding to the inventory? ";
                std::cin >> extra_copies;

                if (std::cin.fail() || extra_copies <= 0) {
                    std::cin.clear();
                    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
                    std::cout << "Invalid amount. Stock update cancelled.\n";
                    return; // Kills the function early
                }
                std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

                // Update existing math 
                book.total_copies += extra_copies;
                book.available_copies += extra_copies;
                
                std::cout << "Success! Total inventory for '" << book.title << "' upgraded to [" 
                          << book.available_copies << "/" << book.total_copies << "].\n";

                saveBooks(library);
                
                return; // INSTANTLY exits the function. Restock complete!
            }
        }

        // If the ID was NOT found, we break the loop and proceed to make a new book
        if (!idExists) {
            break; 
        }
    }
    
    //  We only reach here if it is a brand new ID
    std::cout << "\nID is unique. Entering as a brand new title.\n";
    std::cout << "Enter Book Title: ";
    std::getline(std::cin, newBook.title);

    std::cout << "Enter Book Author: ";
    std::getline(std::cin, newBook.author);

    //Inventory loop
    while (true) {
        std::cout << "Enter Total Copies Owned: ";
        std::cin >> newBook.total_copies;

        if (std::cin.fail() || newBook.total_copies <= 0) {
            std::cin.clear();
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            std::cout << "Invalid entry. Stock must be a positive integer. Try again.\n\n";
            continue;
        }
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        break;
    }
    
    newBook.available_copies = newBook.total_copies;
    library.push_back(newBook);
    std::cout << "Book added successfully!\n";
}



/**
 * Iterates through the library and prints all stored books.
 * Displays a message if the inventory is empty.
 * Passes by const reference to avoid unnecessary copies and prevent modification.
 */
void displayBooks(const std::vector<Book>& library) {
    std::cout << "\n======= Library Inventory =======" << std::endl;
    if (library.empty()) {
        std::cout << "The library is currently empty." << std::endl;
    } else {
        for (const auto& book : library) 
            std::cout << "ID: " << book.id  << " | Title: " << book.title << " | Author: " << book.author << " | Stock: [" << book.available_copies << "/" << book.total_copies << "]\n";
    }
}

/**
 * Prompts the user to search for a book either by ID or by Title.
 * Traverses the vector to find matches and handles "not found" states.
 */
void searchBook(const std::vector<Book>& library) {
    if (library.empty()) {
        std::cout << "\nThe library is empty. Nothing to search.\n";
        return;
    }

    int searchChoice = 0;
    std::cout << "\n--- Search Book ---\n";
    std::cout << "1. Search by ID\n";
    std::cout << "2. Search by Title\n";
    std::cout << "Enter search method (1-2): ";
    std::cin >> searchChoice;

   if (!validateInput(searchChoice == 1 || searchChoice == 2, "Invalid search option selected.")) {
        return;
    }
    

    bool found = false;

    if (searchChoice == 1) {
        int targetId;
        std::cout << "Enter Book ID to search: ";
        std::cin >> targetId;
        
        if (!validateInput(true, "Invalid ID format entered.")) {
            return;
        }

        for (const auto& book : library) {
            if (book.id == targetId) {
                std::cout << "\nBook Found:\n";
                std::cout << "ID: " << book.id  << " | Title: " << book.title << " | Author: " << book.author << " | Stock: [" << book.available_copies << "/" << book.total_copies << "]\n";
                found = true;
                break; // IDs are unique, we can stop searching safely
            }
        }
    } 
    else if (searchChoice == 2) {
        std::string targetTitle;
        std::cout << "Enter Book Title to search: ";
        std::getline(std::cin, targetTitle);

        for (const auto& book : library) {
            // Evaluates matching strings in lowercase format dynamically to bypass case-sensitivity limits
            if (toLower(book.title) == toLower(targetTitle)) {
                std::cout << "\nBook Found:\n";
                std::cout << "ID: " << book.id  << " | Title: " << book.title << " | Author: " << book.author << " | Stock: [" << book.available_copies << "/" << book.total_copies << "]\n";
                found = true;
                // Don't break here just in case multiple books share the same title
            }
        }
    }

    if (!found) {
        std::cout << "\nBook not found in the library.\n";
    }
}

/**
 * Handles issuing a book by ID.
 * Modifies the original inventory, so vector is passed by reference.
 */
void issueBook(std::vector<Book>& library) {
    if (library.empty()) {
        std::cout << "\nThe library is empty. No books available to issue.\n";
        return;
    }

    int targetId;
    std::cout << "\n--- Issue a Book ---\n";
    std::cout << "Enter Book ID to issue: ";
    std::cin >> targetId;

    // Handle potential input failures for integer entry
    if (!validateInput(true, "Invalid ID format entered.")) {
        return;
    }


    // Notice we use "auto&" instead of "const auto&" because we intend to modify the book. I am so dumb that kept doing this.
    for (auto& book : library) {
        if (book.id == targetId) {  
            // THE NEW STOCK CHECK
            if (book.available_copies > 0) {
                book.available_copies--; // Take one copy down from the shelf
                std::cout << "Success! You have issued 1 copy of '" << book.title << "'.\n";
                std::cout << "Copies remaining on shelf: [" << book.available_copies << "/" << book.total_copies << "]\n";
            } else {
                std::cout << "Sorry, all " << book.total_copies << " copies of '" << book.title << "' are currently checked out.\n";
            }
            return; // Found the book, stop searching the loop
        }
    }
}

/**
 * Handles returning an issued book by ID.
 * Modifies the original inventory, so vector is passed by reference.
 */
void returnBook(std::vector<Book>& library) {
    if (library.empty()) {
        std::cout << "\nThe library is empty. No books to return.\n";
        return;
    }

    int targetId;
    std::cout << "\n--- Return a Book ---\n";
    std::cout << "Enter Book ID to return: ";
    std::cin >> targetId;

    if (!validateInput(true, "Invalid ID format entered.")) {
        return;
    }

    for (auto& book : library) {
        if (book.id == targetId) {
            if (book.available_copies < book.total_copies) {
                book.available_copies++; // Put one copy back up on the shelf
                std::cout << "Success! '" << book.title << "' has been returned.\n";
                std::cout << "Current shelf availability: [" << book.available_copies << "/" << book.total_copies << "]\n";
            } else {
                std::cout << "Error: Database anomaly. All known copies of '" << book.title 
                          << "' are already accounted for on the shelf (" 
                          << book.available_copies << "/" << book.total_copies << ").\n";
            }
            return; // INSTANTLY drops out of the function, bypassing the error message below!
        }
    }

    // The only way the CPU ever steps on this line is if the loop checked every book and found no ID match
    std::cout << "Book with ID " << targetId << " does not belong to this library's inventory.\n";
}











void deleteBook(std::vector<Book>& library) {
    if (library.empty()) {
        std::cout << "\nThe library is empty. No books to delete.\n";
        return;
    }
    
    int targetId;
    std::cout << "\n--- Delete a Book ---\nEnter Book ID to permanently remove: ";
    std::cin >> targetId;

    // Failsafe for input validation
    if (!validateInput(true, "Invalid ID format entered.")) {
        return; 
    }

    
    // The Iterator Hunt Loop
    for (auto counter = library.begin(); counter != library.end(); ++counter) {
        if (counter->id == targetId) {
            std::string deletedTitle = counter->title; 
            
            library.erase(counter); // Deletes from RAM and shifts memory
            
            std::cout << "Success! '" << deletedTitle << "' has been permanently deleted from the system.\n";

            return; // Stop immediately after erasing to prevent memory errors
        }
    }
    
    // We only reach this if the loop finishes without hitting the return statement
    std::cout << "Book with ID " << targetId << " not found in the inventory.\n";
}