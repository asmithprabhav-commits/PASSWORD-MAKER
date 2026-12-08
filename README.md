# Caesar Cipher (C++)

A small C++17 command-line tool to **encrypt, decrypt and crack** Caesar ciphers. Cracking uses frequency analysis to show *why* the cipher is insecure. It's built as a tested library plus CLI.

> This repository is named PASSWORD-MAKER, but the code is a Caesar cipher tool. It doesn't generate passwords.

## How it works

- **Encrypt:** each ASCII letter moves `k` places forward in the alphabet, wrapping around with `% 26`. Case is kept, and everything else (digits, punctuation, UTF-8 characters) passes through unchanged.
- **Decrypt:** the same shift with the inverse key `26 − k`.
- **Any integer key works,** including negative or huge ones: keys are normalised to 0–25 with `((k % 26) + 26) % 26`, because C++ `%` keeps the sign.
- **Crack:** tries all 26 keys and scores each result by its chi-squared distance from English letter frequencies. The lowest score is almost always the right key for a normal sentence.

| Operation | Time | Space |
|---|---|---|
| encrypt / decrypt | O(n) | O(n) |
| crack | O(26·n) = O(n) | O(26·n) |

## Usage

```bash
cmake -S . -B build && cmake --build build
./build/caesar                                   # interactive menu
./build/caesar encrypt 3 "Attack at Dawn!"       # Dwwdfn dw Gdzq!
./build/caesar decrypt 3 "Dwwdfn dw Gdzq!"       # Attack at Dawn!
./build/caesar crack "Phhw ph qhdu wkh rog oleudub dw vhyhq wrqljkw"
# Most likely key: 3
# Meet me near the old library at seven tonight
```

No CMake? `g++ -std=c++17 -O2 src/*.cpp -o caesar`

## Project structure

```
src/caesar.hpp, caesar.cpp   library: normalize, encrypt, decrypt, crack
src/main.cpp                 command line (interactive and one-shot)
tests/test_caesar.cpp        tests (no framework needed)
```

## Testing

```bash
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```

The tests cover:
- known vectors, including ROT13;
- negative and very large keys;
- a round trip for every key from −60 to 60;
- non-ASCII text passing through unchanged;
- frequency analysis recovering the key.

CI builds on **Linux and Windows** with `-Wall -Wextra -Wpedantic -Werror`, runs the tests under **AddressSanitizer and UndefinedBehaviorSanitizer**, smoke-tests the CLI, and scans with **CodeQL**.

On the author's Windows machine the code compiles cleanly with the same strict flags (GCC 6.3), but Windows Application Control blocks running self-built programs, so the tests execute in CI.

## Bugs fixed from the first version

| Bug | Fix |
|---|---|
| Negative shift gave non-letters (`'a'` − 3 became `'^'`) | Key normalisation |
| `isalpha()` on a signed `char`: undefined behaviour for non-ASCII input | ASCII range checks |
| Non-numeric input left the shift uninitialised; any choice other than 1 meant decrypt | Validated input with retries |
| Compiled `project.exe` committed to Git | Removed; build from source (git-ignored) |

## Security note

Caesar is a **teaching cipher, not encryption**: with only 25 possible keys, `crack` breaks it in microseconds. Use a real authenticated cipher (for example AES-GCM via libsodium or OpenSSL) for anything that matters.
