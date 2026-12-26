# prime-palindrome

Search for prime palindromes that repeat a block of digits at their centre.

The program takes the upper (leading) half of the first palindrome on the
command line, mirrors it into that palindrome, and walks upward through
palindromes, keeping only the probable primes. Every prime palindrome is
printed with thousands separators when `--print-palindromes` is set. When the
middle of a palindrome is a run of four or more identical digits, that run is
reported as a *centre hit*; the search stops once ten distinct centre values
have been seen.

## Requirements

| Tool | Version | Notes |
| --- | --- | --- |
| C++ compiler | C++17 | `clang++` or `g++` |
| [CLN](https://www.ginac.de/CLN/) | 1.3.x | `brew install cln` / `apt install libcln-dev` |
| CMake | 3.20+ | `brew install cmake` |
| Ninja | any | used by the presets; `brew install ninja` |
| [Catch2](https://github.com/catchorg/Catch2) | 3.x | optional: fetched automatically when not installed |
| `clang-format`, `clang-tidy` | any | optional: enable the format/tidy targets |

CLN is the only runtime dependency: header `cln/cln.h`, library `-lcln`. CMake
finds it with `pkg-config`, falling back to Homebrew (`/opt/homebrew`) and
`/usr/local`.

## Build and run

```sh
cmake --preset release
cmake --build --preset release
./build/release/prime-palindrome 12345      # first palindrome 123454321
./build/release/prime-palindrome -p 12345   # also print each prime palindrome
```

`<upper-part>` is the leading half of the first palindrome and must be at least
two decimal digits without a leading zero. The first palindrome is tested
before the search moves upward. The original run started from 77 eights, which
mirrors to the 153-digit all-eights palindrome:

```sh
./build/release/prime-palindrome -p "$(printf '8%.0s' {1..77})"
```

`--print-palindromes` (`-p`) enables the per-palindrome lines; without it only
centre hits and the final summary are printed. `--help` (`-h`) shows usage.

Presets are defined in `CMakePresets.json`:

| Preset | Purpose |
| --- | --- |
| `debug` | `-g`, no optimisation |
| `release` | `-O3` (CMake default release flags) |
| `asan` | debug with AddressSanitizer and UBSan |
| `ci` | release with warnings as errors |

Without Ninja, configure a single directory by hand:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/prime-palindrome
```

## Tests

[`Catch2`](https://github.com/catchorg/Catch2) v3 drives the unit tests. CMake
uses an installed copy when available and otherwise fetches v3.8.1.

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

The sanitizer preset runs the same suite under ASan/UBSan:

```sh
cmake --preset asan
cmake --build --preset asan
ctest --preset asan
```

## Tooling

| Command | Effect |
| --- | --- |
| `cmake --build --preset debug --target format` | rewrite sources with `.clang-format` |
| `cmake --build --preset debug --target format-check` | fail on unformatted sources |
| `cmake --build --preset debug --target tidy` | run `.clang-tidy` over `src/` |

The format and tidy targets are only created when `clang-format` and
`clang-tidy` are found. Homebrew's LLVM is keg-only, so its tools live in
`/opt/homebrew/opt/llvm/bin`; CMake looks there as well.

`.editorconfig`, `.clang-format` and `.clang-tidy` keep editors and CI
consistent.

## Editor support

CMake writes `compile_commands.json` into each preset build directory
(`build/release/compile_commands.json`, ...). Point clangd at it, for example
with a symlink at the repository root:

```sh
ln -sf build/release/compile_commands.json compile_commands.json
```

The symlink is git-ignored. Without a compilation database clangd falls back
to `../compile_flags.txt`, which belongs to another project in this directory
tree and reports bogus errors such as `'cln/cln.h' file not found`.

## Continuous integration

`.github/workflows/ci.yml` runs on every push and pull request: configure the
`ci` preset, build, run `ctest`, check formatting with a pinned clang-format,
and run clang-tidy.

## Project layout

```text
CMakeLists.txt          targets, dependencies, tooling targets
CMakePresets.json       debug / release / asan / ci presets
src/
  prime_palindrome.hpp  search primitives
  prime_palindrome.cpp
  main.cpp              search loop and output
tests/
  test_prime_palindrome.cpp
.github/workflows/ci.yml
```

## How it works

| Function | Role |
| --- | --- |
| `pp::palindromeFromUpper(upper)` | Mirrors the leading half into an odd-length palindrome: `12345` → `123454321`. |
| `pp::nextPalindrome(n)` | Smallest odd-length palindrome greater than `n`. For odd `n` it increments the left half and mirrors it; even input, or an even result, goes to `makePalindromeOdd`. |
| `pp::makePalindromeOdd(n)` | Increments `n`, skips multiples of 5, and builds an odd-length palindrome by mirroring the digits right of the midpoint. |
| `pp::nextPrimePalindromeFrom(n)` | Calls `nextPalindrome` until `isprobprime` accepts the result; returns `n` itself when it is already prime. |
| `pp::nextPrimePalindrome(n)` | Like `nextPrimePalindromeFrom`, but always moves past `n`. |
| `pp::chkCenter(n)` | Compares the two overlapping 3-digit windows at and just before the midpoint. Equal windows mean the four middle digits are identical; returns that value, else `-1`. |
| `pp::fmt(n)` | Inserts `,` every three digits. |

`main` keeps a `std::set<int>` of centre values, so each value is reported only
once, and exits when the set reaches ten entries.

## Output

Two kinds of lines are interleaved when `--print-palindromes` is set:

```text
988,888,888,…,891,242,198,…,888,889        prime palindrome (153 digits)
   3        388  4                          centre hit
centres: 10  iteration: 2,603  centre digit: 3   final hit, labelled
```

The summary columns are the running count of distinct centres, the zero-based
iteration at which the hit occurred, and the first digit of the repeated centre
value. The count and index are right-aligned in 4 and 11 columns.

The tenth hit is the last line of output, so it is printed with each value
labelled instead of in columns.

Without `--print-palindromes` the prime palindrome lines are omitted; centre
hits and the summary are still printed.

## Notes

- `isprobprime` is probabilistic, so matches are *probable* primes.
- The loop has no numeric bound: it ends only when ten distinct centres have
  been collected. Measured here: about 29 s of CPU time for 2,604 prime
  palindromes starting from 77 eights.
