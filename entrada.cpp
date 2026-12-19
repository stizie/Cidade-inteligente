#include "entrada.hpp"

#include <cctype>
#include <iostream>
#include <limits>
#include <string>

namespace {
std::string aparar(const std::string& s) {
    std::size_t inicio = 0;
    while (inicio < s.size() && std::isspace(static_cast<unsigned char>(s[inicio]))) {
        ++inicio;
    }

    std::size_t fim = s.size();
    while (fim > inicio && std::isspace(static_cast<unsigned char>(s[fim - 1]))) {
        --fim;
    }

    return s.substr(inicio, fim - inicio);
}
} // namespace

bool lerInteiro(const std::string& prompt, int& valor) {
    std::string linha;

    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, linha)) {
            return false;
        }

        linha = aparar(linha);
        if (linha.empty()) {
            std::cout << "Entrada invalida! Digite um numero inteiro.\n";
            continue;
        }

        try {
            std::size_t pos = 0;
            long long parsed = std::stoll(linha, &pos);
            if (pos != linha.size() ||
                parsed < std::numeric_limits<int>::min() ||
                parsed > std::numeric_limits<int>::max()) {
                std::cout << "Entrada invalida! Digite um numero inteiro.\n";
                continue;
            }
            valor = static_cast<int>(parsed);
            return true;
        } catch (...) {
            std::cout << "Entrada invalida! Digite um numero inteiro.\n";
        }
    }
}

bool lerLinha(const std::string& prompt, std::string& texto, bool permitirVazio) {
    std::string linha;

    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, linha)) {
            return false;
        }

        linha = aparar(linha);
        if (!permitirVazio && linha.empty()) {
            std::cout << "Entrada invalida! O campo nao pode ficar vazio.\n";
            continue;
        }

        texto = linha;
        return true;
    }
}

void pausar() {
    std::string dummy;
    std::cout << "\nPressione ENTER para continuar...";
    std::getline(std::cin, dummy);
}
