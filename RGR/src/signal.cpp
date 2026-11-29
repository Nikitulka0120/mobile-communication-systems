#include "signal.h"
#include <random>

std::vector<int> upsample_seq(std::vector<int> sequence, int N)
{
    std::vector<int> result;
    for (const auto &seq_element : sequence)
    {
        for (int i = 0; i < N; i++)
        {
            result.push_back(seq_element);
        }
    }
    return result;
}

std::vector<double> generate_noise(size_t size, double mu, double sigma)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<double> dist(mu, sigma);

    std::vector<double> noise(size);
    for (size_t i = 0; i < size; ++i)
    {
        noise[i] = dist(gen);
    }
    return noise;
}

int find_sync_position(const std::vector<double> &received_signal,const std::vector<int> &gold_seq, int N,
                       std::vector<double> &corr_values)
{
    std::vector<int> gold_upsampled = upsample_seq(gold_seq, N);
    int sync_len = gold_upsampled.size();

    int search_limit = received_signal.size() - sync_len;
    corr_values.resize(search_limit + 1, 0.0);

    double max_corr = -1e9;
    int best_pos = 0;

    for (int k = 0; k <= search_limit; k++)
    {
        double current_corr = 0.0;
        for (int j = 0; j < sync_len; j++)
        {
            double bipolar_ref = (gold_upsampled[j] == 1) ? 1.0 : -1.0;
            current_corr += received_signal[k + j] * bipolar_ref;
        }

        corr_values[k] = current_corr;

        if (current_corr > max_corr)
        {
            max_corr = current_corr;
            best_pos = k;
        }
    }

    return best_pos;
}

std::vector<int> demodulate_bits(const std::vector<double> &synced_signal, int N, int total_bits)
{
    double P = N / 2.0;
    std::vector<int> demodulated;

    for (int i = 0; i < total_bits; ++i)
    {
        double sum = 0.0;
        for (int j = 0; j < N; ++j)
        {
            sum += synced_signal[i * N + j];
        }

        demodulated.push_back(sum >= P ? 1 : 0);
    }

    return demodulated;
}
