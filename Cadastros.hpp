#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Pessoa.hpp"
#include "Produto.hpp"

class Cadastros
{
private:
    std::vector<std::string> categorias;
    std::vector<std::unique_ptr<Produto>> produtos;
    std::vector<Cliente> clientes;
    std::vector<Funcionario> funcionarios;
    std::vector<std::string> feedbacks;

    void cadastrarProduto();
    void cadastrarFuncionario();

    void removerFuncionario(const std::string& usuarioAtual);
    void removerCliente();
    void removerCategoria();
    void removerProduto();

    bool loginExiste(const std::string& login) const;
    bool produtoExiste(const std::string& nome) const;
    std::string lerLoginDisponivel() const;

public:
    Cadastros();

    // menu usado pelo funcionário para cadastrar clientes, produtos e outros funcionários
    void menu(const std::string& caminho, const std::string& usuarioAutenticado);

    // menu usado para remover cadastros
    void menuRemocao(const std::string caminho, const std::string& usuarioAutenticado);

    // público: o cliente também pode se cadastrar sozinho. Devolve o nome do novo cliente
    std::string cadastrarCliente();

    // login: devolvem a pessoa se o login e a senha conferem, ou nullptr se não
    const Cliente* autenticarCliente(const std::string& login, const std::string& senha) const;
    const Funcionario* autenticarFuncionario(const std::string& login, const std::string& senha) const;

    // sugestões e reclamações enviadas pelos clientes
    void registrarFeedback(const std::string& tipo, const std::string& autor, const std::string& texto);

    void baixarEstoque(const std::string& nomeProduto, double quantidade);

    const std::vector<std::string>& getCategorias() const;
    const std::vector<std::unique_ptr<Produto>>& getProdutos() const;
    const std::vector<Cliente>& getClientes() const;
    const std::vector<Funcionario>& getFuncionarios() const;
    const std::vector<std::string>& getFeedbacks() const;

    // consultas auxiliares usadas para montar o menu de navegação da venda.
    std::vector<std::string> subcategoriasDe(const std::string& categoria) const;
    std::vector<const Produto*> produtosDe(const std::string& categoria, const std::string& subcategoria) const;
};
