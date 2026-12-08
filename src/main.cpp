// Caesar Cipher Tool
//   interactive:  ./caesar
//   one-shot:     ./caesar encrypt 3 "Attack at dawn"
//                 ./caesar decrypt 3 "Dwwdfn dw gdzq"
//                 ./caesar crack "Dwwdfn dw gdzq"     (finds the key by frequency analysis)
#include <iostream>
#include <limits>
#include <string>

#include "caesar.hpp"

static bool read_int(const std::string& prompt, long long& value) {
    for (int tries = 0; tries < 3; ++tries) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return true;
        }
        if (std::cin.eof()) return false;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a whole number.\n";
    }
    return false;
}

static int print_crack(const std::string& text) {
    const auto ranked = caesar::crack(text);
    std::cout << "Most likely key: " << ranked.front().shift << "\n" << ranked.front().text << "\n";
    std::cout << "Next guesses:\n";
    for (size_t i = 1; i < 4 && i < ranked.size(); ++i)
        std::cout << "  key " << ranked[i].shift << ": " << ranked[i].text << "\n";
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc >= 2) {  // one-shot mode for scripts
        const std::string mode = argv[1];
        try {
            if ((mode == "encrypt" || mode == "decrypt") && argc == 4) {
                const long long key = std::stoll(argv[2]);
                std::cout << (mode == "encrypt" ? caesar::encrypt(argv[3], key) : caesar::decrypt(argv[3], key)) << "\n";
                return 0;
            }
            if (mode == "crack" && argc == 3) return print_crack(argv[2]);
        } catch (const std::exception&) {
            std::cerr << "error: the key must be a whole number\n";
            return 2;
        }
        std::cerr << "usage: caesar [encrypt|decrypt] <key> <text>  |  caesar crack <text>\n";
        return 2;
    }

    std::cout << "--- Caesar Cipher Tool ---\n1. Encrypt\n2. Decrypt\n3. Crack (find the key)\n";
    long long choice = 0;
    if (!read_int("Choose (1, 2 or 3): ", choice) || choice < 1 || choice > 3) {
        std::cout << "Invalid choice.\n";
        return 1;
    }
    std::string text;
    std::cout << "Enter text: ";
    std::getline(std::cin, text);
    if (choice == 3) return print_crack(text);

    long long shift = 0;
    if (!read_int("Enter shift value: ", shift)) {
        std::cout << "Invalid shift.\n";
        return 1;
    }
    std::cout << "\nResult: " << (choice == 1 ? caesar::encrypt(text, shift) : caesar::decrypt(text, shift)) << "\n";
    return 0;
}
