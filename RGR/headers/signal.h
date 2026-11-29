#ifndef SIGNAL_H
#define SIGNAL_H

#include <vector>

std::vector<int> upsample_seq(std::vector<int> sequence, int N);
std::vector<double> generate_noise(size_t size, double mu, double sigma);
int find_sync_position(const std::vector<double> &received_signal, const std::vector<int> &gold_seq, int N,
                       std::vector<double> &corr_values);
std::vector<int> demodulate_bits(const std::vector<double> &synced_signal, int N, int total_bits);

#endif
