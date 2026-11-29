#ifndef SPECTRUM_H
#define SPECTRUM_H

#include <vector>

std::vector<double> get_amplitude_spectrum(std::vector<double> samples);
std::vector<double> make_freq_axis(size_t len, double fs);

#endif
