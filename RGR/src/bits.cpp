#include "bits.h"
#include <iostream>
#include <vector>

void print_vector(std::vector<int> vec)
{
    for (const auto &element : vec)
    {
        std::cout << element << " ";
    }
    std::cout << std::endl;
}

std::vector<int> generate_bits(std::string str)
{
    std::vector<int> bits;
    for (unsigned char c : str)
    {
        for (int offset = (sizeof(char) * 8) - 1; offset >= 0; offset--)
        {
            bits.push_back((c >> offset) & 1);
        }
    }
    return bits;
}

std::string decode_bits(const std::vector<int> &bits)
{
    std::string decoded_str;
    for (size_t i = 0; i + 7 < bits.size(); i += 8)
    {
        unsigned char c = 0;
        for (int j = 0; j < 8; ++j)
        {
            c = (c << 1) | (bits[i + j] & 1);
        }
        decoded_str.push_back(static_cast<char>(c));
    }
    return decoded_str;
}
