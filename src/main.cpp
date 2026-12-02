#include <iostream>

#include "Item.hpp"

using namespace std;

// Teste da etapa 1. Na etapa 4 este main da lugar ao menu.
int main() {
    Item pocao("Pocao de cura", "consumivel", 0.3, 3);
    Item espada("Espada curta", "arma", 2.5, 1);

    cout << pocao.getNome() << ": " << pocao.pesoTotal() << " kg" << endl;
    cout << espada.getNome() << ": " << espada.pesoTotal() << " kg" << endl;
    cout << "pocao < espada? " << (pocao < espada ? "sim" : "nao") << endl;
    cout << "pocao == espada? " << (pocao == espada ? "sim" : "nao") << endl;
    return 0;
}
