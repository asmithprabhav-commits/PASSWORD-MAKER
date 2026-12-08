// Minimal test runner (no framework needed). Exit code 0 = all passed.
#include <iostream>
#include <string>

#include "../src/caesar.hpp"

static int failures = 0;
#define CHECK_EQ(actual, expected)                                                             \
    do {                                                                                       \
        const auto a_ = (actual);                                                              \
        const auto e_ = (expected);                                                            \
        if (!(a_ == e_)) {                                                                     \
            ++failures;                                                                        \
            std::cerr << __FILE__ << ":" << __LINE__ << ": expected [" << e_ << "] got [" << a_ << "]\n"; \
        }                                                                                      \
    } while (0)

int main() {
    using namespace caesar;

    // classic examples
    CHECK_EQ(encrypt("abc xyz", 3), std::string("def abc"));
    CHECK_EQ(decrypt("def abc", 3), std::string("abc xyz"));
    CHECK_EQ(encrypt("Attack at Dawn!", 3), std::string("Dwwdfn dw Gdzq!"));   // case and punctuation kept
    CHECK_EQ(encrypt("Hello, World", 13), std::string("Uryyb, Jbeyq"));     // ROT13

    // v1 bug: negative shifts produced non-letters ('a' - 3 became '^')
    CHECK_EQ(encrypt("abc", -3), std::string("xyz"));
    CHECK_EQ(decrypt("xyz", -3), std::string("abc"));

    // key normalisation
    CHECK_EQ(normalize(0), 0);
    CHECK_EQ(normalize(26), 0);
    CHECK_EQ(normalize(-1), 25);
    CHECK_EQ(normalize(-27), 25);
    CHECK_EQ(normalize(1000000000000LL), static_cast<int>(1000000000000LL % 26));
    CHECK_EQ(encrypt("Zz", 52), std::string("Zz"));

    // round trip for every key, including negative and very large ones
    const std::string sample = "The quick brown fox jumps over the lazy dog. 0123456789";
    for (long long k = -60; k <= 60; ++k) CHECK_EQ(decrypt(encrypt(sample, k), k), sample);

    // non-ASCII bytes pass through untouched (v1 called isalpha on negative chars: undefined behaviour)
    const std::string utf8 = "caf\xC3\xA9 \xE2\x9C\x93";  // "café ✓"
    CHECK_EQ(decrypt(encrypt(utf8, 7), 7), utf8);
    CHECK_EQ(encrypt(utf8, 7).substr(3), utf8.substr(3));

    // frequency analysis recovers the key from a normal English sentence
    const std::string secret = encrypt("Meet me near the old library at seven tonight and bring the notes", 11);
    CHECK_EQ(crack(secret).front().shift, 11);
    CHECK_EQ(crack(secret).front().text, std::string("Meet me near the old library at seven tonight and bring the notes"));
    CHECK_EQ(crack(secret).size(), static_cast<size_t>(26));

    if (failures) {
        std::cerr << failures << " check(s) failed\n";
        return 1;
    }
    std::cout << "all tests passed\n";
    return 0;
}
