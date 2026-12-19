# Cidade Inteligente — Sistema de Birigui (C++)

Aplicação de linha de comando desenvolvida em **C++17** para registro, consulta, busca, ordenação e solução de problemas urbanos em uma grade representando a cidade de Birigui (5x5).

## Funcionalidades

- **Registrar problema:** cadastra tipo/descrição, nível de urgência (`Normal`, `Media`, `Maxima`) e horário da ocorrência em um ponto `(X, Y)` de `0` a `4`.
- **Ver mapa da cidade:** exibe uma matriz 5x5 com a quantidade de problemas em cada ponto e o total geral.
- **Consultar ponto:** lista os problemas registrados em uma coordenada específica `(X, Y)`.
- **Buscar por urgência:** filtra ocorrências por nível de urgência (aceita `Normal`, `Media`/`Média`, `Maxima`/`Máxima` ou `1`, `2`, `3`, sem diferenciar maiúsculas/minúsculas).
- **Solucionar problema:** remove um problema resolvido de um ponto específico e atualiza o contador total.
- **Ordenar por urgência:** exibe todos os problemas da cidade ordenados do mais urgente ao menos urgente (ou vice-versa).

## Estrutura do Projeto

- `main.cpp` — ponto de entrada da aplicação.
- `menu.hpp` / `menu.cpp` — interface de navegação do menu principal.
- `cidade.hpp` / `cidade.cpp` — lógica da grade da cidade, buscas, mapa e ordenação.
- `problema.hpp` / `problema.cpp` — definição de `Urgencia`, `Problema` e operações sobre a lista de ocorrências de cada ponto.
- `entrada.hpp` / `entrada.cpp` — utilitários de leitura validada (`lerInteiro`, `lerLinha`, `pausar`).
- `Makefile` — automação de build com `g++` (`-std=c++17 -Wall -Wextra -Wpedantic`).

## Como compilar e executar

### Usando `make`

```bash
make
./birigui
```

Para limpar os arquivos compilados:

```bash
make clean
```

### Compilando diretamente com `g++`

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp menu.cpp cidade.cpp problema.cpp entrada.cpp -o birigui
```

- **Linux / macOS:** `./birigui`
- **Windows (PowerShell / CMD):** `.\birigui.exe`

## Melhorias Futuras Sugeridas

- Persistência dos dados em arquivo (CSV ou JSON) para não perder registros ao fechar o programa.
- Validação de horários em formato estruturado ou seleção por período (`Manhã`, `Tarde`, `Noite`).
- Identificadores únicos (IDs) para cada problema e histórico de ocorrências solucionadas.
- Suporte a tamanho dinâmico de mapa ou nomes reais de bairros.
- Testes automatizados unitários para as regras de negócio (`problema` e `cidade`).
