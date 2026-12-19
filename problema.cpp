#include "problema.hpp"

#include "entrada.hpp"

#include <cctype>
#include <iostream>
#include <string>

namespace {
std::string normalizarTexto(const std::string& s) {
    std::string resultado;
    resultado.reserve(s.size());

    for (std::size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);

        // Trata acentos comuns em UTF-8 (é/É -> e, á/Á -> a)
        if (c == 0xC3 && i + 1 < s.size()) {
            unsigned char next = static_cast<unsigned char>(s[i + 1]);
            if (next == 0xA9 || next == 0x89) {
                resultado.push_back('e');
                ++i;
                continue;
            }
            if (next == 0xA1 || next == 0x81) {
                resultado.push_back('a');
                ++i;
                continue;
            }
        }

        // Trata acentos comuns em Latin-1 (Windows CP1252)
        if (c == 0xE9 || c == 0xC9) {
            resultado.push_back('e');
        } else if (c == 0xE1 || c == 0xC1) {
            resultado.push_back('a');
        } else {
            resultado.push_back(static_cast<char>(std::tolower(c)));
        }
    }

    return resultado;
}
} // namespace

std::string urgenciaParaTexto(Urgencia urgencia) {
    switch (urgencia) {
        case Urgencia::Normal:
            return "Normal";
        case Urgencia::Media:
            return "Media";
        case Urgencia::Maxima:
            return "Maxima";
    }
    return "Desconhecida";
}

bool parseUrgenciaTexto(const std::string& texto, Urgencia& saida) {
    const std::string norm = normalizarTexto(texto);

    if (norm == "1" || norm == "normal") {
        saida = Urgencia::Normal;
        return true;
    }
    if (norm == "2" || norm == "media") {
        saida = Urgencia::Media;
        return true;
    }
    if (norm == "3" || norm == "maxima") {
        saida = Urgencia::Maxima;
        return true;
    }
    return false;
}

bool adicionarProblema(ListaProblemas& problemas) {
    Problema novo;

    if (!lerLinha("Qual problema deseja reportar: ", novo.tipo)) {
        return false;
    }

    int escolha = 0;
    do {
        std::cout << "\nQual a urgencia do seu problema?\n"
                  << "[1] - Normal\n"
                  << "[2] - Media\n"
                  << "[3] - Maxima\n";
        if (!lerInteiro("Escolha: ", escolha)) {
            return false;
        }
        if (escolha < 1 || escolha > 3) {
            std::cout << "Opcao invalida!\n";
        }
    } while (escolha < 1 || escolha > 3);

    novo.urgencia = static_cast<Urgencia>(escolha);

    if (!lerLinha("Qual o horario da ocorrencia? (Manha, tarde, noite): ", novo.horario)) {
        return false;
    }

    problemas.push_back(std::move(novo));
    return true;
}

bool removerProblema(ListaProblemas& problemas, std::size_t indice) {
    if (indice >= problemas.size()) {
        return false;
    }

    problemas.erase(problemas.begin() + static_cast<std::ptrdiff_t>(indice));
    return true;
}

void listarProblemas(const ListaProblemas& problemas) {
    if (problemas.empty()) {
        std::cout << "Nao temos problemas nesse ponto!\n";
        return;
    }

    for (std::size_t i = 0; i < problemas.size(); ++i) {
        std::cout << "[" << (i + 1) << "] " << problemas[i].tipo
                  << " - Urgencia: " << urgenciaParaTexto(problemas[i].urgencia)
                  << " - Horario: " << problemas[i].horario << "\n";
    }
}
