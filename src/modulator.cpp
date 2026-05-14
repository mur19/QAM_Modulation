#include "modulator.h"
#include <cmath>

//конструктор
QamModulator::QamModulator(QamType type) { 
    modulation_type = type;
    normalize_energy();
}

// нормировка энергии сигнала
void QamModulator::normalize_energy() {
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

// модуляция одной координаты по грею
static double half_modulate_with_gray_code(uint8_t bits, int bits_per_coordinate) {
    if (bits_per_coordinate == 1) { 
        switch (bits) {
            case 0b0: return -1.0;
            case 0b1: return  1.0;
            default: return 0.0;
        }
    } 
    else if (bits_per_coordinate == 2) {
        switch (bits) {
            case 0b00: return -3.0;
            case 0b01: return -1.0;
            case 0b11: return  1.0;
            case 0b10: return  3.0;
            default: return 0.0;
        }
    } 
    else if (bits_per_coordinate == 3) {
        switch (bits) {
            case 0b000: return -7.0;
            case 0b001: return -5.0;
            case 0b011: return -3.0;
            case 0b010: return -1.0;
            case 0b110: return  1.0;
            case 0b111: return  3.0;
            case 0b101: return  5.0;
            case 0b100: return  7.0;
            default: return 0.0;
        }
    }
    return 0.0;
}

// основной метод модуляции
std::vector<std::complex<double>> QamModulator::modulate(const std::vector<uint8_t>& bits_input) const {
    
    std::vector<std::complex<double>> symbols;
    
    int bits_per_symbol = 0;
    int bits_per_coordinate = 0;
    
    if (modulation_type == QamType::QPSK) {
        bits_per_symbol = 2;
        bits_per_coordinate = 1;
    } else if (modulation_type == QamType::QAM16) {
        bits_per_symbol = 4;
        bits_per_coordinate = 2;
    } else if (modulation_type == QamType::QAM64) {
        bits_per_symbol = 6;
        bits_per_coordinate = 3;
    }

    size_t num_symbols = bits_input.size() / bits_per_symbol;
    symbols.reserve(num_symbols); // резервируем память под num_symbols элементов

    for (size_t i = 0; i < num_symbols * bits_per_symbol; i += bits_per_symbol) {

        uint8_t bits_i = 0;
        uint8_t bits_q = 0;

        for (int j = 0; j < bits_per_coordinate; ++j) {
            bits_i = (bits_i << 1) | (bits_input[i + j] & 1);
        }

        for (int j = 0; j < bits_per_coordinate; ++j) {
            bits_q = (bits_q << 1) | (bits_input[i + bits_per_coordinate + j] & 1);
        }

        double symbol_i = half_modulate_with_gray_code(bits_i, bits_per_coordinate);
        double symbol_q = half_modulate_with_gray_code(bits_q, bits_per_coordinate);

        std::complex<double> symbol(symbol_i * normalization, symbol_q * normalization);

        symbols.push_back(symbol);
    }

    return symbols;
}