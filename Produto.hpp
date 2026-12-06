#pragma once

#include <string>

#include "Venda.hpp"

class Produto
{
private:
    std::string nome;
    std::string categoria;
    std::string subcategoria;
    double estoque;

public:
    Produto(const std::string& nomeProduto, const std::string& categoriaProduto,
            const std::string& subcategoriaProduto, double estoqueInicial);
    virtual ~Produto() {}

    const std::string& getNome() const;
    const std::string& getCategoria() const;
    const std::string& getSubcategoria() const;
    double getEstoque() const;
    void baixarEstoque(double quantidade);

    virtual std::string descricaoPreco() const=0;
    virtual std::string textoEstoque(double quantidade) const=0;  // ex.: "12 un." ou "3.5 kg"

    virtual ItemVenda vender(double disponivel) const=0;
};

// vendido por unidade
class ProdutoUnitario : public Produto
{
private:
    double preco;

public:
    ProdutoUnitario(const std::string& nomeProduto, const std::string& categoriaProduto,
                    const std::string& subcategoriaProduto, double precoUnidade, double estoqueInicial);

    double getPreco() const;
    
    std::string descricaoPreco() const override;
    std::string textoEstoque(double quantidade) const override;
    ItemVenda vender(double disponivel) const override;
};

// vendido por peso (kg) ou por fatia; o estoque é medido em kg
class ProdutoPesavel : public Produto
{
private:
    double precoFatia;
    double precoKg;

public:
    ProdutoPesavel(const std::string& nomeProduto, const std::string& categoriaProduto, const std::string& subcategoriaProduto,
                   double precoDaFatia, double precoDoKg, double estoqueInicialKg);

    double getPrecoFatia() const;
    double getPrecoKg() const;

    std::string descricaoPreco() const override;
    std::string textoEstoque(double quantidade) const override;
    ItemVenda vender(double disponivel) const override;
};
