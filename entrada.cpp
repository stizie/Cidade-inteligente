#include "entrada.hpp"

#include <cctype>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

namespace {
string aparar(const string& s) {
    size_t inicio = 0;
    while (inicio < s.size() && isspace(static_cast<unsigned char>(s[inicio]))) {
        ++inicio;
    }

    size_t fim = s.size();
    while (fim > inicio && isspace(static_cast<unsigned char>(s[fim - 1]))) {
        --fim;
    }

    return s.substr(inicio, fim - inicio);
}
} // namespace

bool lerInteiro(const string& prompt, int& valor) {
    string linha;

    while (true) {
        cout << prompt;
        if (!getline(cin, linha)) {
            return false;
        }

        linha = aparar(linha);
        if (linha.empty()) {
            cout << "Entrada invalida! Digite um numero inteiro.\n";
            continue;
        }

        try {
            size_t pos = 0;
            long long parsed = stoll(linha, &pos);
            if (pos != linha.size() ||
                parsed < numeric_limits<int>::min() ||
                parsed > numeric_limits<int>::max()) {
                cout << "Entrada invalida! Digite um numero inteiro.\n";
                continue;
            }
            valor = static_cast<int>(parsed);
            return true;
        } catch (...) {
            cout << "Entrada invalida! Digite um numero inteiro.\n";
        }
    }
}

bool lerLinha(const string& prompt, string& texto, bool permitirVazio) {
    string linha;

    while (true) {
        cout << prompt;
        if (!getline(cin, linha)) {
            return false;
        }

        linha = aparar(linha);
        if (!permitirVazio && linha.empty()) {
            cout << "Entrada invalida! O campo nao pode ficar vazio.\n";
            continue;
        }

        texto = linha;
        return true;
    }
}

void pausar() {
    string dummy;
    cout << "\nPressione ENTER para continuar...";
    getline(cin, dummy);
}
