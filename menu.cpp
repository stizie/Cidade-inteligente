#include "menu.hpp"

#include "cidade.hpp"
#include "entrada.hpp"

#include <iostream>

void executarMenu() {
    Cidade cidade;
    int opcao = 0;

    do {
        std::cout << "\n"
                  << "====================================\n"
                  << "          SISTEMA DE BIRIGUI\n"
                  << "====================================\n"
                  << "[1] - Registrar um problema\n"
                  << "[2] - Ver os problemas da cidade\n"
                  << "[3] - Identificacao dos problemas\n"
                  << "[4] - Buscar por urgencia\n"
                  << "[5] - Solucionar problemas\n"
                  << "[6] - Ordenar por urgencia\n"
                  << "[7] - Sair\n";

        if (!lerInteiro("Digite sua escolha: ", opcao)) {
            std::cout << "\nEntrada encerrada. Saindo...\n";
            break;
        }

        std::cout << "\n";

        switch (opcao) {
            case 1:
                cadastrarProblema(cidade);
                break;

            case 2:
                imprimirCidade(cidade);
                break;

            case 3:
                consultarPonto(cidade);
                break;

            case 4:
                buscarUrgencia(cidade);
                break;

            case 5:
                solucionarProblema(cidade);
                break;

            case 6:
                ordenarPorUrgencia(cidade);
                break;

            case 7:
                std::cout << "Sistema fechado. Volte sempre!\n";
                break;

            default:
                std::cout << "Opcao invalida!\n";
                break;
        }

        if (opcao != 7) {
            pausar();
        }
    } while (opcao != 7);
}
