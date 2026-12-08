# Changelog

## 1.1.0 (unreleased)

### Fixed
- Negative shifts produced non-letters when encrypting (`'a'` with −3 became `'^'`). Keys are now normalised to 0–25.
- `isalpha()` was called on plain `char`, which is undefined behaviour for non-ASCII input. Only ASCII letters are shifted; other bytes pass through unchanged.
- Non-numeric input left the shift uninitialised, and any menu choice other than 1 silently decrypted. Input is now validated.
- Added the missing `#include <cctype>` dependency (the new code no longer needs it).

### Added
- `crack` mode: tries all 26 keys and ranks them with chi-squared English letter frequencies.
- One-shot command line (`caesar encrypt 3 "text"`).
- CMake build, a test suite (17 checks plus a round trip over 121 keys), CI on Linux and Windows, AddressSanitizer and UBSan runs, and CodeQL for C++.

### Changed
- Source moved from `enc&dec.cpp/project.cpp` to `src/` (library + CLI), with tests in `tests/`.
- Removed the committed `project.exe`. Binaries are built from source and git-ignored.
