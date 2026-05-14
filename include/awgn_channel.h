#pragma once

#include <vector>
#include <complex>
#include <random>

class AwgnChannel {
public:
    AwgnChannel();

    std::vector<std::complex<double>> add_noise(
        const std::vector<std::complex<double>>& symbols, 
        double noise_variance // sigma^2
    );

private:
    std::mt19937 gen;
};