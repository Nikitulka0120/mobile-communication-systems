#ifndef BITS_H
#define BITS_H

#include <vector>
#include <string>

void print_vector(std::vector<int> vec);
std::vector<int> generate_bits(std::string str);
std::string decode_bits(const std::vector<int> &bits);

#endif
