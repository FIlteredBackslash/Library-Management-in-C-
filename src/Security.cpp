#include "Security.h"

//encryption
std::string encryptDecrypt(std::string data) {
    // 1. Upgraded to a full string password!
    std::string secretKey = "THE_ERROR_DUE_TO_THIS_KEY_KEEPS_HAPPENING"; 
    
    for (size_t i = 0; i < data.size(); i++) {
        // 2. We use the modulo (%) to infinitely loop through the password characters
        data[i] = data[i] ^ secretKey[i % secretKey.size()]; 
    }
    
    return data;
}