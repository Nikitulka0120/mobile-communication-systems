#include <vector>
#include <iostream>
#include <cstdlib>
#include <chrono>
#include <matplot/matplot.h>

using namespace matplot;

void print_vector(const std::vector<int> &vec)
{
    for (const auto &element : vec)
    {
        std::cout << element << " ";
    }
    std::cout << std::endl;
}

std::vector<int> generate_seq(int N)
{
    std::vector<int> seq(N);
    for (int i = 0; i < N; i++)
    {
        seq[i] = rand() % 2;
    }
    return seq;
}

std::vector<int> calculate_crc(std::vector<int> sequence, const std::vector<int> &polynom, bool sender)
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

    for (size_t sec_runner = 0; sec_runner <= sequence.size() - len_poly; sec_runner++)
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

bool find_errors(const std::vector<int> &data, const std::vector<int> &polynom)
{
    std::vector<int> crc_received = calculate_crc(data, polynom, false);
    for (const auto &element : crc_received)
    {
        if (element)
        {
            return true;
        }
    }
    return false;
}

std::vector<int> generate_poly(int crc_len)
{
    std::vector<int> poly = generate_seq(crc_len + 1);
    poly.front() = 1;
    poly.back() = 1;
    return poly;
}

int main()
{
    srand(100);
    int N = 46;

    std::vector<int> sequence = generate_seq(N);
    std::vector<int> polynom = {1, 1, 0, 1, 1, 0, 0, 1};
    std::vector<int> crc = calculate_crc(sequence, polynom, true);
    std::cout << "###### Размер последовательности: " << N << " ######" << std::endl;
    std::cout << "Исходная последовательность: ";
    print_vector(sequence);
    std::cout << "crc: ";
    print_vector(crc);

    std::vector<int> to_rx_seq = sequence;
    to_rx_seq.insert(to_rx_seq.end(), crc.begin(), crc.end());
    std::cout << "Последовательность с crc: ";
    print_vector(to_rx_seq);
    if (find_errors(to_rx_seq, polynom))
    {
        std::cout << "Найдена ошибка при передаче" << std::endl;
    }
    else
    {
        std::cout << "Все ок" << std::endl;
    }

    N = 250;
    std::vector<int> sequence_250 = generate_seq(N);
    std::vector<int> crc_250 = calculate_crc(sequence_250, polynom, true);
    std::cout << "###### Размер последовательности: " << N << " ######" << std::endl;
    std::cout << "Исходная последовательность: ";
    print_vector(sequence_250);
    std::cout << "crc: ";
    print_vector(crc_250);

    std::vector<int> to_rx_seq_250 = sequence_250;
    to_rx_seq_250.insert(to_rx_seq_250.end(), crc_250.begin(), crc_250.end());
    std::cout << "Последовательность с crc: ";
    print_vector(to_rx_seq_250);
    if (find_errors(to_rx_seq_250, polynom))
    {
        std::cout << "Найдена ошибка при передаче" << std::endl;
    }
    else
    {
        std::cout << "Все ок" << std::endl;
    }

    int detected = 0;
    int undetected = 0;
    for (size_t i = 0; i < 250 + crc_250.size(); i++)
    {
        to_rx_seq_250[i] = !to_rx_seq_250[i];
        if (find_errors(to_rx_seq_250, polynom))
            detected++;
        else
            undetected++;
        to_rx_seq_250[i] = !to_rx_seq_250[i];
    }
    std::cout << "Обнаружено ошибок: " << detected << std::endl;
    std::cout << "Не обнаружено ошибок: " << undetected << std::endl;

    std::cout << "\n###### Дополнительное задание: Зависимость Processing Delay от длины CRC ######" << std::endl;

    std::vector<double> crc_sizes;
    for (int i = 2; i <= 32; i++)
    {
        crc_sizes.push_back(i);
    }

    std::vector<double> delays_250;
    std::vector<double> delays_1000;

int RUNS = 1000;

for (int cur_N : {250, 1000})
{
    std::vector<int> data = generate_seq(cur_N);
    std::vector<double> delays;
    delays.reserve(31);

    for (int crc_size = 2; crc_size <= 32; crc_size++)
    {
        std::vector<int> poly = generate_poly(crc_size);

        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < RUNS; i++)
        {
            auto res = calculate_crc(data, poly, true);
        }
        auto end = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double, std::micro> total = end - start;
        delays.push_back(total.count() / RUNS);
    }

    if (cur_N == 250)
        delays_250 = delays;
    else
        delays_1000 = delays;
}
    auto fig = figure();
    auto ax = fig->current_axes();

    auto lines = ax->plot(crc_sizes, delays_250, crc_sizes, delays_1000);
    lines[0]->line_width(2.0);
    lines[0]->color("blue");

    lines[1]->line_width(2.0);
    lines[1]->color("red");

    ax->title("Processing Delay");
    ax->xlabel("CRC size");
    ax->ylabel("Processing Delay (мкс)");
    ax->legend({"to_rx_seq = 250 B", "to_rx_seq = 1000 B"});
    ax->grid(true);

    show();

    return 0;
}
