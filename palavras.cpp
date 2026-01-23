#include <iostream>
#include <fstream>
#include <string>

int main() {
    std::ifstream entrada("br-sem-acentos.txt");
    std::ofstream saida("palavras_6_letras.txt");

    if (!entrada.is_open()) {
        std::cout << "Erro ao abrir o arquivo de entrada.\n";
        return 1;
    }

    if (!saida.is_open()) {
        std::cout << "Erro ao criar o arquivo de saída.\n";
        return 1;
    }

    std::string palavra;
    int contador = 0;

    while (std::getline(entrada, palavra)) {
        // remove possível '\r' do final (Windows)
        if (!palavra.empty() && palavra.back() == '\r')
            palavra.pop_back();

        if (palavra.length() == 6) {
            saida << palavra << "\n";
            contador++;
        }
    }

    entrada.close();
    saida.close();

    std::cout << "Processo finalizado!\n";
    std::cout << "Total de palavras com 6 letras: " << contador << "\n";
    std::cout << "Arquivo gerado: palavras_6_letras.txt\n";

    return 0;
}
