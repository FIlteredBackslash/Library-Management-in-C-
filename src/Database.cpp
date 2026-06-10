#include "Database.h"
#include <iostream>
#include <fstream>
#include <string>

//Saving Database
void saveBooks(const std::vector<Book>& library) {
    // 1. Open the file
    std::ofstream SaveLibraryFile("library_data.txt");

    // 2. Check for errors
    if (!SaveLibraryFile.is_open()) {
        std::cerr << "Error: Could not open file for saving.\n";
        return;
    }

    // 3. Write the data
    for (const auto& book : library) {
        // We write to outFile exactly like we write to cout! but first we going to encrypt it

        // Figure out the status text FIRST and force it to be a std::string

        std::string encrypting = std::to_string(book.id)  + "|" 
                + book.title + "|" 
                + book.author + "|" 
                + std::to_string(book.total_copies) + "|"
                + std::to_string(book.available_copies); 
        // The newline '\n' is crucial so every book gets its own line

        //Taking it to our encryptingdecrypting function
        std::string encryptedLine = encryptDecrypt(encrypting);

        SaveLibraryFile << encryptedLine << "\n";
    }


    //  Always close the file when you're done!
    SaveLibraryFile.close(); 
    std::cout << "Library successfully saved to disk.\n";
}




//Loading the data in the library
void LoadLibraryFile(std::vector<Book>& library) {
    // 1. Open the file for reading
    std::ifstream LoadFile("library_data.txt");

    // 2. If it doesn't open, it just means the file doesn't exist yet (first time running). 
    // We just safely return and do nothing.
    if (!LoadFile.is_open()) {
        return; 
    }

    std::string line;
    
    // 3. Read the file one line at a time
    while (std::getline(LoadFile, line)) { //std::getline(WhereToReadFrom, VariableToStoreIt, CharacterToStopAt);
        

        //decrypt by calling the function
        line = encryptDecrypt(line);


        // Chop the string at every '|'

        Book newBook;
        
        // Variables to keep track of our index positions
        size_t startindex = 0;
        size_t endingindex = 0;

        // --- 1. GET THE ID ---
        endingindex = line.find('|', startindex);               // Find the first block
        newBook.id = std::stoi(line.substr(startindex, endingindex - startindex)); // Extract everything up to the block
        startindex = endingindex + 1;                           // Jump our starting point over the block

        // --- 2. GET THE TITLE ---
        endingindex = line.find('|', startindex);
        newBook.title = line.substr(startindex, endingindex - startindex);
        startindex = endingindex + 1;

        // --- 3. GET THE AUTHOR ---
        endingindex = line.find('|', startindex);
        newBook.author = line.substr(startindex, endingindex - startindex);//string_name.substr(starting_position, length);
        startindex = endingindex + 1;

        // --- 4. GET THE TOTAL COPIES ---
        endingindex = line.find('|', startindex);
        newBook.total_copies = std::stoi(line.substr(startindex, endingindex - startindex));
        startindex = endingindex + 1;

        

        // --- 5. GET THE AVAILABLE COPIES ---
        // Pop off any invisible ghosts (spaces, newlines, carriage returns) hiding at the back of the string
        std::string tempAvailable = line.substr(startindex);
        while (!tempAvailable.empty() && (tempAvailable.back() == '\r' || tempAvailable.back() == '\n' || tempAvailable.back() == ' ')) {
            tempAvailable.pop_back();
        }

        // Now the string is pure data, and we can safely check it!
        newBook.available_copies = std::stoi(tempAvailable);

        library.push_back(newBook);
    }

    LoadFile.close();
    std::cout << "Library data loaded successfully.\n";
}




//Storing the user data
void saveUser(const std::vector<User>& user_database) {
    std::ofstream SaveFile("users_data.txt");
    if (!SaveFile.is_open()) {
        std::cerr << "Error: Could not open file for saving.\n";
        return;
    }
    
    for (const auto& user : user_database) {
        std::string encrypting = user.username + "|" + user.password + "|" + user.role;
        std::string encryptedLine = encryptDecrypt(encrypting); 
        SaveFile << encryptedLine << "\n";
    }
    
    SaveFile.close();
}



void loadUser(std::vector<User>& user_database) {
    std::ifstream SaveFile("students_data.txt");
    if (!SaveFile.is_open()) return; 
    
    std::string line;
    while (std::getline(SaveFile, line)) {
        line = encryptDecrypt(line); 
        
        User newUser;
        size_t endingindex = line.find('|');
        
        // Ensure the pipe was actually found before chopping
        if (endingindex != std::string::npos) {
            newUser.username = line.substr(0, endingindex);
            
            // Clean the password of any invisible newline ghosts
            std::string tempPass = line.substr(endingindex + 1);
            while (!tempPass.empty() && (tempPass.back() == '\r' || tempPass.back() == '\n' || tempPass.back() == ' ')) {
                tempPass.pop_back();
            }
            newUser.password = tempPass;
            
            user_database.push_back(newUser);
        }
    }
    SaveFile.close();
}