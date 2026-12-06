#include <iostream>
#include <algorithm>

#include "Cadastros.hpp"
#include "Util.hpp"

Cadastros::Cadastros() {

    // dados de exemplo
    categorias = {"Doces", "Salgados", "Pães", "Bebidas"};

    // ProdutoUnitario: nome, categoria, subcategoria, preço, estoque (em unidades)
    // ProdutoPesavel: nome, categoria, subcategoria, preço da fatia, preço do kg, estoque (em kg)
    produtos.push_back(std::make_unique<ProdutoUnitario>("Pão doce de coco", "Doces", "Pão doce", 4.00, 20));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Sonho de creme", "Doces", "Sonhos", 4.50, 15));
    produtos.push_back(std::make_unique<ProdutoPesavel>("Bolo de cenoura", "Doces", "Bolos", 5.00, 25.00, 5.0));
    produtos.push_back(std::make_unique<ProdutoPesavel>("Torta de limão", "Doces", "Tortas", 7.00, 45.00, 4.0));
    produtos.push_back(std::make_unique<ProdutoPesavel>("Torta de morango", "Doces", "Tortas", 8.00, 55.00, 4.0));

    produtos.push_back(std::make_unique<ProdutoUnitario>("Brigadeiro", "Doces", "Densos", 3.00, 30));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Beijinho", "Doces", "Densos", 3.00, 30));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Brownie", "Doces", "Densos", 2.00, 25));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Empada de frango", "Salgados", "Assados", 6.00, 20));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Torta de frango", "Salgados", "Assados", 9.00, 12));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Coxinha", "Salgados", "Fritos", 6.50, 40));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Bolinha de queijo", "Salgados", "Fritos", 4.00, 40));

    produtos.push_back(std::make_unique<ProdutoUnitario>("Misto quente", "Salgados", "Lanches", 9.00, 8));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Sanduíche natural", "Salgados", "Lanches", 11.00, 13));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Pão francês", "Pães", "Tradicionais", 0.80, 60));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Pão de queijo", "Pães", "Tradicionais", 3.50, 50));
    produtos.push_back(std::make_unique<ProdutoPesavel>("Pão multigrãos", "Pães", "Integrais", 2.50, 22.00, 5.0));

    produtos.push_back(std::make_unique<ProdutoUnitario>("Refrigerante lata", "Bebidas", "Frias", 4.50, 20));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Expresso", "Bebidas", "Quentes", 5.00, 25));
    produtos.push_back(std::make_unique<ProdutoUnitario>("Capuccino", "Bebidas", "Quentes", 8.00, 12));

    // nome, telefone, login, senha
    clientes.push_back({"Ana Souza", "(41) 99999-1111", "ana", "ana123"});
    clientes.push_back({"Bruno Lima", "(41) 98888-2222", "bruno", "bruno123"});
    clientes.push_back({"Guilherme Costa", "(43) 99777-3333", "guilherme", "gui123"});

    // nome, cargo, login, senha
    funcionarios.push_back({"Carla Mendes", "Atendente", "carla", "carla123"});
    funcionarios.push_back({"Julia Akita", "Confeiteira", "julia", "julia123"});
    funcionarios.push_back({"Marcos Silva", "Padeiro", "marcos", "marcos123"});
}

void Cadastros::menu(const std::string& caminho, const std::string& usuarioAutenticado) {
    int opcao;
    do {
        std::cout << '\n';
        mostrarCaminho(caminho);
        std::cout << "1. Clientes\n"
                  << "2. Produtos\n"
                  << "3. Funcionários\n"
                  << "4. Remover Cadastro\n"
                  << "5. Retornar\n";

        opcao = lerInteiro("> ");

        switch (opcao) {
            case 1:
                cadastrarCliente();
                break;
            case 2:
                cadastrarProduto(); 
                break;
            case 3:
                cadastrarFuncionario();
                break;
            case 4: 
                menuRemocao(caminho + " > Remover Cadastro", usuarioAutenticado);
                break;
            case 5:
                break;

            default: 
                std::cout << "Opção inválida!\n";
        }
        
    } while (opcao != 5);
}

// Cadastros:
std::string Cadastros::cadastrarCliente() {
    std::cout << "\n---- Novo cliente ----\n";

    std::string nome = lerTexto("Nome: ");
    std::string telefone = lerTexto("Telefone: ");
    std::string login = lerLoginDisponivel();
    std::string senha = lerTexto("Senha: ");

    clientes.push_back(Cliente(nome, telefone, login, senha));
    std::cout << "\nCliente cadastrado!\n";
    return nome;
}

void Cadastros::cadastrarFuncionario() {
    std::cout << "\n---- Novo funcionário ----\n";

    std::string nome = lerTexto("Nome: ");
    std::string cargo = lerTexto("Cargo: ");
    std::string login = lerLoginDisponivel();
    std::string senha = lerTexto("Senha: ");

    funcionarios.push_back(Funcionario(nome, cargo, login, senha));
    std::cout << "\nFuncionário cadastrado!\n";
}

void Cadastros::cadastrarProduto() {
    std::cout << "\n---- Novo produto ----\n";

    std::string nome = lerTexto("Nome: ");
    while (produtoExiste(nome)) {
        std::cout << "Já existe um produto com esse nome.\n";
        nome = lerTexto("\nNome: ");
    }

    double preco = lerDecimal("Preço da unidade ou fatia (R$): ");
    double precoKg = lerDecimal("Preço por kg (R$) - 0 se não for vendido por peso: ");

    // o estoque é em kg para produtos pesáveis e em unidades para os demais
    double estoque;
    if (precoKg > 0) {
        estoque = lerDecimal("Estoque inicial (em kg): ");
        if (estoque == 0) {
            std::cout << "Valor inválido.\n";
        }
    } else {
        int unidades = lerInteiro("Estoque inicial (em unidades): ");
        while (unidades < 0) {
            std::cout << "Valor inválido.\n";
            unidades = lerInteiro("Estoque inicial (em unidades): ");
        }
        estoque = unidades;
    }

    // mostra as categorias que já existem para evitar nomes repetidos/diferentes
    if (!categorias.empty()) {    
        std::cout << "\nCategorias existentes:\n";
        for (const std::string& categoria : categorias) {
            std::cout << "  - " << categoria << "\n";
        }
    }
    std::string categoria = lerTexto("\nCategoria (existente ou nova): ");

    bool jaExiste = false;
    for (const std::string& cat : categorias) {
        if (cat == categoria) {
            jaExiste = true;
        }
    }
    if (!jaExiste) {
        categorias.push_back(categoria);
    }

    std::vector<std::string> existentes = subcategoriasDe(categoria);
    if (!existentes.empty()) {
        std::cout << "\nSubcategorias existentes:\n";
        for (const std::string& subcategoria : existentes) {
            std::cout << "  - " << subcategoria << "\n";
        }
    }
    std::string subcategoria = lerTexto("\nSubcategoria (existente ou nova): ");

    // com preço por kg é um produto pesável; sem, é vendido só por unidade
    if (precoKg > 0) {
        produtos.push_back(std::make_unique<ProdutoPesavel>(nome, categoria, subcategoria, preco, precoKg, estoque));
    } else {
        produtos.push_back(std::make_unique<ProdutoUnitario>(nome, categoria, subcategoria, preco, estoque));
    }
    std::cout << "\nProduto cadastrado!\n";
}

// Remoções:
void Cadastros::menuRemocao(std::string caminho, const std::string& usuarioAutenticado) {
    int opcao;
    do {
        std::cout << '\n';
        mostrarCaminho(caminho);
        std::cout << "1. Remover Cliente\n"
                  << "2. Remover Funcionário\n"
                  << "3. Remover Categoria\n"
                  << "4. Remover Produto\n"
                  << "5. Retornar\n";

        opcao = lerInteiro("> ");

        switch (opcao) {
            case 1: 
                removerCliente();
                break;
            case 2: 
                removerFuncionario(usuarioAutenticado);
                break;
            case 3:
                removerCategoria();
                break;
            case 4: 
                removerProduto(); 
                break;
            case 5:
                break;

            default: 
                std::cout << "Opção inválida!\n";
        }
        
    } while (opcao != 5);
}

void Cadastros::removerFuncionario(const std::string& usuarioAtual) {
    while (true) {
        std::string nome = lerTexto("\nDigite o nome do funcionário a ser removido: ");

        if (nome == usuarioAtual) {
            if (!confirmar("Você não tem permissão para se auto remover. Tentar novamente?")) {
                std::cout << "\nOperação cancelada.\n";
                return;
            }
            continue;
        }

        auto it = std::find_if(funcionarios.begin(), funcionarios.end(), [&](const Funcionario& f) {
                return f.getNome() == nome;
            });

        if (it == funcionarios.end()) {
            if (!confirmar("Nenhum funcionário com esse nome. Tentar novamente?")) {
                std::cout << "\nOperação cancelada.\n";
                return;
            }
            continue;
        }

        if (confirmar("Tem certeza de que deseja remover o funcionário?")) {
            funcionarios.erase(it);
            std::cout << "\nFuncionário removido!\n";
        } else {
            std::cout << "\nOperação cancelada.\n";
        }
        return;
    }
}

void Cadastros::removerCliente() {
    while (true) {
        std::string nome = lerTexto("\nDigite o nome do cliente a ser removido: ");

        auto it = std::find_if(clientes.begin(), clientes.end(), [&](const Cliente& c) {
                return c.getNome() == nome;
            });

        if (it == clientes.end()) {
            if (!confirmar("Nenhum cliente com esse nome. Tentar novamente?")) {
                std::cout << "\nOperação cancelada.\n";
                return;
            }
            continue;
        }

        if (confirmar("Tem certeza de que deseja remover o cliente?")) {
            clientes.erase(it);
            std::cout << "\nCliente removido!\n";
        } else {
            std::cout << "\nOperação cancelada.\n";
        }
        return;
    }
}

void Cadastros::removerCategoria() {
    while (true) {
        std::string nomeCategoria = lerTexto("\nDigite o nome da categoria a ser removida: ");

        auto it = std::find(categorias.begin(), categorias.end(), nomeCategoria);
        if (it == categorias.end()) {
            if (!confirmar("Nenhuma categoria com esse nome. Tentar novamente?")) {
                std::cout << "\nOperação cancelada.\n";
                return;
            }
            continue;
        }

        bool emUso = std::any_of(produtos.begin(), produtos.end(), [&](const std::unique_ptr<Produto>& p) {
                return p->getCategoria() == nomeCategoria;
            });

        if (emUso) {
            if (!confirmar("Não é possível remover uma categoria que possui produtos. Tentar novamente?")) {
                std::cout << "\nOperação cancelada.\n";
                return;
            }
            continue;
        }
        if (confirmar("Tem certeza de que deseja remover a categoria?")) {
            categorias.erase(it);
            std::cout << "\nCategoria removida!\n";
        } else {
            std::cout << "\nOperação cancelada.\n";
        }
        return;
    }
}

void Cadastros::removerProduto() {
    while (true) {
        std::string nomeProduto = lerTexto("\nDigite o nome do produto a ser removido: ");
        
        auto it = std::find_if(produtos.begin(), produtos.end(), [&](const std::unique_ptr<Produto>& p) {
                return p->getNome() == nomeProduto;
            });

        if (it == produtos.end()) {
            if (!confirmar("Nenhum produto com esse nome. Tentar novamente?")) {
                std::cout << "\nOperação cancelada.\n";
                return;
            }
            continue;
        }

        if ((*it)->getEstoque() > 0) {
            if (!confirmar("Não é possível remover um produto com estoque. Tentar novamente?")) {
                std::cout << "\nOperação cancelada.\n";
                return;
            }
            continue;
        }

        if (confirmar("Tem certeza de que deseja remover o produto?")) {
            produtos.erase(it);
            std::cout << "\nProduto removido!\n";
        } else {
            std::cout << "\nOperação cancelada.\n";
        }
        return;
    }
}

// Login:
bool Cadastros::loginExiste(const std::string& login) const {
    for (const Cliente& cliente : clientes) {
        if (cliente.getLogin() == login) {
            return true;
        }
    }
    for (const Funcionario& funcionario : funcionarios) {
        if (funcionario.getLogin() == login) {
            return true;
        }
    }
    return false;
}

// pede um login até digitarem um que ainda não esteja em uso
std::string Cadastros::lerLoginDisponivel() const {
    std::string login = lerTexto("Login: ");
    while (loginExiste(login)) {
        std::cout << "Esse login já está em uso. Escolha outro.\n";
        login = lerTexto("Login: ");
    }
    return login;
}

const Cliente* Cadastros::autenticarCliente(const std::string& login, const std::string& senha) const {
    for (const Cliente& cliente : clientes) {
        if (cliente.autenticar(login, senha)) {
            return &cliente;
        }
    }
    return nullptr;
}

const Funcionario* Cadastros::autenticarFuncionario(const std::string& login, const std::string& senha) const {
    for (const Funcionario& funcionario : funcionarios) {
        if (funcionario.autenticar(login, senha)) {
            return &funcionario;
        }
    }
    return nullptr;
}

// Feedback:
void Cadastros::registrarFeedback(const std::string& tipo, const std::string& autor, const std::string& texto) {
    feedbacks.push_back(tipo + " de " + autor + ": " + texto);
}

// Estoque:
bool Cadastros::produtoExiste(const std::string& nome) const {
    for (const std::unique_ptr<Produto>& produto : produtos) {
        if (minusculas(produto->getNome()) == minusculas(nome)) {
            return true;
        }
    }
    return false;
}

void Cadastros::baixarEstoque(const std::string& nomeProduto, double quantidade) {
    for (std::unique_ptr<Produto>& produto : produtos) {
        if (produto->getNome() == nomeProduto) {
            produto->baixarEstoque(quantidade);
            return;
        }
    }
}

// Leitura dos dados:
const std::vector<std::string>& Cadastros::getCategorias() const { return categorias; }
const std::vector<std::unique_ptr<Produto>>& Cadastros::getProdutos() const { return produtos; }
const std::vector<Cliente>& Cadastros::getClientes() const { return clientes; }
const std::vector<Funcionario>& Cadastros::getFuncionarios() const { return funcionarios; }
const std::vector<std::string>& Cadastros::getFeedbacks() const { return feedbacks; }

// lista as subcategorias de uma categoria, sem repetir, na ordem em que aparecem
std::vector<std::string> Cadastros::subcategoriasDe(const std::string& categoria) const {

    std::vector<std::string> resultado;                              // lista de subcategorias que será devolvida
    for (const std::unique_ptr<Produto>& produto : produtos) {       // percorre todos os produtos
        if (produto->getCategoria() == categoria) {                  // só os da categoria pedida

            bool jaExiste = false;
            for (const std::string& sub : resultado) {
                if (sub == produto->getSubcategoria()) {            // já anotei essa subcategoria?
                    jaExiste = true;
                }
            }
            if (!jaExiste) {                                        // se não, anota
                resultado.push_back(produto->getSubcategoria());
            }
        }
    }
    return resultado;
}

std::vector<const Produto*> Cadastros::produtosDe(const std::string& categoria, const std::string& subcategoria) const {
    std::vector<const Produto*> resultado;
    for (const std::unique_ptr<Produto>& produto : produtos) {
        if (produto->getCategoria() == categoria && produto->getSubcategoria() == subcategoria) {
            resultado.push_back(produto.get());
        }
    }
    return resultado;
}
