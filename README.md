# Inventário de RPG

Atividade da Unidade 2 de Linguagem de Programação I. Leia
`ENUNCIADO.md` antes de começar.

Controla a mochila de um personagem de RPG: coletar, usar e descartar itens,
com itens que se acumulam e limite de peso pela força do personagem. A
descrição completa está em `DESCRICAO.md`.

## Arquivos

```text
.
├── AGENTS.md           regras que a IA lê antes de cada pedido
├── DESCRICAO.md        a descrição do sistema
├── ENUNCIADO.md        a atividade da Unidade 2
├── PLANO.md            o plano feito com a IA
├── README.md           este arquivo
├── compile_flags.txt   flags para o editor (clangd) achar a pasta include/
├── exemplos/           arquivos de entrada para testar
├── include/            um .hpp por classe
│   ├── Item.hpp
│   ├── Inventario.hpp
│   ├── Personagem.hpp
│   └── Menu.hpp          a interface (único lugar com cin, cout e try/catch)
└── src/                um .cpp por classe, mais o main.cpp
```

## Compilar e executar

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
./sistema
```

## Testes

Cada arquivo de `exemplos/` é uma sequência de entradas do menu:

```bash
./sistema < exemplos/cenario1.txt
```

## Onde uso a STL

Escreva esta seção sem IA. Para cada container ou algoritmo da STL que o
sistema usa: em que classe ele está, o que guarda, e por que você escolheu
ele e não outro.

| Onde | O quê | Por quê |
| --- | --- | --- |
| | | |

## Como usei a IA

Escreva com as suas palavras:

- Modelo usado:
- Um pedido que deu certo, e por que você acha que deu certo:
- Um pedido que deu errado, o que veio errado e como você mudou o pedido:
- Uma coisa que a IA sugeriu e você recusou, e por quê:
