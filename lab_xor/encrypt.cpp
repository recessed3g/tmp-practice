
#include <iostream>
#include <string>
#include "common.h"

int main()
{
    try {
        const std::string storedPassword = trim(readFile("password.txt"));
        if (storedPassword.empty()) {
            std::cerr << "password.txt is empty\n";
            return 1;
        }

        std::cout << "Enter password: ";
        std::string entered;
        std::getline(std::cin, entered);
        if (trim(entered) != storedPassword) {
            std::cerr << "Wrong password. Exit.\n";
            return 1;
        }
        std::cout << "Password accepted.\n";

        const std::string plain = readFile("words.txt");

        const std::string cipher = xorCipher(plain, storedPassword);

        const std::string encoded = base64Encode(cipher);
        writeFile("encrypted.txt", encoded);

        std::cout << "Plain text (" << plain.size() << " bytes): "
            << plain << "\n";
        std::cout << "Encrypted (Base64): " << encoded << "\n";
        std::cout << "Saved to encrypted.txt\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
