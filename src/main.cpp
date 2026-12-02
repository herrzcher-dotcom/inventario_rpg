#include <string>

#include "Menu.hpp"
#include "Repositorio.hpp"

using namespace std;

// Uso: ./sistema            (dados em inventario.txt)
//      ./sistema outro.txt  (dados em outro arquivo)
int main(int argc, char* argv[]) {
    string arquivo = "inventario.txt";
    if (argc > 1) {
        arquivo = argv[1];
    }
    Repositorio repositorio(arquivo);
    Menu menu(repositorio);
    menu.executar();
    return 0;
}
