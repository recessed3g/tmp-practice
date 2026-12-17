#include <iostream>
#include <string>
#include <limits>
#include "common.h"

static std::size_t findPeriod(const std::string& s)
{
    for (std::size_t p = 1; p < s.size(); ++p) {
        bool ok = true;
        for (std::size_t i = p; i < s.size(); ++i) {
            if (s[i] != s[i - p]) {
                ok = false;
                break;
            }
        }
        if (ok) return p;
    }
    return s.size();
}

int main()
{
    try {
        const std::string encoded = trim(readFile("encrypted.txt"));
        const std::string cipher = base64Decode(encoded);
        std::cout << "Ciphertext: " << cipher.size() << " bytes\n";

        std::cout << "Select mode:\n"
            << " 1 - use key from password.txt\n"
            << " 2 - known-plaintext attack (no password)\n> ";
        int mode = 0;
        std::cin >> mode;
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::string key;

        if (mode == 1) {
            key = trim(readFile("password.txt"));
            std::cout << "Key found in password.txt: \""
                << key << "\"\n";
        }
        else if (mode == 2) {
            std::cout << "Enter known beginning of the text: ";
            std::string known;
            std::getline(std::cin, known);

            if (known.empty()) {
                std::cerr << "Known text is empty\n";
                return 1;
            }

            if (known.size() > cipher.size())
                known.resize(cipher.size());
            const std::string keyStream =
                xorCipher(cipher.substr(0, known.size()), known);

            const std::size_t period = findPeriod(keyStream);
            key = keyStream.substr(0, period);

            std::cout << "Recovered key stream: \""
                << keyStream << "\"\n"
                << "Estimated key length: " << period << "\n"
                << "Recovered key: \"" << key << "\"\n";
        }
        else {
            std::cerr << "Invalid mode\n";
            return 1;
        }

        const std::string plain = xorCipher(cipher, key);
        writeFile("decrypted.txt", plain);

        std::cout << "Decrypted text:\n" << plain << "\n"
            << "Saved to decrypted.txt\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
