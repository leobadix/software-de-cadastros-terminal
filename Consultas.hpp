#pragma once

#include "Cadastros.hpp"
#include "Vendas.hpp"

class Consultas
{
private:
    const Cadastros& cadastros;
    const Vendas& vendas;

    void listarProdutos() const;
    void listarClientes() const;
    void listarFuncionarios() const;
    void buscarProduto() const;

public:
    Consultas(const Cadastros& cadastro, const Vendas& venda);

    // para o funcionário
    void menu(const std::string& caminho) const;
    void vendasRealizadas() const;
    void relatorio() const;
    void estoque() const;

    // para o cliente (e também para o funcionário): ver produtos e preços
    void menuProdutos(const std::string& caminho) const;
};
