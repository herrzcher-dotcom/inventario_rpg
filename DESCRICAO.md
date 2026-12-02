# Descrição do sistema

## Nome e ideia

**Inventário de RPG.** Um personagem de RPG carrega uma mochila com limite de
peso. O sistema serve para quem joga e quer controlar o que o personagem
coleta, usa e descarta, sem passar do peso que ele aguenta.

## O que o sistema guarda

- **Personagem**: nome e força (de 1 a 10). A carga máxima é `força × 10` kg.
  O personagem tem um inventário e um histórico das últimas ações.
- **Item**: nome, categoria, peso de uma unidade (em kg) e quantidade.
  Itens iguais se acumulam: três poções ocupam uma entrada só, com
  quantidade 3.
- **Categorias**: `arma`, `armadura`, `consumivel` e `diverso`. Não dá para
  criar outras.
- **Histórico**: as 10 últimas ações (coletou, usou, descartou), da mais
  recente para a mais antiga.

## O que dá para fazer

Menu com opções numeradas:

1. **Coletar item**: pede o nome. Se o item já está no inventário, pede só a
   quantidade e soma. Se é novo, pede também a categoria e o peso de uma
   unidade.
2. **Usar item**: pede o nome. Só itens da categoria `consumivel` podem ser
   usados; cada uso gasta uma unidade. Quando a quantidade chega a zero, o
   item sai do inventário e o sistema avisa (`Pocao saiu do inventario.`).
3. **Descartar item**: pede o nome e a quantidade. Se a quantidade for igual
   à que existe, o item sai do inventário.
4. **Ver inventário**: mostra os itens em ordem alfabética, com categoria,
   quantidade, peso de uma unidade e peso total, e no fim o peso carregado e
   a carga máxima.
5. **Itens do mais leve ao mais pesado**: a mesma lista, ordenada pelo peso
   total de cada entrada (peso × quantidade). Empatando, ordem alfabética.
6. **Peso por categoria**: o peso total de cada categoria que tem itens.
7. **Histórico**: as últimas ações, da mais recente para a mais antiga.
8. **Alterar personagem**: pede novo nome e nova força.
0. **Salvar e sair**.

## Regras

- O nome do item não pode ser vazio nem conter `;`. Maiúsculas e minúsculas
  contam: `Pocao` e `pocao` são itens diferentes. Espaços no começo e no fim
  são ignorados.
- O peso de uma unidade vai de 0,01 a 1000 kg. Pode ser digitado com ponto
  ou vírgula (`1.5` ou `1,5`).
- A quantidade coletada ou descartada vai de 1 a 999.
- O peso total carregado nunca passa da carga máxima. Uma coleta que passaria
  do limite é recusada inteira (não entra só uma parte).
- Não dá para diminuir a força se o peso atual passar da nova carga máxima.
- O nome do personagem segue as mesmas regras do nome de item.
- O histórico guarda no máximo 10 ações; a mais antiga sai quando entra uma
  nova. O histórico não é salvo em arquivo.

## Quando algo dá errado

- **Item não existe** (usar ou descartar): mostra
  `Erro: item nao encontrado: <nome>.` e volta ao menu.
- **Usar item que não é consumível**: mostra que só consumíveis podem ser
  usados.
- **Descartar mais do que tem**: mostra quantas unidades existem e não
  descarta nada.
- **Passou do peso**: mostra quanto o personagem carrega, quanto a coleta
  pesaria e o limite. Nada é coletado.
- **Categoria inválida**: mostra as categorias aceitas.
- **Inventário vazio** (opções 4, 5 e 6): mostra `Inventario vazio.`
- **Histórico vazio**: mostra `Nenhuma acao registrada.`
- **Texto onde se esperava número** (opção do menu, peso, quantidade,
  força): mostra que o número é inválido e volta ao menu. O programa nunca
  fecha por causa disso.
- **Opção que não existe**: mostra `Opcao invalida.`
- **Fim da entrada** (Ctrl+D ou fim do arquivo de exemplo): salva e sai,
  como na opção 0.

## Arquivo de dados

- Ao sair, os dados são salvos em `inventario.txt` (ou no arquivo passado na
  linha de comando: `./sistema outro.txt`).
- Ao iniciar, se o arquivo existir, os dados são carregados. Se não existir,
  o sistema começa com o personagem padrão `Aventureiro`, força 5, e o
  inventário vazio.
- Formato: um registro por linha, campos separados por `;`. A primeira linha
  é o personagem e as outras são os itens:

```text
PERSONAGEM;Aventureiro;5
ITEM;Espada curta;arma;2.5;1
ITEM;Pocao de cura;consumivel;0.3;3
```

- Se o arquivo existir mas estiver com problema (linha em formato errado,
  número inválido, categoria inválida, item repetido, peso acima da carga),
  o sistema avisa qual linha deu problema, guarda uma cópia do arquivo em
  `<arquivo>.bak` e começa vazio, sem fechar.
- Se não for possível salvar ao sair, o sistema avisa.

## Classes que eu imagino

- `Item`: um item com nome, categoria, peso e quantidade. Sabe o próprio peso
  total e se compara com outro item (para ordenar).
- `Inventario`: guarda os itens, aplica as regras de peso, de categoria e de
  quantidade.
- `Personagem`: nome, força, o inventário e o histórico de ações.
- `Repositorio`: salva e carrega o personagem e os itens no arquivo de texto.
- `Menu`: a interface. Lê do teclado, chama as outras classes e mostra os
  resultados e os erros.

## Exemplo de uso

```text
=== Inventario de Aventureiro (0.0 / 50.0 kg) ===
1) Coletar item ... 0) Salvar e sair
Opcao: 1
Nome do item: Pocao de cura
Categoria (arma, armadura, consumivel, diverso): consumivel
Peso de uma unidade (kg): 0,3
Quantidade: 3
Coletado: 3x Pocao de cura.

Opcao: 2
Nome do item: Pocao de cura
Usou 1x Pocao de cura. Restam 2.

Opcao: 1
Nome do item: Bigorna
Categoria (arma, armadura, consumivel, diverso): diverso
Peso de uma unidade (kg): 80
Quantidade: 1
Erro: peso excedido: carregando 0.6 kg, a coleta soma 80.0 kg e o limite e 50.0 kg.

Opcao: abc
Erro: digite um numero valido.
```
