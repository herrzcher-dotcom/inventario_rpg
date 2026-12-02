#include "Inventario.hpp"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>

using namespace std;

// Contas com double podem dar 50.000000001 em vez de 50. Esta folga evita
// recusar uma coleta que cabe exatamente no limite.
static const double FOLGA = 1e-9;

// Monta "12.50" a partir de 12.5, para as mensagens de erro.
static string formatarPeso(double kg) {
    ostringstream saida;
    saida << fixed << setprecision(2) << kg;
    return saida.str();
}

Inventario::Inventario(double pesoMaximo) : pesoMaximo(pesoMaximo) {
    categorias.insert("arma");
    categorias.insert("armadura");
    categorias.insert("consumivel");
    categorias.insert("diverso");
}

bool Inventario::contem(const string& nome) const {
    return itens.count(nome) > 0;
}

bool Inventario::vazio() const {
    return itens.empty();
}

void Inventario::validarNome(const string& nome) {
    if (nome.empty()) {
        throw invalid_argument("o nome nao pode ser vazio");
    }
    if (nome.find(';') != string::npos) {
        throw invalid_argument("o nome nao pode conter ';'");
    }
}

void Inventario::validarQuantidade(int quantidade) const {
    if (quantidade < 1 || quantidade > QUANTIDADE_MAXIMA) {
        throw invalid_argument("a quantidade deve ir de 1 a 999");
    }
}

void Inventario::validarPesoExtra(double extra) const {
    if (pesoAtual() + extra > pesoMaximo + FOLGA) {
        throw invalid_argument("peso excedido: carregando " + formatarPeso(pesoAtual()) +
                               " kg, a coleta soma " + formatarPeso(extra) +
                               " kg e o limite e " + formatarPeso(pesoMaximo) + " kg");
    }
}

// Devolve o item pelo nome, ou lanca se ele nao existe. A referencia
// permite alterar o item que esta dentro do map.
Item& Inventario::buscar(const string& nome) {
    map<string, Item>::iterator it = itens.find(nome);
    if (it == itens.end()) {
        throw invalid_argument("item nao encontrado: " + nome);
    }
    return it->second;
}

void Inventario::coletar(const Item& novo) {
    validarNome(novo.getNome());
    if (contem(novo.getNome())) {
        throw invalid_argument("o item ja existe no inventario: " + novo.getNome());
    }
    if (categorias.count(novo.getCategoria()) == 0) {
        throw invalid_argument("categoria invalida: '" + novo.getCategoria() +
                               "' (aceitas: arma, armadura, consumivel, diverso)");
    }
    // Escrito assim (e nao "peso < 0.01 || peso > 1000") para recusar
    // tambem o NaN, que da falso em qualquer comparacao.
    if (!(novo.getPeso() >= 0.01 && novo.getPeso() <= 1000)) {
        throw invalid_argument("o peso de uma unidade deve ir de 0.01 a 1000 kg");
    }
    validarQuantidade(novo.getQuantidade());
    validarPesoExtra(novo.pesoTotal());

    // insert recebe um par (chave, valor).
    itens.insert(make_pair(novo.getNome(), novo));
}

void Inventario::coletar(const string& nome, int quantidade) {
    Item& item = buscar(nome);
    validarQuantidade(quantidade);
    if (item.getQuantidade() + quantidade > QUANTIDADE_MAXIMA) {
        throw invalid_argument("o item ficaria com mais de 999 unidades");
    }
    validarPesoExtra(item.getPeso() * quantidade);
    item.adicionar(quantidade);
}

int Inventario::usar(const string& nome) {
    Item& item = buscar(nome);
    if (item.getCategoria() != "consumivel") {
        throw invalid_argument("so itens da categoria consumivel podem ser usados ('" +
                               nome + "' e " + item.getCategoria() + ")");
    }
    item.remover(1);
    int restam = item.getQuantidade();
    if (restam == 0) {
        itens.erase(nome);   // depois daqui a referencia "item" nao vale mais
    }
    return restam;
}

int Inventario::descartar(const string& nome, int quantidade) {
    Item& item = buscar(nome);
    validarQuantidade(quantidade);
    if (quantidade > item.getQuantidade()) {
        ostringstream msg;
        msg << "so existem " << item.getQuantidade() << " unidade(s) de " << nome;
        throw invalid_argument(msg.str());
    }
    item.remover(quantidade);
    int restam = item.getQuantidade();
    if (restam == 0) {
        itens.erase(nome);
    }
    return restam;
}

double Inventario::pesoAtual() const {
    double total = 0;
    map<string, Item>::const_iterator it;
    for (it = itens.begin(); it != itens.end(); ++it) {
        total += it->second.pesoTotal();
    }
    return total;
}

double Inventario::getPesoMaximo() const {
    return pesoMaximo;
}

void Inventario::setPesoMaximo(double novoMaximo) {
    if (pesoAtual() > novoMaximo + FOLGA) {
        throw invalid_argument("o personagem carrega " + formatarPeso(pesoAtual()) +
                               " kg e a nova carga maxima seria " +
                               formatarPeso(novoMaximo) + " kg");
    }
    pesoMaximo = novoMaximo;
}

// O map ja guarda as chaves em ordem alfabetica, entao basta copiar.
vector<Item> Inventario::listarPorNome() const {
    vector<Item> lista;
    map<string, Item>::const_iterator it;
    for (it = itens.begin(); it != itens.end(); ++it) {
        lista.push_back(it->second);
    }
    return lista;
}

// sort usa o operator< da classe Item: do mais leve ao mais pesado.
vector<Item> Inventario::listarPorPeso() const {
    vector<Item> lista = listarPorNome();
    sort(lista.begin(), lista.end());
    return lista;
}

// map<categoria, peso>: o operator[] cria a chave com 0 na primeira vez.
map<string, double> Inventario::pesoPorCategoria() const {
    map<string, double> pesos;
    map<string, Item>::const_iterator it;
    for (it = itens.begin(); it != itens.end(); ++it) {
        pesos[it->second.getCategoria()] += it->second.pesoTotal();
    }
    return pesos;
}

set<string> Inventario::getCategorias() const {
    return categorias;
}
