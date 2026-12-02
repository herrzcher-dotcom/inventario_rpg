#include "Menu.hpp"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <list>
#include <map>
#include <stdexcept>

using namespace std;

// Tira os espacos do comeco e do fim: "  Espada " vira "Espada".
static string aparar(const string& texto) {
    size_t inicio = texto.find_first_not_of(" \t\r");
    if (inicio == string::npos) {
        return "";
    }
    size_t fim = texto.find_last_not_of(" \t\r");
    return texto.substr(inicio, fim - inicio + 1);
}

static string minusculas(string texto) {
    for (size_t i = 0; i < texto.size(); i++) {
        texto[i] = tolower((unsigned char) texto[i]);
    }
    return texto;
}

// O personagem comeca com o padrao da DESCRICAO e e trocado pelo do
// arquivo em carregarDados, se o arquivo existir.
Menu::Menu(const Repositorio& repositorio)
    : repositorio(repositorio), personagem("Aventureiro", 5) {
}

void Menu::executar() {
    cout << fixed << setprecision(2);   // pesos sempre com 2 casas
    carregarDados();

    while (true) {
        mostrarOpcoes();
        string opcao;
        if (!getline(cin, opcao)) {
            cout << endl;   // Ctrl+D ou fim do arquivo de exemplo
            break;
        }
        opcao = aparar(opcao);
        if (opcao == "0") {
            break;
        }

        // Qualquer erro lancado pelas classes (ou pela leitura de numero)
        // cai neste catch: mostra a mensagem e volta ao menu.
        try {
            if (opcao == "1") {
                opcaoColetar();
            } else if (opcao == "2") {
                opcaoUsar();
            } else if (opcao == "3") {
                opcaoDescartar();
            } else if (opcao == "4") {
                opcaoVerInventario();
            } else if (opcao == "5") {
                opcaoPorPeso();
            } else if (opcao == "6") {
                opcaoPorCategoria();
            } else if (opcao == "7") {
                opcaoHistorico();
            } else if (opcao == "8") {
                opcaoAlterarPersonagem();
            } else {
                cout << "Opcao invalida." << endl;
            }
        } catch (const exception& e) {
            cout << "Erro: " << e.what() << "." << endl;
        }

        if (!cin) {   // a entrada acabou no meio de uma opcao
            break;
        }
    }
    salvarDados();
}

void Menu::carregarDados() {
    if (!repositorio.existe()) {
        cout << "Arquivo " << repositorio.getArquivo()
             << " nao encontrado. Comecando com o inventario vazio." << endl;
        return;
    }
    try {
        personagem = repositorio.carregar();
        cout << "Dados carregados de " << repositorio.getArquivo() << ": "
             << personagem.getInventario().listarPorNome().size() << " item(ns)." << endl;
    } catch (const exception& e) {
        cout << "Erro ao carregar " << repositorio.getArquivo() << ": " << e.what() << "." << endl;
        try {
            string copia = repositorio.fazerBackup();
            cout << "Uma copia do arquivo foi guardada em " << copia << "." << endl;
        } catch (const exception& e2) {
            cout << "Erro: " << e2.what() << "." << endl;
        }
        cout << "Comecando com o inventario vazio." << endl;
    }
}

void Menu::salvarDados() {
    try {
        repositorio.salvar(personagem);
        cout << "Dados salvos em " << repositorio.getArquivo() << "." << endl;
    } catch (const exception& e) {
        cout << "Erro ao salvar: " << e.what() << "." << endl;
    }
}

void Menu::mostrarOpcoes() const {
    const Inventario& inv = personagem.getInventario();
    cout << endl
         << "=== Inventario de " << personagem.getNome() << " ("
         << inv.pesoAtual() << " / " << inv.getPesoMaximo() << " kg) ===" << endl
         << "1) Coletar item" << endl
         << "2) Usar item" << endl
         << "3) Descartar item" << endl
         << "4) Ver inventario" << endl
         << "5) Itens do mais leve ao mais pesado" << endl
         << "6) Peso por categoria" << endl
         << "7) Historico" << endl
         << "8) Alterar personagem" << endl
         << "0) Salvar e sair" << endl
         << "Opcao: ";
}

void Menu::mostrarTabela(const vector<Item>& itens) const {
    cout << left << setw(24) << "Item" << setw(12) << "Categoria"
         << right << setw(5) << "Qtd" << setw(10) << "Peso un." << setw(10) << "Total" << endl;
    for (size_t i = 0; i < itens.size(); i++) {
        cout << left << setw(24) << itens[i].getNome() << setw(12) << itens[i].getCategoria()
             << right << setw(5) << itens[i].getQuantidade()
             << setw(10) << itens[i].getPeso() << setw(10) << itens[i].pesoTotal() << endl;
    }
    const Inventario& inv = personagem.getInventario();
    cout << "Carregando " << inv.pesoAtual() << " de " << inv.getPesoMaximo() << " kg." << endl;
}

void Menu::opcaoColetar() {
    string nome = lerTexto("Nome do item: ");
    Inventario::validarNome(nome);   // avisa ja, antes de pedir o resto

    int quantidade = 0;
    if (personagem.getInventario().contem(nome)) {
        quantidade = lerInteiro("Quantidade: ");
        personagem.coletar(nome, quantidade);
    } else {
        string categoria = minusculas(lerTexto("Categoria (arma, armadura, consumivel, diverso): "));
        double peso = lerDecimal("Peso de uma unidade (kg): ");
        quantidade = lerInteiro("Quantidade: ");
        personagem.coletar(Item(nome, categoria, peso, quantidade));
    }
    // So chega aqui se nada lancou excecao.
    cout << "Coletado: " << quantidade << "x " << nome << "." << endl;
}

void Menu::opcaoUsar() {
    string nome = lerTexto("Nome do item: ");
    int restam = personagem.usar(nome);
    cout << "Usou 1x " << nome << ". ";
    mostrarRestantes(nome, restam);
}

void Menu::opcaoDescartar() {
    string nome = lerTexto("Nome do item: ");
    if (!personagem.getInventario().contem(nome)) {
        // Mesma mensagem da excecao do Inventario, para o usuario ver o
        // mesmo texto ao usar e ao descartar.
        cout << "Erro: item nao encontrado: " << nome << "." << endl;
        return;
    }
    int quantidade = lerInteiro("Quantidade: ");
    int restam = personagem.descartar(nome, quantidade);
    cout << "Descartou " << quantidade << "x " << nome << ". ";
    mostrarRestantes(nome, restam);
}

void Menu::mostrarRestantes(const string& nome, int restam) const {
    if (restam == 0) {
        cout << nome << " saiu do inventario." << endl;
    } else {
        cout << "Restam " << restam << "." << endl;
    }
}

void Menu::opcaoVerInventario() const {
    if (personagem.getInventario().vazio()) {
        cout << "Inventario vazio." << endl;
        return;
    }
    mostrarTabela(personagem.getInventario().listarPorNome());
}

void Menu::opcaoPorPeso() const {
    if (personagem.getInventario().vazio()) {
        cout << "Inventario vazio." << endl;
        return;
    }
    mostrarTabela(personagem.getInventario().listarPorPeso());
}

void Menu::opcaoPorCategoria() const {
    if (personagem.getInventario().vazio()) {
        cout << "Inventario vazio." << endl;
        return;
    }
    map<string, double> pesos = personagem.getInventario().pesoPorCategoria();
    map<string, double>::const_iterator it;
    for (it = pesos.begin(); it != pesos.end(); ++it) {
        cout << left << setw(12) << it->first << right << setw(10) << it->second << " kg" << endl;
    }
}

void Menu::opcaoHistorico() const {
    list<string> historico = personagem.getHistorico();
    if (historico.empty()) {
        cout << "Nenhuma acao registrada." << endl;
        return;
    }
    int n = 1;
    list<string>::const_iterator it;
    for (it = historico.begin(); it != historico.end(); ++it) {
        cout << n << ". " << *it << endl;
        n++;
    }
}

// Confere o nome antes de mudar a forca. Assim, se algo der errado, nada
// muda: nem o nome nem a forca.
void Menu::opcaoAlterarPersonagem() {
    string nome = lerTexto("Novo nome: ");
    Inventario::validarNome(nome);
    int forca = lerInteiro("Nova forca (1 a 10): ");
    personagem.setForca(forca);
    personagem.setNome(nome);
    cout << "Personagem: " << personagem.getNome() << ", forca " << personagem.getForca()
         << ", carga maxima " << personagem.cargaMaxima() << " kg." << endl;
}

string Menu::lerLinha(const string& pergunta) {
    cout << pergunta;
    string linha;
    if (!getline(cin, linha)) {
        throw runtime_error("a entrada terminou");
    }
    return linha;
}

string Menu::lerTexto(const string& pergunta) {
    return aparar(lerLinha(pergunta));
}

// stoi sozinho aceita "12abc" (le o 12 e ignora o resto). O "pos" diz ate
// onde ele leu; se nao leu tudo, o texto nao e um numero.
int Menu::lerInteiro(const string& pergunta) {
    string texto = lerTexto(pergunta);
    size_t pos = 0;
    int valor = 0;
    try {
        valor = stoi(texto, &pos);
    } catch (const exception& e) {
        // stoi lanca invalid_argument ("abc") ou out_of_range ("99999999999")
        throw invalid_argument("digite um numero inteiro valido ('" + texto + "' nao serve)");
    }
    if (pos != texto.size()) {
        throw invalid_argument("digite um numero inteiro valido ('" + texto + "' nao serve)");
    }
    return valor;
}

// Aceita virgula ou ponto: "1,5" vira "1.5" antes do stod.
double Menu::lerDecimal(const string& pergunta) {
    string texto = lerTexto(pergunta);
    for (size_t i = 0; i < texto.size(); i++) {
        if (texto[i] == ',') {
            texto[i] = '.';
        }
    }
    size_t pos = 0;
    double valor = 0;
    try {
        valor = stod(texto, &pos);
    } catch (const exception& e) {
        throw invalid_argument("digite um numero valido ('" + texto + "' nao serve)");
    }
    if (pos != texto.size()) {
        throw invalid_argument("digite um numero valido ('" + texto + "' nao serve)");
    }
    return valor;
}
