#ifndef PROBLEMA_HPP
#define PROBLEMA_HPP

#include <cstddef>
#include <string>
#include <vector>

enum class Urgencia {
    Normal = 1,
    Media = 2,
    Maxima = 3
};

struct Problema {
    std::string tipo;
    Urgencia urgencia = Urgencia::Normal;
    std::string horario;
};

using ListaProblemas = std::vector<Problema>;

std::string urgenciaParaTexto(Urgencia urgencia);
bool parseUrgenciaTexto(const std::string& texto, Urgencia& saida);

bool adicionarProblema(ListaProblemas& problemas);
bool removerProblema(ListaProblemas& problemas, std::size_t indice);
void listarProblemas(const ListaProblemas& problemas);

#endif
