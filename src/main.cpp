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
  out << "Usage: " << program << " [--print-palindromes]\n"
      << "\n"
      << "Searches for prime palindromes and stops after ten distinct centre "
         "values.\n"
      << "\n"
      << "  -p, --print-palindromes  print every prime palindrome as it is "
         "found\n"
      << "  -h, --help               show this help and exit\n";
}

} // namespace

int main(int argc, char* argv[]) {
  bool printPalindromes = false;
  for (int i = 1; i < argc; ++i) {
    const std::string argument = argv[i];
    if (argument == "-p" || argument == "--print-palindromes") {
      printPalindromes = true;
    } else if (argument == "-h" || argument == "--help") {
      printUsage(std::cout, argv[0]);
      return 0;
    } else {
      std::cerr << "Unknown argument: " << argument << '\n';
      printUsage(std::cerr, argv[0]);
      return 2;
    }
  }

  std::string eights;
  eights.insert(0, 153, '8');
  cln::cl_I n(eights.c_str());

  std::set<int> centres;
  std::cout.flags(std::ios::right);

  long iteration = 0;
  do {
    n = pp::nextPrimePalindrome(n);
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
        } else {
          std::cout << std::setw(4) << centres.size() << std::setw(11)
                    << pp::fmt(iteration) << std::setw(3)
                    << pp::fmt(centre).substr(0, 1) << '\n';
        }
      }
    }
    iteration++;
  } while (centres.size() < 10);
  return 0;
}
