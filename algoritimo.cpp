#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <algorithm>

using namespace std;

// Carrega o dicionario do arquivo
vector<string> carregarDicionario(const string& nomeArquivo) {
    vector<string> dicionario;
    ifstream arquivo(nomeArquivo);

    if (!arquivo) {
        cout << "Erro ao abrir o arquivo de dicionario.\n";
        exit(1);
    }

    string palavra;
    while (arquivo >> palavra) {
        if (palavra.length() == 6) {
            dicionario.push_back(palavra);
        }
    }

    arquivo.close();
    return dicionario;
}

// Verifica se a palavra existe no dicionario
bool palavraValida(const vector<string>& dicionario, const string& palpite) {
    return find(dicionario.begin(), dicionario.end(), palpite) != dicionario.end();
}


string gerarFeedback(const string& segredo, const string& palpite) {
    string feedback = "      ";
    vector<bool> usado(6, false);

    
    for (int i = 0; i < 6; i++) {
        if (palpite[i] == segredo[i]) {
            feedback[i] = 'o';
            usado[i] = true;
        }
    }

   
    for (int i = 0; i < 6; i++) {
        if (feedback[i] == 'o') continue;

        for (int j = 0; j < 6; j++) {
            if (!usado[j] && palpite[i] == segredo[j]) {
                feedback[i] = 'x';
                usado[j] = true;
                break;
            }
        }
    }

    return feedback;
}

int main() {
    srand(time(nullptr));

    cout << "=====================================\n";
    cout << "   BEM-VINDO AO JOGO TERMO EM C++\n";
    cout << "=====================================\n\n";

    vector<string> dicionario = carregarDicionario("br-sem-acentos.txt");

    string segredo = dicionario[rand() % dicionario.size()];

    const int MAX_TENTATIVAS = 10;
    int tentativas = 0;
    bool venceu = false;

    while (tentativas < MAX_TENTATIVAS) {
        string palpite;
        cout << "Tentativa " << tentativas + 1 << "/" << MAX_TENTATIVAS << ": ";
        cin >> palpite;

        
        if (palpite.length() != 6) {
            cout << "Erro: a palavra deve ter exatamente 6 letras.\n\n";
            continue;
        }

        
        if (!palavraValida(dicionario, palpite)) {
            cout << "Erro: palavra inexistente no dicionario.\n\n";
            continue;
        }

        tentativas++;

        string feedback = gerarFeedback(segredo, palpite);

        cout << palpite << endl;
        cout << feedback << "\n\n";

        if (palpite == segredo) {
            venceu = true;
            break;
        }
    }

    if (venceu) {
        cout << "PARABENS! Voce acertou a senha!\n";
    } else {
        cout << "Suas tentativas acabaram.\n";
        cout << "A palavra secreta era: " << segredo << endl;
    }

    return 0;
}