#ifndef REPOSITORIO_HPP
#define REPOSITORIO_HPP

#include <string>
#include <vector>

#include "Personagem.hpp"

// Salva e carrega o personagem num arquivo de texto. E a unica classe que
// abre arquivo. Formato, um registro por linha, campos separados por ';':
//
//   PERSONAGEM;Aventureiro;5
//   ITEM;Espada curta;arma;2.5;1
//
// Quando algo falha (arquivo que nao abre, linha com problema), lanca
// runtime_error. As regras do item (categoria, peso maximo) sao conferidas
// pelo proprio Personagem/Inventario, que lancam invalid_argument.
class Repositorio {
public:
    explicit Repositorio(const std::string& arquivo);

    std::string getArquivo() const;
    bool existe() const;

    void salvar(const Personagem& personagem) const;
    Personagem carregar() const;

    // Copia o arquivo para "<arquivo>.bak". Usado quando o carregamento
    // falha, para o arquivo com problema nao se perder ao salvar na saida.
    std::string fazerBackup() const;

private:
    std::string arquivo;

    static std::vector<std::string> separar(const std::string& linha);
    static std::string aparar(const std::string& texto);
    static int paraInteiro(const std::string& texto, int numeroLinha);
    static double paraDecimal(const std::string& texto, int numeroLinha);
    static std::string erroNaLinha(int numeroLinha, const std::string& msg);
};

#endif
