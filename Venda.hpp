#pragma once

#include <string>
#include <vector>

class ItemVenda
{
private:
    std::string produto;      // nome do produto (usado para dar baixa no estoque)
    std::string nome;         // nome mostrado no carrinho, ex.: "Bolo de cenoura (Kgs)"
    double precoUnitario;
    double quantidade;
    bool porPeso;
    double consumoEstoque;    // quanto sai do estoque do produto (unidades ou kg)

public:
    ItemVenda(const std::string& nomeProduto, const std::string& nomeItem, double preco,
              double qtd, bool peso, double consumo);

    const std::string& getProduto() const;
    const std::string& getNome() const;
    double getPrecoUnitario() const;
    double getConsumoEstoque() const;

    double subtotal() const;
    std::string quantidadeFormatada() const;
};

class Venda
{
private:
    std::string cliente;
    std::vector<ItemVenda> itens;
    int avaliacao;  // nota de 1 a 5 dada ao app; 0 = não avaliou

public:
    Venda();

    void adicionarItem(const ItemVenda& item);
    void removerItem(int posicao);
    void limpar();
    bool vazia() const;
    double total() const;

    void setCliente(const std::string& nomeCliente);
    void setAvaliacao(int nota);
    
    const std::string& getCliente() const;
    int getAvaliacao() const;
    const std::vector<ItemVenda>& getItens() const;
};
