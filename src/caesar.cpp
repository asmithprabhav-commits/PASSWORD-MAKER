#include "caesar.hpp"

#include <algorithm>
#include <array>

namespace caesar {

int normalize(long long shift) {
    // C++ % keeps the sign of the left operand, so -3 % 26 == -3; add 26 to land in 0..25.
    return static_cast<int>(((shift % 26) + 26) % 26);
}

static char shift_char(char c, int k) {
    // Only plain ASCII letters are shifted. Comparing ranges (instead of isalpha) avoids undefined
    // behaviour for non-ASCII bytes, which are negative when char is signed.
    if (c >= 'a' && c <= 'z') return static_cast<char>('a' + (c - 'a' + k) % 26);
    if (c >= 'A' && c <= 'Z') return static_cast<char>('A' + (c - 'A' + k) % 26);
    return c;
}

std::string encrypt(const std::string& text, long long shift) {
    const int k = normalize(shift);
    std::string out;
    out.reserve(text.size());
    for (char c : text) out += shift_char(c, k);
    return out;
}

std::string decrypt(const std::string& text, long long shift) {
    return encrypt(text, 26 - normalize(shift));
}

std::vector<Candidate> crack(const std::string& ciphertext) {
    // Relative frequency (%) of each letter in English text.
    static const std::array<double, 26> english = {
        8.17, 1.49, 2.78, 4.25, 12.70, 2.23, 2.02, 6.09, 6.97, 0.15, 0.77, 4.03, 2.41,
        6.75, 7.51, 1.93, 0.10, 5.99, 6.33, 9.06, 2.76, 0.98, 2.36, 0.15, 1.97, 0.07};
    std::vector<Candidate> out;
    for (int k = 0; k < 26; ++k) {
        std::string plain = decrypt(ciphertext, k);
        std::array<int, 26> counts{};
        int letters = 0;
        for (char c : plain) {
            if (c >= 'a' && c <= 'z') { ++counts[c - 'a']; ++letters; }
            else if (c >= 'A' && c <= 'Z') { ++counts[c - 'A']; ++letters; }
        }
        double chi = 0.0;
        for (int i = 0; i < 26 && letters > 0; ++i) {
            const double expected = english[i] / 100.0 * letters;
            chi += (counts[i] - expected) * (counts[i] - expected) / expected;
        }
        out.push_back({k, chi, plain});
    }
    std::stable_sort(out.begin(), out.end(), [](const Candidate& a, const Candidate& b) { return a.score < b.score; });
    return out;
}

}  // namespace caesar
