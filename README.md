# Inventário de RPG

Atividade das Unidades 2 e 3 de Linguagem de Programação I. Leia o
`ENUNCIADO.md` antes de começar.

O programa cuida da mochila de um personagem de RPG. Dá pra coletar, usar e
descartar itens, os itens iguais se acumulam e o peso máximo depende da
força do personagem. Tudo fica salvo num arquivo de texto, então os itens
continuam lá quando você abre o programa de novo. A descrição completa tá
no `DESCRICAO.md`.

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

Os dados ficam no `inventario.txt`, na pasta de onde você rodou o programa.
Pra usar outro arquivo, rode `./sistema outro.txt`. O arquivo de
dados fica fora do repositório (tá no `.gitignore`).

## Testes

Cada arquivo de `exemplos/` é uma sequência de entradas do menu.

| Arquivo | O que testa |
| --- | --- |
| `cenario1.txt` | uso normal, com coletar, acumular, usar, descartar, as listas, o histórico e alterar o personagem |
| `carregar.txt` | roda depois do `cenario1` e mostra que os itens voltaram do arquivo |
| `entradas_invalidas.txt` | texto onde devia ser número, opção que não existe, categoria inválida, peso acima do limite, nome vazio ou com `;`, item que não existe e força fora do intervalo |
| `sem_arquivo.txt` | começa sem arquivo de dados, com as listas vazias e um item que não existe |
| `corrompido.txt` + `dados_corrompidos.txt` | arquivo de dados com uma linha errada. O programa avisa, guarda um `.bak` e começa vazio |
| `fim_sem_sair.txt` | a entrada acaba no meio de uma coleta, sem a opção 0, e o programa salva e sai |
| `falha_ao_salvar.txt` | simula disco cheio na hora de salvar. Aparece o erro e o arquivo antigo fica como tava |
| `nome_com_espaco.txt` + `dados_com_espaco.txt` | arquivo de dados com espaço antes ou depois do nome. O nome carrega sem os espaços e dá pra descartar o item digitando o nome normal |

Pra rodar um cenário na mão, apague o arquivo de dados antes com o `rm`, pra
ele começar do zero.

```bash
rm -f inventario.txt
./sistema < exemplos/cenario1.txt
```

Pra rodar todos de uma vez e comparar com as saídas esperadas, que ficam em
`exemplos/esperado/`, use o script.

```bash
bash exemplos/rodar_testes.sh
```

Ele compila, roda cada cenário com arquivos de dados próprios em
`exemplos/saida/` (fora do repositório) e mostra `OK` ou `FALHOU` em cada um.

## Onde uso a STL

| Onde | O quê | Por quê |
| --- | --- | --- |
| `Inventario` | `map<string, Item>`, os itens da mochila | Quase tudo no inventário começa com achar o item pelo nome. O `map` acha direto pela chave, e o `vector` olha um por um. De quebra ele não deixa repetir nome e já lista tudo em ordem alfabética |
| `Inventario` | `set<string>`, as 4 categorias aceitas | Eu só preciso saber se a categoria existe. O `set` guarda só a chave e não repete. O `map` pediria um valor inventado pra cada categoria, e o `vector` teria que percorrer tudo pra ver se ela tá lá |
| `Inventario::pesoPorCategoria` | `map<string, double>`, o peso somado de cada categoria | Quando aparece uma categoria nova, o `[]` cria ela com 0.0 e o `+=` soma em cima. Por isso não precisa de `if` pra começar do zero, e as categorias já saem em ordem alfabética |
| `Personagem` | `list<string>`, as últimas 10 ações | A ação nova entra no começo e a mais velha sai do fim quando passa de 10. A `list` faz as duas coisas direto. O `vector` nem tem `push_front` e teria que empurrar todo mundo uma posição |
| `Inventario::listarPorPeso` | `sort`, numa cópia dos itens em `vector` | O `sort` usa o `operator<` do `Item`, que vai do mais leve pro mais pesado pelo peso total (peso × quantidade) e, se empatar, pelo nome. Ele roda numa cópia em `vector` porque o `map` fica preso à ordem do nome |
| `Repositorio::carregar` | `find`, nos itens lidos do arquivo | O `find` usa o `operator==` do `Item`, que só compara o nome. Com ele o `carregar` acha item repetido no arquivo antes de montar o personagem, e assim mostra a linha do erro |

## Como usei a IA

- Modelo usado: Claude Code com o Claude Opus 5.5. Escolhi esse porque já
  tinha um ambiente configurado do meu jeito e o modelo não muda no meio do
  trabalho. No OpenCode eu não teria essa segurança, porque os modelos
  gratuitos de lá podem mudar ou sumir, como o PDF da U3 avisa.
- Um pedido que deu certo, e por que você acha que deu certo:
  Pedi pra corrigir o primeiro problema grave da revisão. O programa mostrava
  "Dados salvos" mesmo quando a gravação falhava, e com o disco cheio o
  arquivo ficava com 0 bytes. Acho que deu certo porque o problema já vinha
  com arquivo, linha, um teste mostrando a perda de dados e a regra da
  `DESCRICAO.md` que o código quebrava, então ela sabia o que mexer e como
  conferir. Agora o `salvar` grava primeiro num `.tmp` e só troca pelo
  arquivo antigo se der tudo certo. O teste novo passa na versão corrigida e
  falha na antiga.
- Um pedido que deu errado, o que veio errado e como você mudou o pedido:
  Na primeira vez pedi só "corrija o problema 3" (o nome com espaço no
  arquivo). Ela saiu editando direto, escolheu sozinha um dos jeitos de
  corrigir que a revisão listava, misturou com outras mudanças e no fim só
  disse "pronto". Aí mudei o pedido pra "Corrija somente o problema 3 da
  revisão. Antes de editar, diga quais arquivos e métodos vai alterar e por
  quê." Dessa vez ela mostrou o plano antes e só mexeu no `Repositorio`.
  Também avisou que copiou a função `aparar` do `Menu` de propósito, pra não
  depender da interface.
- Uma coisa que a IA sugeriu e você recusou, e por quê:
  Ela sugeriu passar pro SQLite, que é o desafio 2 da U2. Não quis porque ia
  ter que instalar a biblioteca, mudar a compilação e reescrever o
  `Repositorio`, e isso ia levar muito tempo.

## Evolução

### Arquivo
- O que pedi à IA:
  Pedi pra ela olhar os arquivos da pasta e fazer o que os enunciados da U2
  e da U3 pediam, tudo junto. Na parte de arquivo, o enunciado exigia
  uma classe só pra isso, uma linha por registro com os campos separados por
  `;`, e começar vazio se o arquivo não existir.
- O que encontrei ao ler o código (ela fez o que eu pedi? algo veio
  diferente?):
  Ler e gravar ficou tudo no `Repositorio`, no `salvar` e no `carregar`. Uma
  linha do arquivo fica tipo `ITEM;Pocao de cura;consumivel;0.3;3`, com nome,
  categoria, peso de uma unidade e quantidade. Digitei 0,3 no menu, mas o
  arquivo grava com ponto, e os itens saem em ordem alfabética porque o
  `salvar` usa o `listarPorNome`, que vem do `map`. Na hora de carregar, o `separar` quebra a linha no `;`,
  converte os números e monta o `Item`. Quando apaguei o `inventario.txt`
  apareceu `Arquivo inventario.txt nao encontrado. Comecando com o
  inventario vazio.`, sem erro e sem fechar o programa. O `carregarDados` do
  `Menu` pergunta pro `Repositorio` se o arquivo existe e, se não existe, nem
  tenta carregar. O personagem começou no padrão (Aventureiro, força 5,
  50 kg, sem itens) e, quando saí, o arquivo foi criado de novo.
  Veio a mais a opção 8, alterar personagem, com uma regra extra que não
  deixa baixar a força se a carga nova ficar menor que o peso que já tá na
  mochila.

### Exceções
- O que pedi à IA:
  Foi o mesmo pedido geral. Nessa parte o enunciado pedia `invalid_argument`
  e `runtime_error`, `try/catch` só no menu, e que o programa não caísse se
  alguém digitasse texto onde era pra ser número.
- O que encontrei ao ler o código (onde lança, onde trata, o que o usuário vê):
  O `throw` aparece em quatro classes. O `Inventario` lança
  `invalid_argument` nas regras, tipo coleta acima do limite de peso, item
  que não existe ou usar algo que não é consumível. O `Repositorio` lança
  `runtime_error` quando o arquivo não abre ou tem linha com problema. O
  `Personagem` só lança quando a força sai de 1 a 10, e o próprio `Menu`
  lança na leitura do teclado. O `Item` não valida nada, porque o
  `Inventario` confere as regras antes de criar ou mudar um item. Os `catch`
  tão todos no `Menu.cpp`.
  Quando digitei `abc` no menu apareceu `Opcao invalida.`, e no peso
  apareceu `Erro: digite um numero valido ('abc' nao serve).` Nos dois casos
  o programa volta pro menu sem fechar, mas por caminhos diferentes. No menu
  nem tem exceção, porque a opção é lida como texto e comparada com `"1"`
  até `"8"`, e qualquer outra coisa cai no `else`. No peso, o `stod("abc")`
  lança exceção, o `Menu` pega e lança de novo um `invalid_argument` com uma
  mensagem mais clara, e o `catch` do laço mostra o erro. Eu não
  sabia que o `stoi` sozinho aceita `12abc` (ele lê o 12 e ignora o resto),
  e por isso o menu confere se leu o texto inteiro.

### Revisão
- O que a IA apontou, e os dois problemas que corrigi:
  A mensagem de item que não existe saía de um jeito no usar e de outro no
  descartar. No usar vinha `Erro: item nao encontrado: Lanterna.`, da
  exceção do `Inventario`, e no descartar vinha `Item nao encontrado:
  Lanterna.`, de um `cout` escrito à mão no `Menu`. Deixei o descartar igual
  ao usar, porque é o mesmo erro. Também aparecia `Descartou 2x Corda.
  Restam 0.` quando o item acabava, o que dava a impressão de que ele ainda
  tava lá com zero unidades. Agora sai `Corda saiu do inventario.`, e o
  `Restam N.` só aparece quando sobra alguma coisa. Cada correção ficou no
  seu commit, com a `DESCRICAO.md` e as saídas esperadas mudando junto, e o
  `rodar_testes.sh` continua passando em tudo.
- Um problema que a IA apontou e eu não corrigi, e por quê (ou, se ela só
  acertou, uma coisa que ela errou):
  A tabela desalinha quando o nome do item tem acento. Deixei assim porque é
  só visual, os dados continuam certos.
