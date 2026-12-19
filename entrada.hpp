#ifndef ENTRADA_HPP
#define ENTRADA_HPP

#include <string>

using namespace std;

bool lerInteiro(const string& prompt, int& valor);
bool lerLinha(const string& prompt, string& texto, bool permitirVazio = false);
void pausar();

#endif
