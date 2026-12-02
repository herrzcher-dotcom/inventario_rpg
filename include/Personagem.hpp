#ifndef PERSONAGEM_HPP
#define PERSONAGEM_HPP

#include <list>
#include <string>

#include "Inventario.hpp"
#include "Item.hpp"

// O personagem: nome, forca, o inventario e o historico das ultimas acoes.
// A carga maxima e forca * 10 kg.
class Personagem {
public:
    Personagem(const std::string& nome, int forca);

    std::string getNome() const;
    int getForca() const;
    double cargaMaxima() const;

    void setNome(const std::string& novoNome);
    void setForca(int novaForca);

    // Estes tres repassam para o inventario e registram no historico.
    void coletar(const Item& novo);
    void coletar(const std::string& nome, int quantidade);
    int usar(const std::string& nome);
    int descartar(const std::string& nome, int quantidade);

    // Leitura do inventario (o Menu so consulta; para mudar, usa os
    // metodos acima, que registram no historico).
    const Inventario& getInventario() const;

    // Da mais recente para a mais antiga.
    std::list<std::string> getHistorico() const;
    // Usado depois de carregar do arquivo, para o carregamento nao
    // aparecer como "Coletou..." no historico.
    void limparHistorico();

    static const int FORCA_MINIMA = 1;
    static const int FORCA_MAXIMA = 10;
    static const int TAMANHO_HISTORICO = 10;

private:
    std::string nome;
    int forca;
    Inventario inventario;
    std::list<std::string> historico;

    void registrar(const std::string& acao);
    static void validarForca(int forca);
};

#endif
