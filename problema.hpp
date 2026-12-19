#ifndef PROBLEMA_HPP
#define PROBLEMA_HPP

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

enum class Urgencia {
    Normal = 1,
    Media = 2,
    Maxima = 3
};

struct Problema {
    string tipo;
    Urgencia urgencia = Urgencia::Normal;
    string horario;
};

using ListaProblemas = vector<Problema>;

string urgenciaParaTexto(Urgencia urgencia);
bool parseUrgenciaTexto(const string& texto, Urgencia& saida);

bool adicionarProblema(ListaProblemas& problemas);
bool removerProblema(ListaProblemas& problemas, size_t indice);
void listarProblemas(const ListaProblemas& problemas);

#endif
