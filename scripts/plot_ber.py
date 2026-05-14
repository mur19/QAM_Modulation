import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

def main():

    csv_file = 'ber_results.csv'

    df = pd.read_csv(csv_file)

    plt.figure(figsize=(10, 6))

    modulations = ['QPSK', 'QAM16', 'QAM64']
    colors = {'QPSK': 'blue', 'QAM16': 'red', 'QAM64': 'green'}
    markers = {'QPSK': 'o', 'QAM16': 's', 'QAM64': '^'}

    for mod in modulations:

        mod_data = df[df['Modulation'] == mod]

        mod_data = mod_data[mod_data['BER'] > 0] 
        
        """
        привычнее смотреть на обычные графики помехоустойчивости
        BER vs SNR_db(=10*np.log10(1/sigma^2)), оставляю 
        их закоментированными (ведь в задании их не просили)
        """
        # plt.plot(10*np.log10(1/mod_data['Variance']), mod_data['BER'],
        #          label=mod, color=colors[mod], marker=markers[mod])

        plt.plot(mod_data['Variance'], mod_data['BER'],
                    label=mod, color=colors[mod], marker=markers[mod])


    plt.yscale('log')
    
    plt.xlabel('Дисперсия шума $\sigma^2$', fontsize=12)
    plt.ylabel('BER', fontsize=12)
    plt.title('Зависимость BER от дисперсии шума', fontsize=14)

    plt.grid(True, which="major", ls="-")
    plt.grid(True, which="minor", ls="--")
    
    plt.legend(fontsize=12)

    plt.tight_layout()

    image = 'BER vs sigma2.png'
    plt.savefig(image)
    print(f"График {image} построен")

if __name__ == '__main__':

    main()