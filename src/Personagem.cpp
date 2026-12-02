#include "Personagem.hpp"

#include <sstream>
#include <stdexcept>

using namespace std;

// Os membros sao criados primeiro (lista de inicializacao) e so depois o
// corpo valida. Se o nome ou a forca nao servirem, o construtor lanca e o
// objeto nunca chega a existir para quem chamou.
Personagem::Personagem(const string& nome, int forca)
    : nome(nome), forca(forca), inventario(forca * 10.0) {
    Inventario::validarNome(nome);
    validarForca(forca);
}

string Personagem::getNome() const { return nome; }
int Personagem::getForca() const { return forca; }

double Personagem::cargaMaxima() const {
    return forca * 10.0;
}

void Personagem::validarForca(int forca) {
    if (forca < FORCA_MINIMA || forca > FORCA_MAXIMA) {
        throw invalid_argument("a forca deve ir de 1 a 10");
    }
}

void Personagem::setNome(const string& novoNome) {
    Inventario::validarNome(novoNome);
    nome = novoNome;
}

// Se o peso atual nao cabe na nova carga, setPesoMaximo lanca e a forca
// continua a antiga (a linha "forca = novaForca" nem chega a rodar).
void Personagem::setForca(int novaForca) {
    validarForca(novaForca);
    inventario.setPesoMaximo(novaForca * 10.0);
    forca = novaForca;
}

void Personagem::registrar(const string& acao) {
    historico.push_front(acao);
    if ((int) historico.size() > TAMANHO_HISTORICO) {
        historico.pop_back();
    }
}

// Em todos os metodos abaixo, se o inventario lancar uma excecao, o
// registrar nao roda: so entra no historico o que deu certo.
void Personagem::coletar(const Item& novo) {
    inventario.coletar(novo);
    ostringstream acao;
    acao << "Coletou " << novo.getQuantidade() << "x " << novo.getNome();
    registrar(acao.str());
}

void Personagem::coletar(const string& nomeItem, int quantidade) {
    inventario.coletar(nomeItem, quantidade);
    ostringstream acao;
    acao << "Coletou " << quantidade << "x " << nomeItem;
    registrar(acao.str());
}

int Personagem::usar(const string& nomeItem) {
    int restam = inventario.usar(nomeItem);
    registrar("Usou 1x " + nomeItem);
    return restam;
}

int Personagem::descartar(const string& nomeItem, int quantidade) {
    int restam = inventario.descartar(nomeItem, quantidade);
    ostringstream acao;
    acao << "Descartou " << quantidade << "x " << nomeItem;
    registrar(acao.str());
    return restam;
}

const Inventario& Personagem::getInventario() const {
    return inventario;
}

list<string> Personagem::getHistorico() const {
    return historico;
}

void Personagem::limparHistorico() {
    historico.clear();
}
