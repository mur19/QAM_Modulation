#include <iostream>
#include <vector>
#include <random>
#include <fstream> // чтобы сохранить результат в csv
#include <string>  

#include "qam_types.h"
#include "modulator.h"
#include "awgn_channel.h"
#include "demodulator.h"


std::vector<uint8_t> generate_bits(size_t count) {
    std::vector<uint8_t> bits;
    bits.reserve(count);
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 1);
    
    for (size_t i = 0; i < count; ++i) {
        bits.push_back(dist(gen));
    }
    return bits;
}

double calculate_ber(const std::vector<uint8_t>& bits_input, const std::vector<uint8_t>& bits_output) {
    
    size_t errors = 0;

    for (size_t i = 0; i < bits_input.size(); ++i) {
        errors += bits_input[i] ^ bits_output[i]; // ^ - это XOR то что нам нужно если биты разные то 1
    }

    return static_cast<double>(errors) / bits_input.size(); 
}

void simulation(QamType type, const std::string& type_name, std::ofstream& csvFile, size_t num_bits) {
    std::cout << "Запуск симуляции для " << type_name << "...\n";
    
    QamModulator modulator(type);
    AwgnChannel channel;
    QamDemodulator demodulator(type);

    std::vector<uint8_t> bits_input = generate_bits(num_bits);

    std::vector<std::complex<double>> symbols_input = modulator.modulate(bits_input);


    //по var от 0.05 до 1.5 <=> SNR_db от -2 до 13
    for (double var = 0.0; var <= 1.5; var += 0.05) { 

        std::vector<std::complex<double>> noised_symbols = channel.add_noise(symbols_input, var);

        std::vector<uint8_t> bits_output = demodulator.demodulate(noised_symbols);

        double ber = calculate_ber(bits_input, bits_output);

        // проверка случая нулевого шума
        if (var == 0.0) {
            std::cout << "var = 0 => ber = " << ber << std::endl;
        }

        csvFile << type_name << "," << var << "," << ber << "\n";

    }
    std::cout << "Симуляция для " << type_name << " завершена\n" << std::endl;
}

int main() {

    // удобное число = 2*4*6*10000
    const size_t num_bits = 480000; 

    std::ofstream csvFile("ber_results.csv");

    csvFile << "Modulation,Variance,BER\n";

    simulation(QamType::QPSK, "QPSK", csvFile, num_bits);
    simulation(QamType::QAM16, "QAM16", csvFile, num_bits);
    simulation(QamType::QAM64, "QAM64", csvFile, num_bits);
    
    csvFile.close();

    std::cout << "Результаты моделирования сохранены в ber_results.csv\n";
    
    return 0;
}