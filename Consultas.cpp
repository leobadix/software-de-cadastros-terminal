#include <iostream>

#include "Consultas.hpp"
#include "Util.hpp"

static void mostrarPessoa(const Pessoa& pessoa) {
    std::cout << pessoa.descricao() << "\n";
}

Consultas::Consultas(const Cadastros& cadastro, const Vendas& venda)
    : cadastros(cadastro), vendas(venda) {}

void Consultas::menu(const std::string& caminho) const {
    int opcao;
    do {
        std::cout << '\n';
        mostrarCaminho(caminho);
        std::cout << "1. Produtos\n"
                  << "2. Clientes\n"
                  << "3. Funcionários\n"
                  << "4. Buscar produto\n"
                  << "5. Retornar\n";

        opcao = lerInteiro("> ");

        switch (opcao) {
            case 1: 
                listarProdutos(); 
                break;
            case 2: 
                listarClientes();
                break;
            case 3: 
                listarFuncionarios(); 
                break;
            case 4: 
                buscarProduto(); 
                break;
            case 5:
                break;

            default: 
                std::cout << "Opção inválida!\n";
        }

    } while (opcao != 5);
}

void Consultas::menuProdutos(const std::string& caminho) const {
    int opcao;
    do {
        std::cout << '\n';
        mostrarCaminho(caminho);
        std::cout << "1. Ver todos os produtos e preços\n"
                  << "2. Buscar produto\n"
                  << "3. Voltar\n";

        opcao = lerInteiro("> ");

        switch (opcao) {
            case 1: 
                listarProdutos(); 
                break;
            case 2: 
                buscarProduto(); 
                break;
            case 3: 
                break;

            default: 
                std::cout << "Opção inválida!\n";
        }

    } while (opcao != 3);
}

void Consultas::listarProdutos() const {
    const std::vector<std::unique_ptr<Produto>>& produtos = cadastros.getProdutos();
    if (produtos.empty()) {
        std::cout << "Nenhum produto cadastrado.\n";
        return;
    }

    for (const std::string& categoria : cadastros.getCategorias()) {
        std::cout << "\n// " << categoria << ":\n\n";
        for (const std::unique_ptr<Produto>& produto : produtos) {
            if (produto->getCategoria() == categoria) {
                std::cout << produto->getSubcategoria() << " > " << produto->getNome() << " - " << produto->descricaoPreco() << "\n";
            }
        }
    }
}

void Consultas::listarClientes() const {
    const std::vector<Cliente>& clientes = cadastros.getClientes();
    if (clientes.empty()) {
        std::cout << "Nenhum cliente cadastrado.\n";
        return;
    }

    std::cout << "\n// Clientes:\n\n";
    for (const Cliente& cliente : clientes) {
        mostrarPessoa(cliente);
    }
}

void Consultas::listarFuncionarios() const {
    const std::vector<Funcionario>& funcionarios = cadastros.getFuncionarios();
    if (funcionarios.empty()) {
        std::cout << "Nenhum funcionário cadastrado.\n";
        return;
    }

    std::cout << "\n// Funcionários:\n\n";
    for (const Funcionario& funcionario : funcionarios) {
        mostrarPessoa(funcionario);
    }
}

// procura produtos cujo nome contém o texto digitado, sem diferenciar maiúsculas
void Consultas::buscarProduto() const {
    std::string termo = minusculas(lerTexto("\nNome ou palavra-chave: "));

    std::cout << '\n';
    bool achou = false;
    for (const std::unique_ptr<Produto>& produto : cadastros.getProdutos()) {
        // str.find() devolve npos (no position) quando não encontra um índice válido para a string buscada dentro do texto
        if (minusculas(produto->getNome()).find(termo) != std::string::npos) {
            std::cout << produto->getNome() << " (" << produto->getCategoria() << " > " << produto->getSubcategoria() << ") - " << produto->descricaoPreco() << "\n";
            achou = true;
        }
    }
    if (!achou) {
        std::cout << "Nenhum produto encontrado.\n";
    }
}

void Consultas::vendasRealizadas() const {
    const std::vector<Venda>& historico = vendas.getHistorico();

    std::cout << "\n// Vendas realizadas:\n\n";
    if (historico.empty()) {
        std::cout << "Nenhuma venda realizada ainda.\n";
        return;
    }

    for (size_t i = 0; i < historico.size(); i++) {
        const Venda& venda = historico[i];
        std::cout << "Venda " << i + 1 << " | Cliente: " << venda.getCliente() << " | Total: R$" << venda.total();

        if (venda.getAvaliacao() > 0) {
            std::cout << " | Avaliação: " << venda.getAvaliacao() << "/5";
        }
        std::cout << "\n";

        for (const ItemVenda& item : venda.getItens()) {
            std::cout << "    " << item.quantidadeFormatada() << "x " << item.getNome() << "\n";
        }
    }
}

void Consultas::relatorio() const {
    const std::vector<Venda>& historico = vendas.getHistorico();

    std::cout << "\n// Relatório geral:\n\n";
    if (historico.empty()) {
        std::cout << "Nenhuma venda realizada ainda.\n";

    } else {
        double faturamento = 0;
        int somaNotas = 0;
        int avaliacoes = 0;

        for (const Venda& venda : historico) {
            faturamento += venda.total();

            if (venda.getAvaliacao() > 0) {
                somaNotas += venda.getAvaliacao();
                avaliacoes++;
            }
        }

        std::cout << "  - Vendas realizadas: " << historico.size() << "\n";
        std::cout << "  - Faturamento total: R$" << faturamento << "\n";
        std::cout << "  - Ticket médio: R$" << faturamento / historico.size() << "\n";

        if (avaliacoes > 0) {
            std::cout << "  - Avaliação média do app: " << static_cast<double>(somaNotas) / avaliacoes
                      << " de 5, com " << avaliacoes << " avaliação(ões)\n";
        } else {
            std::cout << "  - Avaliação média do app: nenhuma avaliação ainda.\n";
        }
    }

    const std::vector<std::string>& feedbacks = cadastros.getFeedbacks();

    std::cout << "\n// Sugestões e reclamações:\n\n";
    if (feedbacks.empty()) {
        std::cout << "Nenhuma mensagem recebida.\n";
        return;
    }

    for (const std::string& feedback : feedbacks) {
        std::cout << "  - " << feedback << "\n";
    }
}

void Consultas::estoque() const {
    const std::vector<std::unique_ptr<Produto>>& produtos = cadastros.getProdutos();
    if (produtos.empty()) {
        std::cout << "Nenhum produto cadastrado.\n";
        return;
    }

    for (const std::string& categoria : cadastros.getCategorias()) {
        std::cout << "\n// " << categoria << ":\n\n";
        for (const std::unique_ptr<Produto>& produto : produtos) {
            if (produto->getCategoria() == categoria) {
                std::cout << produto->getSubcategoria() << " > " << produto->getNome()
                          << " - " << produto->textoEstoque(produto->getEstoque());

                if (produto->getEstoque() < 0.001) {
                    std::cout << " (esgotado)";
                }
                std::cout << "\n";
            }
        }
    }
}
