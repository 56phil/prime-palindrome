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

int main() {
  std::string eights;
  eights.insert(0, 153, '8');
  cln::cl_I n(eights.c_str());

  std::set<int> centres;
  std::cout.flags(std::ios::right);

  long iteration = 0;
  do {
    n = pp::nextPrimePalindrome(n);
    std::cout << pp::fmt(n) << '\n';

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
