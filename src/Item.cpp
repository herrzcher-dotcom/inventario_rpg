#include "Item.hpp"

using namespace std;

Item::Item(const string& nome, const string& categoria, double peso, int quantidade)
    : nome(nome), categoria(categoria), peso(peso), quantidade(quantidade) {
}

string Item::getNome() const { return nome; }
string Item::getCategoria() const { return categoria; }
double Item::getPeso() const { return peso; }
int Item::getQuantidade() const { return quantidade; }

double Item::pesoTotal() const {
    return peso * quantidade;
}

// As regras (quantidade valida, limite de peso) sao conferidas pelo
// Inventario antes de chamar estes dois metodos.
void Item::adicionar(int qtd) {
    quantidade += qtd;
}

void Item::remover(int qtd) {
    quantidade -= qtd;
}

bool Item::operator<(const Item& outro) const {
    if (pesoTotal() != outro.pesoTotal()) {
        return pesoTotal() < outro.pesoTotal();
    }
    return nome < outro.nome;
}

bool Item::operator==(const Item& outro) const {
    return nome == outro.nome;
}
