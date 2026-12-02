#ifndef INVENTARIO_HPP
#define INVENTARIO_HPP

#include <map>
#include <set>
#include <string>
#include <vector>

#include "Item.hpp"

// Guarda os itens do personagem e aplica as regras de peso, categoria e
// quantidade. Quando uma regra nao e cumprida, lanca invalid_argument com
// a explicacao; quem mostra a mensagem e o Menu.
class Inventario {
public:
    explicit Inventario(double pesoMaximo);

    bool contem(const std::string& nome) const;
    bool vazio() const;

    // Coleta um item novo (o nome ainda nao esta no inventario).
    void coletar(const Item& novo);
    // Soma unidades a um item que ja esta no inventario.
    void coletar(const std::string& nome, int quantidade);

    // Gasta uma unidade de um consumivel. Devolve quantas restam.
    int usar(const std::string& nome);
    // Descarta unidades. Devolve quantas restam (0 = o item saiu).
    int descartar(const std::string& nome, int quantidade);

    double pesoAtual() const;
    double getPesoMaximo() const;
    void setPesoMaximo(double novoMaximo);

    std::vector<Item> listarPorNome() const;
    std::vector<Item> listarPorPeso() const;
    std::map<std::string, double> pesoPorCategoria() const;
    std::set<std::string> getCategorias() const;

    // Regra de nome (nao vazio, sem ';'). Publica porque o Personagem
    // usa a mesma regra para o nome dele.
    static void validarNome(const std::string& nome);

    static const int QUANTIDADE_MAXIMA = 999;

private:
    std::map<std::string, Item> itens;   // chave: nome do item
    std::set<std::string> categorias;    // categorias aceitas
    double pesoMaximo;

    void validarQuantidade(int quantidade) const;
    void validarPesoExtra(double extra) const;
    Item& buscar(const std::string& nome);
};

#endif
