#pragma once

#include <cln/cln.h>
#include <string>

namespace pp {

// Largest value of a run of identical digits centred in `n`, or -1 when the
// four middle digits are not all equal.
int chkCenter(const cln::cl_I& n);

// Smallest odd-length palindrome greater than `n`, skipping multiples of five.
cln::cl_I makePalindromeOdd(cln::cl_I n);

// Smallest odd-length palindrome greater than `n`.
cln::cl_I nextPalindrome(const cln::cl_I& n);

// Smallest probable prime palindrome greater than `n`.
cln::cl_I nextPrimePalindrome(cln::cl_I n);

// Decimal representation of `n` with thousands separators.
std::string fmt(const cln::cl_I& n);

} // namespace pp
