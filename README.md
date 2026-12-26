# prime-palindrome

Search for prime palindromes that repeat a block of digits at their centre.

The program starts from a 153-digit number made entirely of eights and walks
upward through palindromes, keeping only the probable primes. Every prime
palindrome is printed with thousands separators. When the middle of a
palindrome is a run of four or more identical digits, that run is reported as a
*centre hit*; the search stops once ten distinct centre values have been seen.

## Requirements

| Tool | Version | Notes |
| --- | --- | --- |
| C++ compiler | C++14 | `clang++` or `g++` |
| [CLN](https://www.ginac.de/CLN/) | 1.3.x | `brew install cln` |
| `make` | any | |
| `pkg-config` | optional | used to locate CLN when present |

CLN is the only non-standard dependency: header `cln/cln.h`, library `-lcln`.
The rest of the code uses the C++ standard library.

## Build and run

```sh
make        # build bin/prime-palindrome
make run    # build if needed, then run
make clean  # remove bin/
```

Override any of the defaults on the command line:

```sh
make CXX=g++ CXXFLAGS="-std=c++14 -O3 -march=native"
```

The Makefile finds CLN with `pkg-config --cflags-only-I cln` and
`pkg-config --libs-only-L cln`, falling back to `brew --prefix cln` and then to
`/usr/local`.

### Xcode

`cln test/cln test.xcodeproj` is the original project. Its header and library
search paths are hard-coded to `/usr/local/Cellar/cln/1.3.4`, which does not
exist on Apple-silicon Homebrew (prefix `/opt/homebrew`). Use the Makefile, or
point the target's search paths at your CLN installation.

## How it works

| Function | Role |
| --- | --- |
| `nextPalindrome(n)` | Smallest palindrome greater than `n`. For odd `n` it increments the left half and mirrors it; even input, or an even result, goes to `makePalindromeOdd`. |
| `makePalindromeOdd(n)` | Increments `n`, skips multiples of 5, and builds an odd-length palindrome by mirroring the digits right of the midpoint. |
| `nextPrimePalindrome(n)` | Calls `nextPalindrome` until `isprobprime` accepts the result. |
| `chkCenter(n)` | Compares the two overlapping 3-digit windows at and just before the midpoint. Equal windows mean the four middle digits are identical; returns that value, else `-1`. |
| `fmt(n)` | Inserts `,` every three digits. |

`main` keeps a `std::set<int>` of centre values, so each value is reported only
once, and exits when the set reaches ten entries.

## Output

Two kinds of lines are interleaved:

```text
988,888,888,…,891,242,198,…,888,889        prime palindrome (153 digits)
   3        388  4                          centre hit
```

The summary columns are the running count of distinct centres, the zero-based
iteration at which the hit occurred, and the first digit of the repeated centre
value. The count and index are right-aligned in 4 and 11 columns.

## Notes

- `isprobprime` is probabilistic, so matches are *probable* primes.
- The loop has no numeric bound: it ends only when ten distinct centres have
  been collected. Measured here: about 29 s of CPU time for 2,604 prime
  palindromes.
- The source path contains spaces; the Makefile escapes them.
