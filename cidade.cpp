#include "cidade.hpp"

#include "entrada.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace {
bool coordenadaValida(int x, int y) {
    return x >= 0 && x < TAM_CIDADE &&
           y >= 0 && y < TAM_CIDADE;
}

bool lerPonto(int& x, int& y) {
    if (!lerInteiro("Ponto X (0 a 4): ", x)) {
        return false;
    }
    if (!lerInteiro("Ponto Y (0 a 4): ", y)) {
        return false;
    }
    return true;
}

struct ProblemaLocalizado {
    int x = 0;
    int y = 0;
    Problema problema;
};
} // namespace

void cadastrarProblema(Cidade& cidade) {
    int x = 0;
    int y = 0;

    if (!lerPonto(x, y)) {
        return;
    }

    if (!coordenadaValida(x, y)) {
        cout << "Ponto invalido!\n";
        return;
    }

    if (adicionarProblema(cidade.pontos[x][y])) {
        ++cidade.totalProblemas;
        cout << "\nProblema cadastrado com sucesso!\n";
    }
}

void buscarUrgencia(const Cidade& cidade) {
    string busca;
    Urgencia alvo;

    cout << "Qual a urgencia do seu problema?\n"
         << "(Normal, Media, Maxima ou 1, 2, 3): ";
    if (!lerLinha("", busca)) {
        return;
    }

    if (!parseUrgenciaTexto(busca, alvo)) {
        cout << "\nUrgencia invalida! Use Normal, Media ou Maxima.\n";
        return;
    }

    bool encontrado = false;

    for (int x = 0; x < TAM_CIDADE; ++x) {
        for (int y = 0; y < TAM_CIDADE; ++y) {
            for (const Problema& p : cidade.pontos[x][y]) {
                if (p.urgencia == alvo) {
                    cout << "\nLocal: [" << x << "," << y << "]\n"
                         << "Tipo: " << p.tipo << "\n"
                         << "Horario: " << p.horario << "\n";
                    encontrado = true;
                }
            }
        }
    }

    if (!encontrado) {
        cout << "\nNenhum problema encontrado com essa urgencia.\n";
    }
}

void consultarPonto(const Cidade& cidade) {
    int x = 0;
    int y = 0;

    if (!lerPonto(x, y)) {
        return;
    }

    if (!coordenadaValida(x, y)) {
        cout << "Ponto invalido!\n";
        return;
    }

    cout << "\n--- Problemas no ponto (" << x << "," << y << ") ---\n";
    listarProblemas(cidade.pontos[x][y]);
}

void imprimirCidade(const Cidade& cidade) {
    cout << "Mapa de problemas:\n\n";

    for (int x = 0; x < TAM_CIDADE; ++x) {
        for (int y = 0; y < TAM_CIDADE; ++y) {
            cout << cidade.pontos[x][y].size() << " ";
        }
        cout << "\n";
    }

    cout << "\nTemos no total " << cidade.totalProblemas << " problemas na cidade.\n";
}

void solucionarProblema(Cidade& cidade) {
    int x = 0;
    int y = 0;

    if (!lerPonto(x, y)) {
        return;
    }

    if (!coordenadaValida(x, y)) {
        cout << "Ponto invalido!\n";
        return;
    }

    ListaProblemas& lista = cidade.pontos[x][y];
    if (lista.empty()) {
        cout << "Nao temos problemas nesse ponto!\n";
        return;
    }

    cout << "\n--- Problemas no ponto (" << x << "," << y << ") ---\n";
    listarProblemas(lista);

    int escolha = 0;
    if (!lerInteiro("\nDigite o numero do problema que deseja solucionar: ", escolha)) {
        return;
    }

    if (escolha <= 0) {
        cout << "\nOpcao invalida!\n";
        return;
    }

    if (removerProblema(lista, static_cast<size_t>(escolha - 1))) {
        --cidade.totalProblemas;
        cout << "\nProblema solucionado e removido com sucesso!\n";
    } else {
        cout << "\nOpcao invalida!\n";
    }
}

void ordenarPorUrgencia(const Cidade& cidade) {
    if (cidade.totalProblemas == 0) {
        cout << "Nao existem problemas cadastrados.\n";
        return;
    }

    vector<ProblemaLocalizado> lista;
    lista.reserve(static_cast<size_t>(cidade.totalProblemas));

    for (int x = 0; x < TAM_CIDADE; ++x) {
        for (int y = 0; y < TAM_CIDADE; ++y) {
            for (const Problema& p : cidade.pontos[x][y]) {
                lista.push_back({x, y, p});
            }
        }
    }

    int ordem = 0;
    cout << "Voce deseja ordenar por:\n"
         << "[1] - Mais urgente\n"
         << "[2] - Menos urgente\n";
    if (!lerInteiro("Escolha: ", ordem)) {
        return;
    }

    if (ordem != 1 && ordem != 2) {
        cout << "Opcao invalida!\n";
        return;
    }

    stable_sort(lista.begin(), lista.end(),
                [ordem](const ProblemaLocalizado& a, const ProblemaLocalizado& b) {
                    const int ua = static_cast<int>(a.problema.urgencia);
                    const int ub = static_cast<int>(b.problema.urgencia);
                    return (ordem == 1) ? (ua > ub) : (ua < ub);
                });

    cout << "\nTodos os problemas ordenados:\n\n";

    for (size_t i = 0; i < lista.size(); ++i) {
        cout << "[" << (i + 1) << "] - Local (" << lista[i].x << "," << lista[i].y << ")"
             << " | " << lista[i].problema.tipo
             << " | Horario: " << lista[i].problema.horario
             << " | Urgencia: " << urgenciaParaTexto(lista[i].problema.urgencia) << "\n";
    }
}
