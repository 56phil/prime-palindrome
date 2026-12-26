/*
 main.cpp
 prime-palindrome

 Created by Philip Huffman on 15MAR18.
 Copyright © 2018 Philip Huffman. All rights reserved.
*/

#include "prime_palindrome.hpp"

#include <cln/cln.h>
#include <iomanip>
#include <iostream>
#include <set>
#include <string>
#include <utility>

namespace {

void printUsage(std::ostream& out, const char* program) {
  out << "Usage: " << program << " [--print-palindromes] <upper-part>\n"
      << "\n"
      << "Mirrors <upper-part> into the first palindrome, then searches upward "
         "for prime\n"
      << "palindromes until ten distinct centre values have been seen.\n"
      << "\n"
      << "  -p, --print-palindromes  print every prime palindrome as it is "
         "found\n"
      << "  -h, --help               show this help and exit\n";
}

int usageError(const std::string& message, const char* program) {
  std::cerr << message << '\n';
  printUsage(std::cerr, program);
  return 2;
}

bool isValidUpperPart(const std::string& upper) {
  return upper.size() >= 2 && upper.front() != '0' &&
         upper.find_first_not_of("0123456789") == std::string::npos;
}

} // namespace

int main(int argc, char* argv[]) {
  bool printPalindromes = false;
  bool endOfOptions = false;
  bool haveUpperPart = false;
  std::string upperPart;

  for (int i = 1; i < argc; ++i) {
    const std::string argument = argv[i];
    if (!endOfOptions && argument == "--") {
      endOfOptions = true;
    } else if (!endOfOptions &&
               (argument == "-p" || argument == "--print-palindromes")) {
      printPalindromes = true;
    } else if (!endOfOptions && (argument == "-h" || argument == "--help")) {
      printUsage(std::cout, argv[0]);
      return 0;
    } else if (!endOfOptions && !argument.empty() && argument.front() == '-') {
      return usageError("Unknown argument: " + argument, argv[0]);
    } else if (haveUpperPart) {
      return usageError("Unexpected argument: " + argument, argv[0]);
    } else {
      upperPart = argument;
      haveUpperPart = true;
    }
  }

  if (!haveUpperPart) {
    return usageError("Missing <upper-part> argument.", argv[0]);
  }
  if (!isValidUpperPart(upperPart)) {
    return usageError("<upper-part> must be at least two decimal digits "
                      "without a leading zero.",
                      argv[0]);
  }

  cln::cl_I n = pp::palindromeFromUpper(upperPart);
  std::set<int> centres;
  std::cout.flags(std::ios::right);

  long iteration = 0;
  for (;;) {
    n = pp::nextPrimePalindromeFrom(n);
    if (printPalindromes) {
      std::cout << pp::fmt(n) << '\n';
    }

    const int centre = pp::chkCenter(n);
    if (centre >= 0) {
      const std::pair<std::set<int>::iterator, bool> inserted =
          centres.insert(centre);
      if (inserted.second) {
        if (centres.size() >= 10) {
          // Final result: label each value so the last line is self-describing.
          std::cout << "centres: " << centres.size()
                    << "  iteration: " << pp::fmt(iteration)
                    << "  centre digit: " << pp::fmt(centre).substr(0, 1)
                    << '\n';
          break;
        }
        std::cout << std::setw(4) << centres.size() << std::setw(11)
                  << pp::fmt(iteration) << std::setw(3)
                  << pp::fmt(centre).substr(0, 1) << '\n';
      }
    }

    iteration++;
    n = pp::nextPalindrome(n);
  }
  return 0;
}
