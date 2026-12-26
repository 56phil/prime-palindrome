#include "prime_palindrome.hpp"

#include <algorithm>
#include <sstream>

namespace pp {

cln::cl_I palindromeFromUpper(const std::string& upper) {
  std::string digits = upper;
  std::string mirrored = upper.substr(0, upper.size() - 1);
  std::reverse(mirrored.begin(), mirrored.end());
  digits.append(mirrored);
  return {digits.c_str()};
}

int chkCenter(const cln::cl_I& n) {
  std::stringstream stream;
  stream << n;
  const std::string digits = stream.str();
  const long middle = static_cast<long>(digits.length() / 2);
  const int left = std::stoi(digits.substr(middle - 1, 3));
  const int right = std::stoi(digits.substr(middle, 3));
  if (left == right) {
    return left;
  }
  return -1;
}

cln::cl_I nextPrimePalindrome(cln::cl_I n) {
  do {
    n = nextPalindrome(n);
  } while (!cln::isprobprime(n));
  return n;
}

cln::cl_I nextPrimePalindromeFrom(cln::cl_I n) {
  while (!cln::isprobprime(n)) {
    n = nextPalindrome(n);
  }
  return n;
}

cln::cl_I nextPalindrome(const cln::cl_I& n) {
  if (n < 11) {
    return 11;
  }
  if (n < 101) {
    return 101;
  }
  if (!cln::oddp(n)) {
    return makePalindromeOdd(n);
  }

  std::stringstream first;
  first << n;
  std::string digits = first.str();
  std::string result;
  const long middle = static_cast<long>(digits.length() / 2);

  if (digits.length() % 2 == 0) {
    digits.insert(middle, 1, '0');
    result = digits;
  } else {
    result = digits.substr(0, middle + 1);
    const cln::cl_I incremented = cln::cl_I(result.c_str()) + 1;
    std::stringstream second;
    second << incremented;
    result = second.str();
    std::string mirrored = result.substr(0, middle);
    std::reverse(mirrored.begin(), mirrored.end());
    result.append(mirrored);
  }

  const cln::cl_I candidate(result.c_str());
  if (cln::oddp(candidate)) {
    return candidate;
  }
  return makePalindromeOdd(candidate);
}

std::string fmt(const cln::cl_I& n) {
  std::stringstream stream;
  stream << n;
  std::string digits = stream.str();

  for (long i = static_cast<long>(digits.length()) - 3; i > 0; i -= 3) {
    digits.insert(i, 1, ',');
  }
  return digits;
}

cln::cl_I makePalindromeOdd(cln::cl_I n) {
  n++;
  if (cln::mod(n, 5) == 0) {
    n += 2;
  }

  std::stringstream stream;
  stream << n;
  const std::string digits = stream.str();
  const long middle = static_cast<long>(digits.length() / 2);
  const std::string mirror_source = digits.substr(middle + 1, middle);

  std::string mirrored = mirror_source;
  std::reverse(mirrored.begin(), mirrored.end());
  std::string centre = "0";
  mirrored.append(centre.append(mirror_source));
  return {mirrored.c_str()};
}

} // namespace pp
