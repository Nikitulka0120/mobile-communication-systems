#include "gold.h"

void cycle_offset(std::vector<int> &array)
{
    auto buffer = array.back();
    for (size_t i = array.size() - 1; i > 0; --i)
    {
        array[i] = array[i - 1];
    }
    array[0] = buffer;
}

int golds_generator(std::vector<int> &x, std::vector<int> &y)
{
    int output = x[4] ^ y[4];
    int back_x = x[3] ^ x[4];
    int back_y = y[1] ^ y[4];

    cycle_offset(x);
    cycle_offset(y);

    x[0] = back_x;
    y[0] = back_y;

    return output;
}
