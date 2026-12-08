# Caesar Cipher

I started this as a C++ exercise with one file and a menu to shift letters forward or backward. I used AI to help split it into a CLI and a small library with tests. The repo still has its original name, PASSWORD-MAKER. [First version](https://github.com/asmithprabhav-commits/PASSWORD-MAKER/blob/f0495da554556e5de99b63f3cde9ac25368961fd/enc%26dec.cpp/project.cpp)

Shifting `a` by −3 used to give `^` because C++ can return a negative remainder. Now the code brings the shift into the range 0–25 before applying it. The tests include `abc` shifted by −3 and expect `xyz`. [Tests](tests/test_caesar.cpp)

## Build and try it

Use CMake 3.14 or newer with a C++17 compiler.

```sh
cmake -S . -B build
cmake --build build
./build/caesar encrypt -3 "abc"
# xyz
./build/caesar decrypt -3 "xyz"
# abc
```

With the Visual Studio generator, run `build/Debug/caesar.exe`. Running the executable without arguments opens the original-style menu.

The `crack` command tries all 26 shifts and ranks them by how closely the letters match typical English. This gives better guesses on longer English text. A Caesar cipher is easy to break and is only useful here as an exercise.

## Tests

```sh
ctest --test-dir build -C Debug --output-on-failure
```

The tests cover negative shifts, round trips, and non-ASCII text. [Changelog](CHANGELOG.md)
