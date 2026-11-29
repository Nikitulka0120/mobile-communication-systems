#ifndef CRC_H
#define CRC_H

#include <vector>

std::vector<int> calculate_crc(std::vector<int> sequence, std::vector<int> &polynom, bool sender);
bool find_errors(std::vector<int> data, std::vector<int> polynom);

#endif
