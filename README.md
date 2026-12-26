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
make        # build bin/prime-palindrome and compile_commands.json
make run    # build if needed, then run
make clean  # remove bin/ and compile_commands.json
```

### Editor support

`make` also writes `compile_commands.json` for clangd and other language
servers, and refreshes it whenever the Makefile changes; `make compile_commands`
forces a rewrite (use it after overriding flags on the command line). Without
that file your editor falls back to `../compile_flags.txt`, which belongs to
another project in this directory tree and reports bogus errors such as
`'cln/cln.h' file not found`.

A running clangd picks the file up by itself — no editor restart. Measured:
about 30 s after the file is created or rewritten, clangd reloads it and
re-publishes diagnostics.

Override any of the defaults on the command line:

```sh
make CXX=g++ CXXFLAGS="-std=c++14 -O3 -march=native"
```

The Makefile finds CLN with `pkg-config --cflags-only-I cln` and
`pkg-config --libs-only-L cln`, falling back to `brew --prefix cln` and then to
`/usr/local`.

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
centres: 10  iteration: 2,603  centre digit: 3   final hit, labelled
```

The summary columns are the running count of distinct centres, the zero-based
iteration at which the hit occurred, and the first digit of the repeated centre
value. The count and index are right-aligned in 4 and 11 columns.

The tenth hit is the last line of output, so it is printed with each value
labelled instead of in columns.

## Notes

- `isprobprime` is probabilistic, so matches are *probable* primes.
- The loop has no numeric bound: it ends only when ten distinct centres have
  been collected. Measured here: about 29 s of CPU time for 2,604 prime
  palindromes.
- The source path contains spaces; the Makefile escapes them.
