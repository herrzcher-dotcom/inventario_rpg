# Plano de implementação

Baseado em `DESCRICAO.md` e `AGENTS.md`. Cada etapa termina com algo que
compila e que dá para testar com um arquivo de `exemplos/`.

## Classes e containers

| Classe | Guarda | Container da STL | Por quê |
| --- | --- | --- | --- |
| `Item` | nome, categoria, peso de uma unidade, quantidade | nenhum | É o objeto guardado nos containers. Define `operator<` (peso total, depois nome) para o `sort` e `operator==` (nome) para o `find`. |
| `Inventario` | os itens, a carga máxima e as categorias aceitas | `map<string, Item>` e `set<string>` | O `map` acha um item pelo nome sem percorrer tudo, impede nome repetido e já entrega os itens em ordem alfabética. O `set` guarda as categorias válidas e responde rápido se uma categoria existe. |
| `Personagem` | nome, força, o inventário e o histórico | `list<string>` | O histórico só precisa inserir no começo (`push_front`) e tirar do fim (`pop_back`) quando passa de 10. A `list` faz as duas coisas em tempo constante. |
| `Repositorio` | nada; só lê e escreve o arquivo | `vector<Item>` (recebido do inventário) | Separa o arquivo das regras do sistema. |
| `Menu` | uma referência ao personagem | `vector<Item>` (para mostrar listas) | Toda leitura do teclado e escrita na tela fica aqui. |

Algoritmos: `sort` em `Inventario::listarPorPeso` (usa `Item::operator<`) e
`find` em `Repositorio::carregar`, para detectar item repetido no arquivo
(usa `Item::operator==`).

## Etapas

1. **Item.** `include/Item.hpp`, `src/Item.cpp` e um `src/main.cpp` mínimo.
   Construtor, getters, `pesoTotal`, `adicionar`, `remover`, `operator<`,
   `operator==`. Teste: compilar e rodar o `main` que cria dois itens e
   imprime os pesos.
2. **Inventario.** `coletar` (item novo e item que já existe), `usar`,
   `descartar`, `contem`, `pesoAtual`, `listarPorNome`, `listarPorPeso`
   (com `sort`), `pesoPorCategoria` (devolve `map<string, double>`). Regras
   de peso, categoria e quantidade: quando uma regra não é cumprida, o
   método lança `invalid_argument` com a explicação. Teste: `main` com casos
   certos e errados.
3. **Personagem.** Nome, força, carga máxima, histórico (`list`, até 10).
   Os métodos de coletar, usar e descartar chamam o inventário e registram
   no histórico.
4. **Menu.** `include/Menu.hpp`, `src/Menu.cpp`. Leitura de linhas com
   `getline`, conversão de texto para número, as 9 opções, um `try`/`catch`
   em volta de cada opção. `main.cpp` cria o personagem padrão e chama o
   menu. Teste: `exemplos/cenario1.txt`.
5. **Repositorio (Unidade 3, passo 1).** `salvar` e `carregar`, formato
   `PERSONAGEM;...` e `ITEM;...`. O menu carrega ao iniciar (se o arquivo
   existir) e salva ao sair; o `main.cpp` aceita outro nome de arquivo na
   linha de comando. `inventario.txt` no `.gitignore`.
   Teste: rodar `cenario1.txt`, depois `carregar.txt`, e conferir que os
   itens voltaram.
6. **Exceções (Unidade 3, passo 2).** As regras do `Inventario` e do
   `Personagem` já lançam `invalid_argument` desde as etapas 2 e 3. Nesta
   etapa o `Repositorio` lança `runtime_error` quando não abre o arquivo ou
   acha uma linha com problema, e o `Menu` trata os erros de carregar e de
   salvar. Todos os `try`/`catch` ficam no `Menu`. Teste:
   `exemplos/entradas_invalidas.txt` e `exemplos/corrompido.txt`.
7. **Cenários e revisão (Unidade 3, passo 3).** Cenários em `exemplos/`:
   entradas inválidas, sem arquivo de dados, arquivo corrompido. Revisão do
   código e correção dos problemas aceitos, um commit por correção.

## Como o erro chega até a tela

```text
Inventario::usar("Espada")  --throw invalid_argument("so itens consumiveis...")-->
Personagem::usar            (não pega, deixa subir)
Menu::opcaoUsar             catch (const exception& e) -> "Erro: " + e.what()
```
