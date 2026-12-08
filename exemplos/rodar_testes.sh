#!/bin/bash
# Roda todos os cenarios de exemplos/ e compara a saida com exemplos/esperado/.
# Uso (na pasta do projeto):  bash exemplos/rodar_testes.sh
# As saidas e os arquivos de dados dos testes ficam em exemplos/saida/
# (fora do repositorio, pelo .gitignore).

cd "$(dirname "$0")/.." || exit 1

g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema || exit 1

S=exemplos/saida
mkdir -p "$S"
rm -f "$S"/*

# cenario1: uso normal, comecando sem arquivo. Salva em teste.txt.
./sistema "$S/teste.txt" < exemplos/cenario1.txt > "$S/cenario1.txt"
# carregar: abre o teste.txt salvo pelo cenario1 e mostra os itens.
./sistema "$S/teste.txt" < exemplos/carregar.txt > "$S/carregar.txt"
cp "$S/teste.txt" "$S/arquivo_salvo.txt"

# entradas invalidas, comecando sem arquivo.
rm -f "$S/teste.txt"
./sistema "$S/teste.txt" < exemplos/entradas_invalidas.txt > "$S/entradas_invalidas.txt"

# sem arquivo de dados: tudo vazio.
./sistema "$S/nao_existe.txt" < exemplos/sem_arquivo.txt > "$S/sem_arquivo.txt"

# arquivo corrompido (linha 3 com peso "muito"). Usa uma copia, porque o
# sistema sobrescreve o arquivo ao sair.
cp exemplos/dados_corrompidos.txt "$S/corrompido.txt"
./sistema "$S/corrompido.txt" < exemplos/corrompido.txt > "$S/corrompido_saida.txt"

# nomes com espaco no comeco e no fim dentro do arquivo: tem que carregar
# aparado ("Machado", nao " Machado"), dar para descartar pelo nome digitado
# no menu e salvar de volta sem os espacos. Usa uma copia do arquivo.
cp exemplos/dados_com_espaco.txt "$S/espaco.txt"
./sistema "$S/espaco.txt" < exemplos/nome_com_espaco.txt > "$S/nome_com_espaco.txt"
echo "--- arquivo salvo:" >> "$S/nome_com_espaco.txt"
cat "$S/espaco.txt" >> "$S/nome_com_espaco.txt"

# a entrada acaba no meio de uma coleta, sem a opcao 0: salva e sai.
rm -f "$S/teste.txt"
./sistema "$S/teste.txt" < exemplos/fim_sem_sair.txt > "$S/fim_sem_sair.txt"

# falha ao salvar: simula disco cheio com "ulimit -f 0" (nenhum arquivo
# pode crescer). O sistema tem que avisar e o arquivo antigo tem que
# continuar igual. Usa uma copia do arquivo salvo pelo cenario1. A saida
# passa por um "cat" de fora do limite, senao ela tambem nao seria gravada.
cp "$S/arquivo_salvo.txt" "$S/falha.txt"
bash -c 'trap "" XFSZ; ulimit -f 0; ./sistema "$1/falha.txt" < exemplos/falha_ao_salvar.txt' _ "$S" \
    | cat > "$S/falha_ao_salvar.txt"
if cmp -s "$S/falha.txt" "$S/arquivo_salvo.txt" && [ ! -e "$S/falha.txt.tmp" ]; then
    echo "arquivo antigo intacto e sem .tmp sobrando" >> "$S/falha_ao_salvar.txt"
else
    echo "ARQUIVO ANTIGO ALTERADO OU .tmp SOBRANDO" >> "$S/falha_ao_salvar.txt"
fi

shopt -s nullglob
esperados=(exemplos/esperado/*.txt)
if [ ${#esperados[@]} -eq 0 ]; then
    echo "Nenhuma saida esperada em exemplos/esperado/."
    exit 1
fi

falhas=0
for esperado in "${esperados[@]}"; do
    nome=$(basename "$esperado")
    if diff -u "$esperado" "$S/$nome" > /dev/null; then
        echo "OK      $nome"
    else
        echo "FALHOU  $nome   (veja: diff $esperado $S/$nome)"
        falhas=$((falhas + 1))
    fi
done

if [ "$falhas" -eq 0 ]; then
    echo "Todos os cenarios passaram."
else
    echo "$falhas cenario(s) com diferenca."
    exit 1
fi
