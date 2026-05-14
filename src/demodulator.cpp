#include "demodulator.h"
#include <cmath>

//конструктор
QamDemodulator::QamDemodulator(QamType type) {
    modulation_type = type;
    normalize_energy();
}

// нормировка энергии сигнала
void QamDemodulator::normalize_energy() {
    switch (modulation_type) {
        case QamType::QPSK:
            normalization = 1.0 / std::sqrt(2.0);
            break;
        case QamType::QAM16:
            normalization = 1.0 / std::sqrt(10.0);
            break;
        case QamType::QAM64:
            normalization = 1.0 / std::sqrt(42.0);
            break;
    }
}

// демодуляция одной координаты (I или Q)
std::vector<uint8_t> QamDemodulator::demodulate_coordinate(double coordinate) const {
    if (modulation_type == QamType::QPSK) {
        if (coordinate > 0.0) return {1}; // +1
        else                  return {0}; // -1
    } 
    else if (modulation_type == QamType::QAM16) {
        if (coordinate > 2.0)       return {1, 0}; // +3
        else if (coordinate > 0.0)  return {1, 1}; // +1
        else if (coordinate > -2.0) return {0, 1}; // -1
        else                        return {0, 0}; // -3
    } 
    else if (modulation_type == QamType::QAM64) {
        if (coordinate > 6.0)       return {1, 0, 0}; // +7
        else if (coordinate > 4.0)  return {1, 0, 1}; // +5
        else if (coordinate > 2.0)  return {1, 1, 1}; // +3
        else if (coordinate > 0.0)  return {1, 1, 0}; // +1
        else if (coordinate > -2.0) return {0, 1, 0}; // -1
        else if (coordinate > -4.0) return {0, 1, 1}; // -3
        else if (coordinate > -6.0) return {0, 0, 1}; // -5
        else                        return {0, 0, 0}; // -7
    }
    return {};
}

// демодуляция всего вектора символов
std::vector<uint8_t> QamDemodulator::demodulate(const std::vector<std::complex<double>>& symbols) const {
    std::vector<uint8_t> bits;
    
    int bits_per_symbol = 0;

    switch (modulation_type) {
        case QamType::QPSK:  
            bits_per_symbol = 2; 
            break;
        case QamType::QAM16: 
            bits_per_symbol = 4; 
            break;
        case QamType::QAM64: 
            bits_per_symbol = 6; 
            break;
    }
    
    bits.reserve(symbols.size() * bits_per_symbol);

    for (const auto& symbol : symbols) {

        double scaled_symbol_i = symbol.real() / normalization;
        double scaled_symbol_q = symbol.imag() / normalization;

        std::vector<uint8_t> bits_i = demodulate_coordinate(scaled_symbol_i);
        std::vector<uint8_t> bits_q = demodulate_coordinate(scaled_symbol_q);

        bits.insert(bits.end(), bits_i.begin(), bits_i.end());
        bits.insert(bits.end(), bits_q.begin(), bits_q.end());
    }

    return bits;
}