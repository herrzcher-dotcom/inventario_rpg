# Descrição do sistema

## Nome e ideia

Inventário de RPG. É a mochila de um personagem de RPG, que tem um limite de
peso. Serve pra quem joga e quer controlar o que o personagem coleta, usa e
descarta sem passar do peso que ele aguenta.

## O que o sistema guarda

- Personagem, com nome e força (de 1 a 10). A carga máxima é `força × 10` kg.
  Ele tem um inventário e um histórico das últimas ações.
- Item, com nome, categoria, peso de uma unidade (em kg) e quantidade. Itens
  iguais se acumulam, então três poções ocupam uma entrada só, com
  quantidade 3.
- Categorias, que são `arma`, `armadura`, `consumivel` e `diverso`. Não dá
  pra criar outras.
- Histórico, com as 10 últimas ações (coletou, usou, descartou), da mais
  recente pra mais antiga.

## O que dá para fazer

O menu tem opções numeradas de 0 a 8.

1. Coletar item. Pede o nome. Se o item já tá no inventário, pede só a
   quantidade e soma. Se é novo, pede também a categoria e o peso de uma
   unidade.
2. Usar item. Pede o nome. Só dá pra usar item da categoria `consumivel`, e
   cada uso gasta uma unidade. Se ainda sobra alguma, aparece quantas restam
   (`Restam 2.`). Quando chega a zero, o item sai do inventário e o sistema
   avisa (`Pocao saiu do inventario.`).
3. Descartar item. Pede o nome e a quantidade. Se você descartar tudo o que
   tem, o item sai do inventário e aparece o mesmo aviso do usar.
4. Ver inventário. Mostra os itens em ordem alfabética, com categoria,
   quantidade, peso de uma unidade e peso total. No fim mostra o peso
   carregado e a carga máxima.
5. Itens do mais leve ao mais pesado. A mesma lista, ordenada pelo peso total
   de cada entrada (peso × quantidade). Se empatar, vai em ordem alfabética.
6. Peso por categoria. Mostra o peso total de cada categoria que tem itens.
7. Histórico. Mostra as últimas ações, da mais recente pra mais antiga.
8. Alterar personagem. Pede nome e força novos.
0. Salvar e sair.

## Regras

- O nome do item não pode ser vazio nem ter `;`. Maiúscula e minúscula fazem
  diferença, então `Pocao` e `pocao` são itens diferentes. Espaços no começo
  e no fim são ignorados, tanto no que você digita quanto no que vem do
  arquivo.
- O peso de uma unidade vai de 0,01 a 1000 kg. Dá pra digitar com ponto ou
  vírgula (`1.5` ou `1,5`).
- A quantidade coletada ou descartada vai de 1 a 999.
- O peso total carregado nunca passa da carga máxima. Se uma coleta fosse
  passar do limite, ela é recusada inteira, sem entrar só uma parte.
- Não dá pra diminuir a força se o peso atual passar da nova carga máxima.
- O nome do personagem segue as mesmas regras do nome de item.
- O histórico guarda no máximo 10 ações, e a mais antiga sai quando entra uma
  nova. Ele não é salvo no arquivo.

## Quando algo dá errado

- Item que não existe (no usar ou no descartar) mostra
  `Erro: item nao encontrado: <nome>.` e volta pro menu.
- Usar item que não é consumível mostra que só consumível pode ser usado.
- Descartar mais do que tem mostra quantas unidades existem e não descarta
  nada.
- Passar do peso mostra quanto o personagem carrega, quanto a coleta ia pesar
  e o limite. Nada é coletado.
- Categoria inválida mostra as categorias aceitas.
- Inventário vazio (opções 4, 5 e 6) mostra `Inventario vazio.`
- Histórico vazio mostra `Nenhuma acao registrada.`
- Texto onde era pra ser número (peso, quantidade, força) mostra que o número
  não é válido e volta pro menu. O programa nunca fecha por causa disso.
- Opção que não existe mostra `Opcao invalida.`, e isso vale também pra
  texto, tipo `abc`.
- Se a entrada acabar (Ctrl+D ou fim do arquivo de exemplo), o programa salva
  e sai, igual à opção 0.

## Arquivo de dados

- Quando você sai, os dados são salvos em `inventario.txt`, ou no arquivo que
  você passar na linha de comando (`./sistema outro.txt`).
- Quando o programa abre, ele carrega os dados se o arquivo existir. Se não
  existir, aparece `Arquivo inventario.txt nao encontrado. Comecando com o
  inventario vazio.` e ele começa com o personagem padrão `Aventureiro`,
  força 5, e o inventário vazio.
- Cada linha é um registro, com os campos separados por `;`. A primeira linha
  é o personagem e as outras são os itens, em ordem alfabética. O peso vai
  com ponto no arquivo, mesmo que você tenha digitado com vírgula. Um arquivo
  com dois itens fica assim.

```text
PERSONAGEM;Aventureiro;5
ITEM;Espada curta;arma;2.5;1
ITEM;Pocao de cura;consumivel;0.3;3
```

- Se o arquivo existir mas tiver problema (linha em formato errado, número
  inválido, item repetido, categoria inválida ou peso acima da carga), o
  sistema avisa, guarda uma cópia em `<arquivo>.bak` e começa vazio, sem
  fechar. Nos três primeiros casos o aviso diz em que linha tá o problema.
- Se não der pra salvar ao sair, o sistema avisa e o arquivo anterior
  continua como estava.

## Classes que eu imagino

- `Item` é um item com nome, categoria, peso e quantidade. Sabe o próprio
  peso total e se compara com outro item, pelo peso pra ordenar e pelo nome
  pra achar repetido. Não valida nada sozinho.
- `Inventario` guarda os itens e aplica as regras de peso, categoria e
  quantidade.
- `Personagem` tem nome, força, o inventário e o histórico de ações. Ele
  mesmo confere se a força tá entre 1 e 10.
- `Repositorio` salva e carrega o personagem e os itens no arquivo de texto.
- `Menu` é a interface. Lê do teclado, chama as outras classes e mostra os
  resultados e os erros. É o único lugar com `cin`, `cout` e `try/catch`.

## Exemplo de uso

```text
=== Inventario de Aventureiro (0.00 / 50.00 kg) ===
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
Erro: peso excedido: carregando 0.60 kg, a coleta soma 80.00 kg e o limite e 50.00 kg.

Opcao: abc
Opcao invalida.
```
