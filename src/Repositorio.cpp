#include "Repositorio.hpp"

#include <algorithm>
#include <cstdio>   // rename e remove
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

using namespace std;

Repositorio::Repositorio(const string& arquivo) : arquivo(arquivo) {
}

string Repositorio::getArquivo() const {
    return arquivo;
}

// Se o ifstream consegue abrir, o arquivo existe (e da para ler).
bool Repositorio::existe() const {
    ifstream entrada(arquivo.c_str());
    return entrada.is_open();
}

// Grava primeiro num arquivo temporario e so troca pelo arquivo de verdade
// quando a gravacao inteira deu certo. Abrir o ofstream direto no arquivo
// de dados apagaria o conteudo antigo na hora; se a gravacao falhasse
// depois (disco cheio, por exemplo), os dados antigos e os novos se
// perdiam.
void Repositorio::salvar(const Personagem& personagem) const {
    string temporario = arquivo + ".tmp";
    ofstream saida(temporario.c_str());
    if (!saida.is_open()) {
        throw runtime_error("nao consegui abrir " + temporario + " para escrita");
    }
    // 10 digitos significativos: o peso volta igual ao que foi salvo.
    saida << setprecision(10);
    saida << "PERSONAGEM;" << personagem.getNome() << ";" << personagem.getForca() << "\n";

    vector<Item> itens = personagem.getInventario().listarPorNome();
    for (size_t i = 0; i < itens.size(); i++) {
        saida << "ITEM;" << itens[i].getNome() << ";" << itens[i].getCategoria() << ";"
              << itens[i].getPeso() << ";" << itens[i].getQuantidade() << "\n";
    }

    // O ofstream guarda o texto na memoria e so grava no disco aos poucos.
    // O close() grava o que faltou; se isso falhar, o "saida" fica em erro.
    // Por isso a conferencia vem DEPOIS do close, e nao antes.
    saida.close();
    if (!saida) {
        remove(temporario.c_str());
        throw runtime_error("erro ao escrever em " + temporario +
                            "; o arquivo " + arquivo + " ficou como estava");
    }

    // rename troca o arquivo antigo pelo novo. No Windows ele falha se o
    // destino ja existe; nesse caso apaga o antigo e tenta de novo.
    if (rename(temporario.c_str(), arquivo.c_str()) != 0) {
        remove(arquivo.c_str());
        if (rename(temporario.c_str(), arquivo.c_str()) != 0) {
            throw runtime_error("nao consegui trocar " + arquivo + " por " + temporario);
        }
    }
}

// Le o arquivo inteiro. Primeiro confere o formato de todas as linhas e
// guarda os itens num vector; so depois monta o personagem. Assim um erro
// no meio do arquivo nao deixa um personagem pela metade.
Personagem Repositorio::carregar() const {
    ifstream entrada(arquivo.c_str());
    if (!entrada.is_open()) {
        throw runtime_error("nao consegui abrir " + arquivo);
    }

    string nome;
    int forca = 0;
    bool achouPersonagem = false;
    vector<Item> itens;

    string linha;
    int numeroLinha = 0;
    while (getline(entrada, linha)) {
        numeroLinha++;
        // Arquivo salvo no Windows termina a linha com "\r\n".
        if (!linha.empty() && linha[linha.size() - 1] == '\r') {
            linha.erase(linha.size() - 1);
        }
        if (linha.empty()) {
            continue;
        }

        vector<string> campos = separar(linha);
        if (campos[0] == "PERSONAGEM") {
            if (achouPersonagem) {
                throw runtime_error(erroNaLinha(numeroLinha, "segundo PERSONAGEM no arquivo"));
            }
            if (campos.size() != 3) {
                throw runtime_error(erroNaLinha(numeroLinha,
                                                "PERSONAGEM precisa de 3 campos (PERSONAGEM;nome;forca)"));
            }
            nome = aparar(campos[1]);
            forca = paraInteiro(campos[2], numeroLinha);
            achouPersonagem = true;
        } else if (campos[0] == "ITEM") {
            if (campos.size() != 5) {
                throw runtime_error(erroNaLinha(numeroLinha,
                                                "ITEM precisa de 5 campos (ITEM;nome;categoria;peso;quantidade)"));
            }
            // O menu tira os espacos do comeco e do fim do que o usuario
            // digita. Se o arquivo tiver " Machado", sem aparar aqui o item
            // ficaria com um nome que ninguem consegue digitar no menu.
            string nomeItem = aparar(campos[1]);
            Item item(nomeItem, campos[2], paraDecimal(campos[3], numeroLinha),
                      paraInteiro(campos[4], numeroLinha));
            // find usa o operator== do Item (compara pelo nome). Como o nome
            // ja foi aparado, "Machado" e " Machado" contam como repetidos.
            if (find(itens.begin(), itens.end(), item) != itens.end()) {
                throw runtime_error(erroNaLinha(numeroLinha, "item repetido: " + nomeItem));
            }
            itens.push_back(item);
        } else {
            throw runtime_error(erroNaLinha(numeroLinha, "tipo de registro desconhecido: " + campos[0]));
        }
    }

    if (!achouPersonagem) {
        throw runtime_error("o arquivo " + arquivo + " nao tem a linha PERSONAGEM");
    }

    // O construtor e o coletar aplicam as regras de sempre (nome, forca,
    // categoria, peso). Se algo nao servir, eles lancam invalid_argument,
    // que sobe ate o Menu junto com os runtime_error acima.
    Personagem personagem(nome, forca);
    for (size_t i = 0; i < itens.size(); i++) {
        personagem.coletar(itens[i]);
    }
    personagem.limparHistorico();
    return personagem;
}

string Repositorio::fazerBackup() const {
    string copia = arquivo + ".bak";
    ifstream entrada(arquivo.c_str());
    ofstream saida(copia.c_str());
    if (!entrada.is_open() || !saida.is_open()) {
        throw runtime_error("nao consegui criar a copia " + copia);
    }
    saida << entrada.rdbuf();   // copia o conteudo inteiro de uma vez
    return copia;
}

// "ITEM;Espada;arma;2.5;1" vira {"ITEM", "Espada", "arma", "2.5", "1"}.
// getline com ';' le ate o proximo ';' em vez de ate o fim da linha.
vector<string> Repositorio::separar(const string& linha) {
    vector<string> campos;
    istringstream entrada(linha);
    string campo;
    while (getline(entrada, campo, ';')) {
        campos.push_back(campo);
    }
    // "a;b;" termina com ';': o getline nao devolve o ultimo campo vazio.
    if (!linha.empty() && linha[linha.size() - 1] == ';') {
        campos.push_back("");
    }
    return campos;
}

// Tira os espacos (e tabs) do comeco e do fim: "  Machado " vira "Machado".
// E a mesma regra que o Menu aplica ao que o usuario digita.
string Repositorio::aparar(const string& texto) {
    size_t inicio = texto.find_first_not_of(" \t");
    if (inicio == string::npos) {
        return "";   // so espacos: vira nome vazio, e o validarNome recusa
    }
    size_t fim = texto.find_last_not_of(" \t");
    return texto.substr(inicio, fim - inicio + 1);
}

// Converte com istringstream e confere se o texto inteiro foi usado:
// "12" serve; "12abc" e "abc" nao servem.
int Repositorio::paraInteiro(const string& texto, int numeroLinha) {
    istringstream entrada(texto);
    int valor;
    entrada >> valor;
    if (entrada.fail() || !entrada.eof()) {
        throw runtime_error(erroNaLinha(numeroLinha, "numero inteiro invalido: '" + texto + "'"));
    }
    return valor;
}

double Repositorio::paraDecimal(const string& texto, int numeroLinha) {
    istringstream entrada(texto);
    double valor;
    entrada >> valor;
    if (entrada.fail() || !entrada.eof()) {
        throw runtime_error(erroNaLinha(numeroLinha, "numero decimal invalido: '" + texto + "'"));
    }
    return valor;
}

string Repositorio::erroNaLinha(int numeroLinha, const string& msg) {
    ostringstream saida;
    saida << "linha " << numeroLinha << ": " << msg;
    return saida.str();
}
