#include <iostream>
#include <stdexcept>
#include <vector>

#include "Item.hpp"
#include "Personagem.hpp"

using namespace std;

// Teste das etapas 2 e 3. Na etapa 4 este main da lugar ao menu.
int main() {
    Personagem p("Teste", 1);   // carga maxima 10 kg
    p.coletar(Item("Pocao de cura", "consumivel", 0.3, 3));
    p.coletar(Item("Espada curta", "arma", 2.5, 1));
    p.usar("Pocao de cura");

    try {
        p.coletar(Item("Bigorna", "diverso", 80, 1));
    } catch (const exception& e) {
        cout << "Erro esperado: " << e.what() << endl;
    }
    try {
        p.usar("Espada curta");
    } catch (const exception& e) {
        cout << "Erro esperado: " << e.what() << endl;
    }

    vector<Item> itens = p.getInventario().listarPorPeso();
    for (size_t i = 0; i < itens.size(); i++) {
        cout << itens[i].getNome() << " x" << itens[i].getQuantidade()
             << " = " << itens[i].pesoTotal() << " kg" << endl;
    }
    cout << "Peso: " << p.getInventario().pesoAtual() << " / " << p.cargaMaxima() << endl;
    return 0;
}
