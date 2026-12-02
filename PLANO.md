# Plano de implementação

Baseado em `DESCRICAO.md` e `AGENTS.md`. Cada etapa termina com algo que
compila e que dá para testar com um arquivo de `exemplos/`.

## Classes e containers

| Classe | Guarda | Container da STL | Por quê |
| --- | --- | --- | --- |
| `Item` | nome, categoria, peso de uma unidade, quantidade | nenhum | É o objeto guardado nos containers. Define `operator<` (peso total, depois nome) para o `sort` e `operator==` (nome) para o `find`. |
| `Inventario` | os itens, a carga máxima e as categorias aceitas | `map<string, Item>` e `set<string>` | O `map` acha um item pelo nome sem percorrer tudo, impede nome repetido e já entrega os itens em ordem alfabética. O `set` guarda as categorias válidas e responde rápido se uma categoria existe. |
| `Personagem` | nome, força, o inventário e o histórico | `list<string>` | O histórico só precisa inserir no começo (`push_front`) e tirar do fim (`pop_back`) quando passa de 10. A `list` faz as duas coisas em tempo constante. |
| `Menu` | uma referência ao personagem | `vector<Item>` (para mostrar listas) | Toda leitura do teclado e escrita na tela fica aqui. |

Algoritmos: `sort` em `Inventario::listarPorPeso` (usa `Item::operator<`).
O `operator==` do `Item` fica pronto para um `find`.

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

## Como o erro chega até a tela

```text
Inventario::usar("Espada")  --throw invalid_argument("so itens consumiveis...")-->
Personagem::usar            (não pega, deixa subir)
Menu::opcaoUsar             catch (const exception& e) -> "Erro: " + e.what()
```
