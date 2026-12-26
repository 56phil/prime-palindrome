#include "prime_palindrome.hpp"

#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <cln/cln.h>
#include <sstream>
#include <string>

namespace {

std::string digitsOf(const cln::cl_I& n) {
  std::stringstream stream;
  stream << n;
  return stream.str();
}

bool isPalindrome(const std::string& digits) {
  return std::equal(digits.begin(), digits.begin() + digits.size() / 2,
                    digits.rbegin());
}

} // namespace

TEST_CASE("fmt groups digits in threes", "[fmt]") {
  CHECK(pp::fmt(cln::cl_I("0")) == "0");
  CHECK(pp::fmt(cln::cl_I("999")) == "999");
  CHECK(pp::fmt(cln::cl_I("1000")) == "1,000");
  CHECK(pp::fmt(cln::cl_I("1234567")) == "1,234,567");
}

TEST_CASE("chkCenter reports a run of four middle digits", "[centre]") {
  CHECK(pp::chkCenter(cln::cl_I("14444")) == 444);
  CHECK(pp::chkCenter(cln::cl_I("123456")) == -1);
}

TEST_CASE("nextPalindrome returns the next odd-length palindrome",
          "[palindrome]") {
  CHECK(pp::nextPalindrome(cln::cl_I("123")) == cln::cl_I("131"));
  CHECK(pp::nextPalindrome(cln::cl_I("143")) == cln::cl_I("151"));

  for (const char* input : {"123", "999", "12345", "98765"}) {
    const cln::cl_I n(input);
    const cln::cl_I next = pp::nextPalindrome(n);
    CHECK(next > n);
    CHECK(isPalindrome(digitsOf(next)));
  }
}

TEST_CASE("palindromeFromUpper mirrors the leading half", "[palindrome]") {
  CHECK(pp::palindromeFromUpper("7") == cln::cl_I("7"));
  CHECK(pp::palindromeFromUpper("1234") == cln::cl_I("1234321"));
  CHECK(pp::palindromeFromUpper("12345") == cln::cl_I("123454321"));
}

TEST_CASE("nextPrimePalindromeFrom accepts n itself", "[prime]") {
  CHECK(pp::nextPrimePalindromeFrom(cln::cl_I("131")) == cln::cl_I("131"));
  CHECK(pp::nextPrimePalindromeFrom(cln::cl_I("121")) == cln::cl_I("131"));
}

TEST_CASE("nextPrimePalindrome skips composite palindromes", "[prime]") {
  CHECK(pp::nextPrimePalindrome(cln::cl_I("131")) == cln::cl_I("151"));
}
