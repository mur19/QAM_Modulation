#pragma once

#include <vector>
#include <complex>
#include <cstdint> // для uint8_t
#include "qam_types.h"

class QamModulator {
public:

    explicit QamModulator(QamType type);

    std::vector<std::complex<double>> modulate(const std::vector<uint8_t>& bits_input) const;

private:
    QamType modulation_type;
    double normalization;
    
    void normalize_energy();
};