// Caesar cipher: shift each ASCII letter by a fixed amount, wrapping around the alphabet.
// Educational only: there are just 25 possible keys, so it is broken instantly (see crack()).
#pragma once

#include <string>
#include <vector>

namespace caesar {

// Any integer key, including negative or larger than 26, reduced to 0..25.
int normalize(long long shift);

std::string encrypt(const std::string& text, long long shift);
std::string decrypt(const std::string& text, long long shift);

struct Candidate {
    int shift;          // the key that would decrypt the text
    double score;       // chi-squared distance from English letter frequencies (lower = more English-like)
    std::string text;   // the decrypted text for this key
};

// Try all 26 keys and rank them by how English the result looks (frequency analysis).
std::vector<Candidate> crack(const std::string& ciphertext);

}  // namespace caesar
