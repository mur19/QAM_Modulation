#include "awgn_channel.h"
#include <cmath>

//конструктор
AwgnChannel::AwgnChannel() {
    std::random_device rd;
    gen.seed(rd());
}

//метод добавления шума к символам
std::vector<std::complex<double>> AwgnChannel::add_noise(
    const std::vector<std::complex<double>>& symbols, 
    double noise_variance) {
    
    std::vector<std::complex<double>> noised_symbols;
    noised_symbols.reserve(symbols.size());

    //RMSD - Root Mean Square Deviation (СКО)
    double RMSD = std::sqrt(noise_variance / 2.0);

    std::normal_distribution<double> dist(0.0, RMSD);

    for (const auto& symbol : symbols) {

        double noised_symbol_i = dist(gen);
        double noised_symbol_q = dist(gen);

        std::complex<double> noised_symbol(symbol.real() + noised_symbol_i, symbol.imag() + noised_symbol_q);

        noised_symbols.push_back(noised_symbol);
    }

    return noised_symbols;
}