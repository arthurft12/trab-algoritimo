#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ifstream inputFile("br-sem-acentos.txt");
    ofstream outputFile("palavras_6_letras.txt");

    if (!inputFile) {
        cerr << "Erro ao abrir o arquivo de entrada." << endl;
        return 1;
    }

    string palavra;
    while (inputFile >> palavra) {
        if (palavra.length() == 6) {
            outputFile << palavra << endl;  // Escreve as palavras de 6 letras no arquivo
        }
    }

    inputFile.close();
    outputFile.close();
    cout << "Palavras de 6 letras extraídas com sucesso!" << endl;

    return 0;
}
