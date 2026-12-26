#pragma once

#include <cln/cln.h>
#include <string>

namespace pp {

// Largest value of a run of identical digits centred in `n`, or -1 when the
// four middle digits are not all equal.
int chkCenter(const cln::cl_I& n);

// Builds the odd-length palindrome whose upper (leading) half is `upper`, e.g.
// "12345" -> 123454321. `upper` must be non-empty decimal digits.
cln::cl_I palindromeFromUpper(const std::string& upper);

// Smallest odd-length palindrome greater than `n`, skipping multiples of five.
cln::cl_I makePalindromeOdd(cln::cl_I n);

// Smallest odd-length palindrome greater than `n`.
cln::cl_I nextPalindrome(const cln::cl_I& n);

// Smallest probable prime palindrome greater than `n`.
cln::cl_I nextPrimePalindrome(cln::cl_I n);

// Smallest probable prime palindrome at or after `n`.
cln::cl_I nextPrimePalindromeFrom(cln::cl_I n);

// Decimal representation of `n` with thousands separators.
std::string fmt(const cln::cl_I& n);

} // namespace pp
