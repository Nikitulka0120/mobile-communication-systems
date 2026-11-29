#include <iostream>
#include <string>
#include <vector>
#include <matplot/matplot.h>
#include <algorithm>
#include <random>

#include "bits.h"
#include "crc.h"
#include "gold.h"
#include "signal.h"
#include "spectrum.h"

using namespace matplot;

int main(int argc, char const *argv[])
{
    // task 1
    std::string string_data;
    std::cout << "Введите имя и фамилию латиницей: ";
    std::getline(std::cin, string_data);
    std::cout << string_data;

    // task 2
    std::vector<int> to_ascii = generate_bits(string_data);
    int L = to_ascii.size();
    print_vector(to_ascii);
    figure();
    auto plt_bits = plot(to_ascii);
    xlabel("Bit");
    ylabel("Value");
    plt_bits->line_width(3.0);
    title("Битовая последоватьельность Ascii");
    ylim({0, 2});

    // task 3
    std::vector<int> polynom = {1, 1, 0, 1, 1, 0, 0, 1};

    std::vector<int> crc = calculate_crc(to_ascii, polynom, 1);
    int M = crc.size();
    std::cout << "crc: ";
    print_vector(crc);
    std::vector<int> packet = to_ascii;
    packet.insert(packet.end(), crc.begin(), crc.end());

    // task 4
    std::vector<int> x1 = {1, 1, 0, 1, 0};
    std::vector<int> y1 = {0, 0, 0, 0, 1};
    std::vector<int> gold_seq;
    for (size_t i = 0; i < GOLD; i++)
    {
        gold_seq.push_back(golds_generator(x1, y1));
    }
    packet.insert(packet.begin(), gold_seq.begin(), gold_seq.end());
    int G = gold_seq.size();
    std::cout << "\nПолученная последовательность Голда: ";
    print_vector(gold_seq);
    figure();
    auto plt_gold = plot(packet);
    xlabel("Bit");
    ylabel("Value");
    plt_gold->line_width(3.0);
    plt_gold->color("red");
    title("Визуализация последовательности Голда + данных");
    ylim({0, 2});

    // task 5
    int N = 10;
    std::vector<int> upsampled_data = upsample_seq(packet, N);
    figure();
    auto plt_upsampled = plot(upsampled_data);
    xlabel("Samples");
    ylabel("Value");
    plt_upsampled->line_width(3.0);
    plt_upsampled->color("red");
    title("Преобразованная последовательность");
    ylim({0, 2});

    // task 6
    int max_shift = N * (L + M + G);
    int elements = 2 * max_shift;
    int position = 0;
    std::vector<int> signal(elements, 0);
    std::cout << "Введите задержку сигнала (от 0 до " << max_shift << "):";
    std::cin >> position;

    if (position < 0)
    {
        position = 0;
    }
    else if (position > max_shift)
    {
        position = max_shift;
    }

    std::copy(upsampled_data.begin(), upsampled_data.end(), signal.begin() + position);
    figure();
    auto plt_signal = plot(signal);
    xlabel("Samples");
    ylabel("Value");
    plt_signal->line_width(2.0);
    plt_signal->color("blue");
    title("Массив Signal со сдвигом");
    ylim({-0.2, 1.2});
    show();

    // task 7
    float sigma = 0.0f;
    std::cout << "Введите среднеквадратическое отклонение шума sigma (например, 0.2): ";
    std::cin >> sigma;

    double mu = 0.0;
    std::vector<double> noise = generate_noise(signal.size(), mu, sigma);
    std::vector<double> noisy_signal(signal.size());
    for (size_t i = 0; i < signal.size(); ++i)
    {
        noisy_signal[i] = signal[i] + noise[i];
    }
    figure();
    auto plt_noisy = plot(noisy_signal);
    xlabel("Samples");
    ylabel("Amplitude");
    plt_noisy->line_width(1.5);
    plt_noisy->color("green");
    title("Зашумленный сигнал (Signal + Noise)");
    grid(on);
    show();

    // task 8
    std::vector<double> corr_values;
    int detected_pos = find_sync_position(noisy_signal, gold_seq, N, corr_values);

    std::cout << "\nЗаданная задержка (position): " << position << std::endl;
    std::cout << "Найденное начало синхросигнала: " << detected_pos << std::endl;
    std::vector<double> synced_signal(noisy_signal.begin() + detected_pos, noisy_signal.end());
    std::cout << "Размер массива после удаления лишних отсчетов: " << synced_signal.size() << std::endl;

    figure();
    auto plt_corr = plot(corr_values);
    xlabel("Sample shift (k)");
    ylabel("Correlation");
    plt_corr->line_width(2.0);
    plt_corr->color("purple");
    title("Функция взаимной корреляции (пик = начало пакета)");
    grid(on);
    show();

    // task 9
    int total_bits = L + M + G;
    std::vector<int> recovered_bits = demodulate_bits(synced_signal, N, total_bits);

    std::cout << "\nОжидаемое количество бит (L+M+G): " << total_bits << std::endl;
    std::cout << "Получено бит после демодуляции: " << recovered_bits.size() << std::endl;
    std::cout << "Восстановленная битовая последовательность: ";
    print_vector(recovered_bits);

    // task 10
    if (recovered_bits.size() > static_cast<size_t>(G))
    {
        recovered_bits.erase(recovered_bits.begin(), recovered_bits.begin() + G);
    }

    std::cout << "\nДлина после удаления синхропоследовательности (L+M): " << recovered_bits.size() << std::endl;
    std::cout << "Данные + CRC: ";
    print_vector(recovered_bits);

    // task 11
    std::vector<int> rx_crc = calculate_crc(recovered_bits, polynom, false);
    std::cout << "\nОстаток от деления на приемнике (CRC): ";
    print_vector(rx_crc);

    if (find_errors(recovered_bits, polynom))
    {
        std::cout << "Найдена ошибка при передаче";
    }
    else
    {
        std::cout << "Все ок! Ошибок не обнаружено" << std::endl;
        recovered_bits.erase(recovered_bits.end() - M, recovered_bits.end());
        std::string restored_text = decode_bits(recovered_bits);
        std::cout << "Восстановленный текст: " << restored_text << std::endl;
    }

 // task 12-13
    double fs = 1000.0;

    struct Variant {
        int N;
        std::string name;
        std::string color;
    };
    std::vector<Variant> variants = {
        {N / 2, "Короткие (N/2 = " + std::to_string(N / 2) + ")", "red"},
        {N,"Средние (N = "   + std::to_string(N)+ ")", "blue"},
        {N * 2, "Длинные (2N = "  + std::to_string(N * 2) + ")", "green"},
    };
    for (int noisy = 0; noisy <= 1; ++noisy)
    {
        figure();
        hold(on);

        for (const auto &v : variants)
        {
            std::vector<int> up = upsample_seq(packet, v.N);
            std::vector<double> sig(up.begin(), up.end());

            if (noisy)
            {
                std::vector<double> n = generate_noise(sig.size(), mu, sigma);
                for (size_t i = 0; i < sig.size(); ++i)
                    sig[i] += n[i];
            }

            std::vector<double> spec = get_amplitude_spectrum(sig);
            std::vector<double> f = make_freq_axis(spec.size(), fs);

            auto p = plot(f, spec);
            p->line_width(1.5);
            p->color(v.color);
            p->display_name(v.name);
        }

        hold(off);
        title(noisy ? "Спектры ЗАШУМЛЁННОГО сигнала" : "Спектры ИСХОДНОГО сигнала");
        xlabel("Частота, Гц");
        ylabel("Амплитуда");
        legend({"Короткие (N = " + std::to_string(N / 2) + ")",
                "Средние (N = "   + std::to_string(N)     + ")",
                "Длинные (N = "  + std::to_string(N * 2) + ")"});
        grid(on);
        show();
    }


    return 0;
}
