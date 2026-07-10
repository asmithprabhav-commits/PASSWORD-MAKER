#include <iostream>
#include <string>
std::string caesarCipher(std::string text, int shift, bool encrypt) {
    // AGAR DECRPT HO RHA TO REVERSE SHIFT KAR DO
    if (!encrypt) {
        shift = 26 - (shift % 26);
    }
     std::string result = "";
      for (char &c : text) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            // ALPHABETIC CHARACTER KO SHIFT KARO
            c = (c - base + shift) % 26 + base;
        }
        result += c;
    }
    return result;
}
// YHAN PAR MAIN FUNCTION HAI JAHAN USER INPUT LE RAHA HAI AUR CAESAR CIPHER FUNCTION KO CALL KAR RAHA HAI
int main() {
    std::string text;
    int shift;
    int choice;
// USER KO OPTION DENE KE LIYE KI WO ENCRYPT KARNA CHAHTA HAI YA DECRYPT
    std::cout << "--- Caesar Cipher Tool ---" << std::endl;
    std::cout << "1. Encrypt\n2. Decrypt\nChoose (1 or 2): ";
    std::cin >> choice;
    std::cin.ignore(); // BUFFER CLEAR KARNE KE LIYE
// USER SE TEXT AUR SHIFT VALUE LE RAHA HAI(BAAD MEIN ENCRYPT YA DECRYPT KARNE KE LIYE)
    std::cout << "Enter text: ";
    std::getline(std::cin, text);
    std::cout << "Enter shift value: ";
    std::cin >> shift;
// DECIDE KAR RAHA HAI KI USER ENCRYPT KARNA CHAHTA HAI YA DECRYPT
    bool isEncrypt = (choice == 1);
    std::string output = caesarCipher(text, shift, isEncrypt);

    std::cout << "\nResult: " << output << std::endl;

    return 0;
}