#ifndef ITEM_HPP
#define ITEM_HPP

#include <string>

// Um item do inventario. Itens iguais se acumulam: tres pocoes viram
// um Item so, com quantidade 3.
class Item {
public:
    Item(const std::string& nome, const std::string& categoria,
         double peso, int quantidade);

    std::string getNome() const;
    std::string getCategoria() const;
    double getPeso() const;       // peso de uma unidade, em kg
    int getQuantidade() const;
    double pesoTotal() const;     // peso * quantidade

    void adicionar(int qtd);
    void remover(int qtd);

    // Usado pelo sort: o item mais leve (peso total) vem antes.
    // Empatando, vem antes o de nome menor (ordem alfabetica).
    bool operator<(const Item& outro) const;

    // Usado pelo find: dois itens sao "o mesmo" quando tem o mesmo nome.
    bool operator==(const Item& outro) const;

private:
    std::string nome;
    std::string categoria;
    double peso;
    int quantidade;
};

#endif
