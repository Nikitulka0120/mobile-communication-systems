#include "crc.h"

std::vector<int> calculate_crc(std::vector<int> sequence, std::vector<int> &polynom, bool sender)
{
    int len_poly = polynom.size();
    int len_crc = len_poly - 1;
    if (sender)
    {
        for (int i = 0; i < len_crc; i++)
        {
            sequence.push_back(0);
        }
    }

    for (int sec_runner = 0; sec_runner <= sequence.size() - len_poly; sec_runner++)
    {
        if (sequence[sec_runner] == 1)
        {
            for (int poly_runner = 0; poly_runner < len_poly; poly_runner++)
            {
                sequence[sec_runner + poly_runner] = sequence[sec_runner + poly_runner] ^ polynom[poly_runner];
            }
        }
    }
    std::vector<int> crc(sequence.end() - len_crc, sequence.end());
    return crc;
}

bool find_errors(std::vector<int> data, std::vector<int> polynom)
{
    std::vector<int> crc_received = calculate_crc(data, polynom, 0);
    for (const auto &element : crc_received)
    {
        if (element)
        {
            return 1;
        }
    }
    return 0;
}
