#ifndef CIDADE_HPP
#define CIDADE_HPP

#include "problema.hpp"

#include <array>

using namespace std;

constexpr int TAM_CIDADE = 5;

struct Cidade {
    array<array<ListaProblemas, TAM_CIDADE>, TAM_CIDADE> pontos{};
    int totalProblemas = 0;
};

void cadastrarProblema(Cidade& cidade);
void buscarUrgencia(const Cidade& cidade);
void consultarPonto(const Cidade& cidade);
void imprimirCidade(const Cidade& cidade);
void solucionarProblema(Cidade& cidade);
void ordenarPorUrgencia(const Cidade& cidade);

#endif
