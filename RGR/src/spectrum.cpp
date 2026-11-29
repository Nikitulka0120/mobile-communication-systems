#include "spectrum.h"
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <kiss_fft.h>

std::vector<double> get_amplitude_spectrum(std::vector<double> samples)
{
    int len = samples.size();
    kiss_fft_cfg cfg = kiss_fft_alloc(len, 0, NULL, NULL);

    std::vector<kiss_fft_cpx> in(len);
    std::vector<kiss_fft_cpx> out(len);

    for (int i = 0; i < len; i++)
    {
        in[i].r = samples[i];
        in[i].i = 0;
    }

    kiss_fft(cfg, in.data(), out.data());
    free(cfg);

    std::vector<double> amps;
    for (int i = 0; i < len; i++)
    {
        double mag = sqrt(out[i].r * out[i].r + out[i].i * out[i].i) / len;
        amps.push_back(mag);
    }

    std::rotate(amps.begin(), amps.begin() + len / 2, amps.end());
    return amps;
}

std::vector<double> make_freq_axis(size_t len, double fs)
{
    std::vector<double> f(len);
    for (size_t i = 0; i < len; ++i)
    {
        f[i] = -fs / 2.0 + fs * static_cast<double>(i) / static_cast<double>(len);
    }
    return f;
}
