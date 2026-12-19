#ifndef ENTRADA_HPP
#define ENTRADA_HPP

#include <string>

bool lerInteiro(const std::string& prompt, int& valor);
bool lerLinha(const std::string& prompt, std::string& texto, bool permitirVazio = false);
void pausar();

#endif
