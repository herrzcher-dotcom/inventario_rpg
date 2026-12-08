# Inventário de RPG

Atividade das Unidades 2 e 3 de Linguagem de Programação I. Leia
`ENUNCIADO.md` antes de começar.

Controla a mochila de um personagem de RPG: coletar, usar e descartar itens,
com itens que se acumulam e limite de peso pela força do personagem. Os
dados ficam salvos num arquivo de texto entre uma execução e outra. A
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
├── exemplos/           cenários de teste, saídas esperadas e o script que roda tudo
├── include/            um .hpp por classe
│   ├── Item.hpp
│   ├── Inventario.hpp
│   ├── Personagem.hpp
│   ├── Repositorio.hpp   salvar e carregar em arquivo
│   └── Menu.hpp          a interface (único lugar com cin, cout e try/catch)
└── src/                um .cpp por classe, mais o main.cpp
```

## Compilar e executar

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
./sistema
```

Os dados ficam em `inventario.txt`, na pasta de onde o programa foi
executado. Para usar outro arquivo: `./sistema outro.txt`. O arquivo de
dados não entra no repositório (está no `.gitignore`).

## Testes

Cada arquivo de `exemplos/` é uma sequência de entradas do menu:

| Arquivo | O que testa |
| --- | --- |
| `cenario1.txt` | uso normal: coletar, acumular, usar, descartar, as listas, histórico, alterar personagem |
| `carregar.txt` | roda depois do `cenario1` e mostra que os itens voltaram do arquivo |
| `entradas_invalidas.txt` | texto onde se espera número, opção inexistente, categoria inválida, peso excedido, nome vazio ou com `;`, item inexistente, força fora do intervalo |
| `sem_arquivo.txt` | começa sem arquivo de dados: listas vazias e item inexistente |
| `corrompido.txt` + `dados_corrompidos.txt` | arquivo de dados com uma linha errada: avisa, guarda `.bak` e começa vazio |
| `nome_com_espaco.txt` + `dados_com_espaco.txt` | arquivo com nomes cercados de espaços: carrega aparado, dá para descartar pelo nome e salva sem os espaços |
| `fim_sem_sair.txt` | a entrada acaba no meio de uma coleta, sem a opção 0: salva e sai |
| `falha_ao_salvar.txt` | simula disco cheio (só no script, com `ulimit -f 0`): o sistema avisa que não salvou e o arquivo antigo fica intacto |

Para rodar um cenário à mão (o `rm` garante que ele começa sem arquivo):

```bash
rm -f inventario.txt
./sistema < exemplos/cenario1.txt
```

Para rodar todos e comparar com as saídas esperadas (`exemplos/esperado/`):

```bash
bash exemplos/rodar_testes.sh
```

O script compila, roda cada cenário com arquivos de dados próprios em
`exemplos/saida/` (fora do repositório) e mostra `OK` ou `FALHOU` para cada
um.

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

## Evolução

### Arquivo
- O que pedi à IA:
- O que encontrei ao ler o código (ela fez o que eu pedi? algo veio
  diferente?):

### Exceções
- O que pedi à IA:
- O que encontrei ao ler o código (onde lança, onde trata, o que o usuário vê):

### Revisão
- O que a IA apontou, e os dois problemas que corrigi:
- Um problema que a IA apontou e eu não corrigi, e por quê (ou, se ela só
  acertou, uma coisa que ela errou):
