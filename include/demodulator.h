#pragma once

#include <vector>
#include <complex>
#include <cstdint> //для uint8_t
#include "qam_types.h"

class QamDemodulator {
public:
    explicit QamDemodulator(QamType type);

    std::vector<uint8_t> demodulate(const std::vector<std::complex<double>>& symbols) const;

private:
    QamType modulation_type;
    double normalization;

    void normalize_energy();

    std::vector<uint8_t> demodulate_coordinate(double coordinate) const;
};