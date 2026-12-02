#ifndef MENU_HPP
#define MENU_HPP

#include <string>
#include <vector>

#include "Item.hpp"
#include "Personagem.hpp"
#include "Repositorio.hpp"

// A interface em modo texto. E a unica parte do sistema que usa cin e
// cout, e e aqui que ficam os try/catch: as outras classes lancam a
// excecao e o Menu mostra a mensagem e volta para as opcoes.
class Menu {
public:
    explicit Menu(const Repositorio& repositorio);

    // Carrega os dados, mostra o menu ate o usuario sair e salva.
    void executar();

private:
    Repositorio repositorio;
    Personagem personagem;

    void carregarDados();
    void salvarDados();
    void mostrarOpcoes() const;
    void mostrarTabela(const std::vector<Item>& itens) const;
    void mostrarRestantes(const std::string& nome, int restam) const;

    void opcaoColetar();
    void opcaoUsar();
    void opcaoDescartar();
    void opcaoVerInventario() const;
    void opcaoPorPeso() const;
    void opcaoPorCategoria() const;
    void opcaoHistorico() const;
    void opcaoAlterarPersonagem();

    // Leitura do teclado. Todas leem uma linha inteira com getline.
    std::string lerLinha(const std::string& pergunta);
    std::string lerTexto(const std::string& pergunta);
    int lerInteiro(const std::string& pergunta);
    double lerDecimal(const std::string& pergunta);
};

#endif
